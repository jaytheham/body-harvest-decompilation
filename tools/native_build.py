"""Native Windows counterpart of the ROM Makefile (Python 3.11.4 to 3.12 x64)."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import ctypes
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import venv
import zipfile

ROOT = Path(__file__).resolve().parent.parent
CACHE = ROOT / "tools/windows"
PYTHON = CACHE / "venv/Scripts/python.exe"
REQUIREMENTS = ROOT / "tools/requirements-windows.txt"
ARCHIVES = {
    "ido": (
        "https://github.com/decompals/ido-static-recomp/releases/download/v1.2/ido-5.3-recomp-windows.tar.gz",
        "2268f64cab973750e78bdf7aa2ff3cccf78ad1d181507da6faeb61f3d22c2e1e", "ido.tar.gz"),
    "binutils": (
        "https://github.com/decompals/binutils-mips-ps2-decompals/releases/download/v0.10/binutils-mips-ps2-decompals-windows-x86-64.zip",
        "2bb5904ee174e04f1600cc70ffdb3dc36b0efa4d1892ea446be588ba8dc6198c", "binutils.zip"),
    "tcc": (
        "https://download.savannah.gnu.org/releases/tinycc/tcc-0.9.27-win64-bin.zip",
        "34a721949a2583fdff725312da092fa0f5f1f284b702e6f811c6954714faabb2", "tcc.zip"),
    "runtime": (
        "https://repo.msys2.org/msys/x86_64/msys2-runtime-3.6.9-2-x86_64.pkg.tar.zst",
        "20f39ad6d0fd2aae93ca84c2e9efbe567d3d7f5d465dc0810b700d7cbac0c3a4", "msys-runtime.tar.zst"),
}


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def run(args, *, env=None, output=None, quiet=False):
    result = subprocess.run([a.as_posix() if isinstance(a, Path) else str(a) for a in args], cwd=ROOT, env=env,
                            stdout=output if output else subprocess.PIPE,
                            stderr=subprocess.PIPE)
    if not output and (not quiet or result.returncode):
        sys.stdout.buffer.write(result.stdout)
    if result.stderr and (not quiet or result.returncode or b"implicit declaration" in result.stderr):
        sys.stderr.buffer.write(result.stderr)
    if result.returncode:
        raise RuntimeError(f"Command failed ({result.returncode}): {subprocess.list2cmdline([str(a) for a in args])}")


def download(name):
    url, expected, filename = ARCHIVES[name]
    archive = CACHE / "downloads" / filename
    archive.parent.mkdir(parents=True, exist_ok=True)
    if not archive.exists() or digest(archive) != expected:
        print(f"Downloading {name}...", flush=True)
        partial = archive.with_suffix(archive.suffix + ".partial")
        # Use Windows' certificate store, including enterprise proxy roots.
        # Some upstream servers do not send a complete OpenSSL certificate
        # chain; PowerShell uses Windows' chain discovery without weakening TLS.
        env = os.environ.copy()
        env["BH_DOWNLOAD_URL"] = url
        env["BH_DOWNLOAD_FILE"] = str(partial)
        powershell = Path(os.environ["SystemRoot"]) / "System32/WindowsPowerShell/v1.0/powershell.exe"
        run([powershell, "-NoProfile", "-Command",
             "$ErrorActionPreference='Stop'; $ProgressPreference='SilentlyContinue'; "
             "[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12; "
             "Invoke-WebRequest -UseBasicParsing -Uri $env:BH_DOWNLOAD_URL "
             "-OutFile $env:BH_DOWNLOAD_FILE -TimeoutSec 120"], env=env)
        if digest(partial) != expected:
            partial.unlink()
            raise RuntimeError(f"SHA256 mismatch for {url}")
        partial.replace(archive)
    return archive


def setup():
    # 3.11.4 is the floor: tarfile.extractall(filter=), used for the IDO archive below, first exists there.
    # 3.13 is excluded: pygfxd/crunch64 only publish wheels up to cp312 and
    # their source builds fail on 3.13.
    if os.name != "nt" or not (3, 11, 4) <= sys.version_info[:3] < (3, 13) or ctypes.sizeof(ctypes.c_void_p) != 8:
        raise RuntimeError("Native builds require 64-bit Python 3.11.4 to 3.12 on Windows.")
    CACHE.mkdir(parents=True, exist_ok=True)
    if not PYTHON.exists():
        print("Creating local Python environment...", flush=True)
        venv.EnvBuilder(with_pip=True).create(CACHE / "venv")
    marker = CACHE / "requirements.sha256"
    wanted = digest(REQUIREMENTS)
    if not marker.exists() or marker.read_text() != wanted:
        run([PYTHON, "-m", "pip", "install", "--disable-pip-version-check", "-r", REQUIREMENTS])
        marker.write_text(wanted)
    if Path(sys.executable).resolve() != PYTHON.resolve():
        run([PYTHON, __file__, "setup"])
        return
    for name, executable in (("ido", "cc.exe"), ("binutils", "mips-ps2-decompals-as.exe"), ("tcc", "tcc/tcc.exe")):
        directory = CACHE / name
        installed = directory / ".archive-sha256"
        expected = ARCHIVES[name][1]
        if not (directory / executable).exists() or not installed.exists() or installed.read_text() != expected:
            archive = download(name)
            directory.mkdir(parents=True, exist_ok=True)
            if archive.suffix == ".zip":
                with zipfile.ZipFile(archive) as contents:
                    contents.extractall(directory)
            else:
                with tarfile.open(archive) as contents:
                    contents.extractall(directory, filter="data")
            installed.write_text(expected)
    dll = CACHE / "ido/msys-2.0.dll"
    runtime_marker = CACHE / "ido/.runtime-sha256"
    if not dll.exists() or not runtime_marker.exists() or runtime_marker.read_text() != ARCHIVES["runtime"][1]:
        # Some Windows tar builds require an external zstd executable.
        # Decode in the local Python environment and copy only the needed DLL.
        import zstandard
        with download("runtime").open("rb") as archive:
            with zstandard.ZstdDecompressor().stream_reader(archive) as decoded:
                with tarfile.open(fileobj=decoded, mode="r|") as contents:
                    info = next((entry for entry in contents if entry.name == "usr/bin/msys-2.0.dll"), None)
                    member = contents.extractfile(info) if info is not None else None
                    if member is None:
                        raise RuntimeError("MSYS runtime archive is missing msys-2.0.dll")
                    with member, dll.open("wb") as output:
                        shutil.copyfileobj(member, output)
        runtime_marker.write_text(ARCHIVES["runtime"][1])
    # Upstream's Windows checkout changes this offset-indexed table to CRLF.
    # That corrupts diagnostics and can crash cfe on otherwise valid input.
    table = CACHE / "ido/err.english.cc"
    data = table.read_bytes()
    if b"\r\n" in data:
        table.write_bytes(data.replace(b"\r\n", b"\n"))
    for source, target, extra in (("tools/rnc_propack_source/main.c", CACHE / "rnc64.exe", []),
                                  ("tools/rncu.c", CACHE / "librncu.dll", ["-shared"])):
        if not target.exists() or target.stat().st_mtime_ns < (ROOT / source).stat().st_mtime_ns:
            run([CACHE / "tcc/tcc/tcc.exe", *extra, source, "-o", target])


def layout(version):
    # US keeps the original directory names; every other version is suffixed so
    # extractions can coexist.  Each version also gets its own linker script,
    # since splat derives the name from the basename that they all share.
    suffix = "" if version == "us" else f".{version}"
    return {
        "build": f"build{suffix}",
        "asm": f"asm{suffix}",
        "assets": f"assets{suffix}",
        "src": "src",
        "undefined": f"undefined_syms.{version}.txt",
        # splat derives these names from the basename that every version shares,
        # so give each non-US version its own.  Otherwise extracting one version
        # clobbers the other version's linker inputs.
        "ld": "bh.ld" if version == "us" else f"bh.{version}.ld",
        "undefined_auto": "undefined_syms_auto.txt" if version == "us" else f"undefined_syms_auto.{version}.txt",
    }


def extract(version, fast=False):
    import yaml
    paths = layout(version)
    rom = ROOT / f"baserom.{version}.z64"
    config = ROOT / f"bh.{version}.yaml"
    if not rom.exists():
        raise RuntimeError(f"Place your ROM at {rom}")
    config_data = yaml.safe_load(config.read_text(encoding="utf-8"))
    expected = config_data["sha1"]
    if hashlib.sha1(rom.read_bytes()).hexdigest() != expected.lower():
        raise RuntimeError(f"{rom.name} does not match the SHA1 in {config.name}; no files were removed.")
    # Match extract.ps1's clean extraction, anchored to the repository root.
    for name in (paths["asm"], paths["assets"]):
        directory = ROOT / name
        if directory.is_symlink() or directory.resolve() != directory:
            raise RuntimeError(f"Refusing to clean redirected directory: {directory}")
        if directory.exists():
            shutil.rmtree(directory)
    split_config = config.name
    if fast:
        # The model and texture segments (intro_models onwards) as one bin each: see tools/fast_yaml.py.
        split_config = f'{paths["build"]}/bh.{version}.fast.yaml'
        run([sys.executable, "tools/fast_yaml.py", config.name, split_config])
    run([sys.executable, "tools/splat/split.py", split_config])
    run([sys.executable, "tools/fixup_tlut.py", paths["assets"]])
    # Paths embedded in GAS string literals must use forward slashes too;
    # otherwise e.g. assets\rsp is interpreted as an escaped carriage return.
    for assembly in (ROOT / paths["asm"]).rglob("*.s"):
        text = assembly.read_text(encoding="utf-8")
        normalized = re.sub(r'(\.(?:incbin|include)\s+"[^"]+")',
                            lambda match: match.group().replace("\\", "/"), text)
        if normalized != text:
            assembly.write_text(normalized, encoding="utf-8", newline="\n")
    # GNU ld treats backslashes as escapes, not Windows directory separators.
    script = ROOT / paths["ld"]
    if script.exists():
        script.write_text(script.read_text(encoding="utf-8").replace("\\", "/"),
                          encoding="utf-8", newline="\n")
    # splat writes generated c stubs and the linker symbol header with native
    # Windows separators and CRLF endings. Normalise both so the tree matches the
    # LF/forward-slash output produced on Linux and stays portable.
    for source in (ROOT / paths["src"]).rglob("*.c"):
        text = source.read_bytes().decode("utf-8")
        normalized = re.sub(r'(#pragma\s+GLOBAL_ASM\s*\(\s*"[^"]*"\s*\))',
                            lambda match: match.group().replace("\\", "/"), text)
        normalized = normalized.replace("\r\n", "\n")
        if normalized != text:
            source.write_text(normalized, encoding="utf-8", newline="\n")
    header = config_data.get("options", {}).get("ld_symbol_header_path")
    if header:
        symbols = ROOT / header
        if symbols.exists():
            text = symbols.read_bytes().decode("utf-8")
            symbols.write_text(text.replace("\r\n", "\n"), encoding="utf-8", newline="\n")


def compiler_env():
    env = os.environ.copy()
    # IDO uses unquoted temporary paths between compiler stages. Prefer the
    # system temp directory and its short spelling when it contains spaces.
    path = tempfile.gettempdir()
    buf = ctypes.create_unicode_buffer(32768)
    if ctypes.windll.kernel32.GetShortPathNameW(path, buf, len(buf)):
        path = buf.value
    if " " in path:
        raise RuntimeError("IDO needs a temp path without spaces. Set TEMP and TMP to a writable path without spaces.")
    env["TMPDIR"] = path.replace("\\", "/")
    env["USR_LIB"] = "tools/windows/ido"
    return env


def build(args):
    paths = layout(args.version)
    if not (ROOT / paths["ld"]).exists() or not (ROOT / paths["assets"] / "boot.bin").exists():
        raise RuntimeError("Run .\\tools\\extract.ps1 before building.")
    ld = ROOT / paths["ld"]
    script = ld.read_text(encoding="utf-8").replace("\\", "/")
    ld.write_text(script, encoding="utf-8", newline="\n")
    # Splat's script is the source of truth for the link inputs; no duplicated
    # source-directory or asset-format lists are needed here.
    prefix = paths["build"] + "/"
    objects = sorted(set(re.findall(r"(" + re.escape(prefix) + r"[^\s():;]+\.o)\(", script)))
    build_dir = ROOT / paths["build"]
    rel_build = Path(paths["build"])
    build_dir.mkdir(exist_ok=True)
    binutils = CACHE / "binutils"
    assembler = binutils / "mips-ps2-decompals-as.exe"
    linker = binutils / "mips-ps2-decompals-ld.exe"
    asflags = ["-EB", "-mtune=vr4300", "-march=vr4300", "-mabi=32", "-I", "include"]
    if args.version == "eu":
        # EU links core rodata as asm whose jump tables reference jlabels in other objects.
        asflags += ["--defsym", "GLOBAL_JLABELS=1"]
    cflags = f"-G0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI -DWIN32 -DSSSV -DNDEBUG -DVERSION_{args.version.upper()} -woff 649,838".split()
    # IDO treats an #error as a warning (it exits 0 and writes the object), so the unknown-version #error in shared source cannot stop this
    # build. Check here, where the flags are made, that exactly one version macro is defined and that it is this build's.
    version_macros = [f for f in cflags if f in ("-DVERSION_US", "-DVERSION_EU")]
    if version_macros != [f"-DVERSION_{args.version.upper()}"]:
        raise RuntimeError(f"Expected exactly -DVERSION_{args.version.upper()} in the C flags, found {version_macros}")
    cflags += ["-I" + p for p in (".", "include", "include/2.0I", "include/libc",
                                  paths["assets"], paths["src"], f'{paths["src"]}/libultra/audio')]
    libultra_sources = {}
    libultra_includes = []
    sources_file = ROOT / "src/libultra/sources.json"
    if sources_file.exists():
        libultra_sources = json.loads(sources_file.read_text(encoding="utf-8"))
        libultra_includes = ["-Isrc/libultra/include", "-Isrc/libultra/include/PR", "-Isrc/libultra"]
    # The game draws with F3DEX3, so no build matches the retail ROM.
    cflags.append("-DNON_MATCHING")
    cflags.extend(f"-D{definition}" for definition in args.define)
    env = compiler_env()
    # A separate fingerprint prevents reuse of Docker objects or objects built
    # with different flags on the first native build.
    marker = build_dir / ".native-config"
    tool_sources = (Path(__file__), ROOT / "tools/asm-processor/asm_processor.py",
                    ROOT / "tools/asm-processor/prelude.inc", ROOT / "tools/image_converter.py", ROOT / "tools/trim_ido_data.py",
                    ROOT / "tools/rnc_propack_source/main.c")
    config = json.dumps([cflags, libultra_sources, ARCHIVES, [digest(p) for p in tool_sources]], sort_keys=True)
    force = args.rebuild or not marker.exists() or marker.read_text() != config
    if force:
        # A failed build with different flags may leave some successful
        # objects behind. Invalidate the old configuration before compiling,
        # so switching back cannot accidentally reuse those objects.
        marker.unlink(missing_ok=True)
    header_folders = ("include", paths["src"])
    headers_time = max((p.stat().st_mtime_ns for folder in header_folders for p in (ROOT / folder).rglob("*.h")), default=0)
    # GLOBAL_ASM can also include checked-in assembly beside the C source
    # (such as version-specific late rodata), not just extracted files.
    asm_folders = {paths["asm"], paths["src"]}
    asm_time = max((p.stat().st_mtime_ns for folder in asm_folders
                    for p in (ROOT / folder).rglob("*.s")), default=0)

    def binary(source, target):
        run([linker, "-r", "-b", "binary", "-o", target, source], quiet=args.quiet)

    def convert(mode, source, target):
        run([sys.executable, "tools/image_converter.py", mode, source, target], quiet=args.quiet)

    def compile_object(name):
        target = ROOT / name
        source = Path(name.removeprefix(prefix).removesuffix(".o"))
        # .png, .pal and compressed files have a generated input, whose source
        # is located below before checking timestamps.
        original = source
        if source.suffix == ".pal":
            original = source.with_suffix(".ci4.png")
            if not original.exists():
                original = source.with_suffix(".ci8.png")
        elif source.suffix == ".rnc" and not source.exists():
            original = Path(str(source) + ".png")
        if not original.exists():
            raise RuntimeError(f"Missing build input: {original}")
        newest = original.stat().st_mtime_ns
        if source.suffix == ".c":
            newest = max(newest, headers_time)
            if "GLOBAL_ASM" in source.read_text(encoding="utf-8"):
                newest = max(newest, asm_time)
        if not force and target.exists() and target.stat().st_mtime_ns >= newest:
            return
        target.parent.mkdir(parents=True, exist_ok=True)
        try:
            if source.suffix == ".s":
                assembly = source.read_text(encoding="utf-8")
                normalized = re.sub(r'(\.(?:incbin|include)\s+"[^"]+")',
                                    lambda match: match.group().replace("\\", "/"), assembly)
                if normalized != assembly:
                    with tempfile.TemporaryDirectory() as temporary:
                        portable_source = Path(temporary) / source.name
                        portable_source.write_text(normalized, encoding="utf-8")
                        run([assembler, *asflags, "-o", target, portable_source], quiet=args.quiet)
                else:
                    run([assembler, *asflags, "-o", target, source], quiet=args.quiet)
            elif source.suffix == ".c":
                libultra_config = libultra_sources.get(source.stem, {}) if source.parent.as_posix() == "src/libultra" else {}
                optimization = libultra_config.get("optimization", "-O2")
                source_cflags = [*libultra_includes, *cflags] if libultra_config else cflags
                if source.name.endswith(".gfx.inc.c"):
                    # Model display lists keep the original encoding; convert_rom_model_lists translates them below.
                    source_cflags = [*source_cflags, "-DBH_ASSET_GBI"]
                if libultra_config.get("signed_char") is False:
                    source_cflags = [flag for flag in source_cflags if flag != "-signed"]
                global_asm = "GLOBAL_ASM" in source.read_text(encoding="utf-8")
                compiled = source
                processor = [sys.executable, "tools/asm-processor/asm_processor.py", "--version", args.version, optimization, source]
                if args.version == "eu":
                    processor += ["--asm-root", "asm=asm.eu"]
                if global_asm:
                    compiled = rel_build / source
                    with compiled.open("wb") as out:
                        run(processor, output=out, quiet=args.quiet)
                run([CACHE / "ido/cc.exe", "-c", *source_cflags, optimization, libultra_config.get("isa", "-mips2"), "-32", "-o", name, compiled], env=env, quiet=args.quiet)
                # Under load IDO can exit 0 without writing its object (seen at 4 workers); fail here, not at link time.
                if not target.exists() or target.stat().st_size == 0:
                    raise RuntimeError(f"IDO reported success but wrote no object: {name}")
                if source.name.endswith(".inc.c") and source.parts[0] == paths["assets"]:
                    # Generated asset data (gfx/vtx): drop IDO's 16-byte padding of .data.
                    run([sys.executable, "tools/trim_ido_data.py", target], quiet=args.quiet)
                if libultra_config.get("isa") == "-mips3":
                    # IDO's -mips3 -32 output omits EF_MIPS_ABI_O32. The
                    # reference build sets this bit before modern GNU linking.
                    run([sys.executable, "tools/set_o32abi_bit.py", "--quiet", target], quiet=args.quiet)
                if global_asm:
                    # shlex understands quoted forward-slash Windows paths.
                    asm_command = '"' + assembler.as_posix() + '" ' + " ".join(asflags)
                    run([*processor, "--post-process", name, "--assembler", asm_command,
                         "--asm-prelude", "tools/asm-processor/prelude.inc"], quiet=args.quiet)
            elif source.suffix == ".png":
                generated = rel_build / source
                convert(source.suffixes[-2][1:], source, generated)
                binary(generated, target)
            elif source.suffix == ".pal":
                generated = rel_build / source
                convert("palette", original, generated)
                binary(generated, target)
            elif source.suffix == ".rnc":
                raw = rel_build / source.with_suffix("")
                packed = rel_build / source
                if original.suffix == ".png":
                    convert(source.suffixes[-2][1:], original, raw)
                else:
                    shutil.copyfile(original, raw)
                run([CACHE / "rnc64.exe", "p", raw, packed, "/f"], quiet=True)
                data = packed.read_bytes()
                packed.write_bytes(data + bytes((-len(data)) % 16))
                binary(packed, target)
            else:
                binary(source, target)
        except BaseException:
            target.unlink(missing_ok=True)
            raise
        if not args.quiet:
            print(f"Built {name}", flush=True)

    print(f"Building {len(objects)} objects ({args.jobs} workers)...", flush=True)
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        list(pool.map(compile_object, objects))
    elf = f'{paths["build"]}/bh.{args.version}.elf'
    # Symbols that an object or undefined_syms.<version>.txt defines must not be pinned by
    # splat's auto assignments.
    undefined_auto = f'{paths["build"]}/{Path(paths["undefined_auto"]).name}'
    # Definitions that the original linked as common symbols (common_symbols.txt).
    run([sys.executable, "tools/common_symbols.py", "common_symbols.txt", paths["ld"]], quiet=args.quiet)
    run([sys.executable, "tools/filter_undefined_syms.py", paths["undefined_auto"], paths["ld"], undefined_auto,
         paths["undefined"]],
        quiet=args.quiet)
    # Arrange code for the instruction cache when the version has a link order (tools/link_order.py).
    linker_script = paths["ld"]
    order_file = ROOT / f"link_order.{args.version}.txt"
    if order_file.exists():
        linker_script = f'{paths["build"]}/bh.{args.version}.ordered.ld'
        run([sys.executable, "tools/link_order.py", paths["ld"], order_file, linker_script], quiet=args.quiet)
    # Keep follows_classes VRAM classes at their retail alignment (tools/class_alignment.py).
    from class_alignment import keep_class_alignment
    aligned_script = f'{paths["build"]}/bh.{args.version}.aligned.ld'
    (ROOT / aligned_script).write_text(keep_class_alignment((ROOT / linker_script).read_text(encoding="utf-8"),
                                                            (ROOT / f"bh.{args.version}.yaml").read_text(encoding="utf-8")),
                                       encoding="utf-8")
    ldflags = ["-T", aligned_script, "-T", paths["undefined"], "-T", undefined_auto,
               "-Map", f'{paths["build"]}/bh.{args.version}.map', "--no-check-sections"]
    # Both linker scripts select the handwritten libultra objects (lib subsegments) from libultra_rom.a in the build folder.
    library = build_dir / "lib/libultra_rom.a"
    library.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(ROOT / "lib/libultra_rom.a", library)
    run([sys.executable, "tools/set_o32abi_bit.py", "--quiet", library], quiet=args.quiet)
    ldflags.append(f'{paths["build"]}/lib/libultra_rom.a')
    for symbol in ("osViGetCurrentLine", "osAiGetLength", "osPiGetStatus", "__osLeoInterrupt", "guTranslate"):
        ldflags += ["-u", symbol]
    ldflags += ["-o", elf]
    print("Linking ROM...", flush=True)
    run([linker, *ldflags], quiet=args.quiet)
    # The loader places the model banks at run time, so the linker can't tell when they no longer fit.
    # Benchmark builds, which profiling code makes larger, only load one level.
    levels = []
    for definition in args.define:
        name, _, value = definition.partition("=")
        if name == "BOOT_TO_DEMO":
            levels = ["--level=greece"]
        elif name == "BOOT_TO_BOSS":
            levels = ["--level=" + ("greece", "java", "america", "siberia", "comet")[int(value or 1) - 1]]
    run([sys.executable, "tools/check_memory_limits.py", *levels, elf], quiet=args.quiet)
    run([binutils / "mips-ps2-decompals-objcopy.exe", "-O", "binary", elf, f'{paths["build"]}/bh.{args.version}.bin'], quiet=args.quiet)
    rom = build_dir / f"bh.{args.version}.z64"
    shutil.copyfile(build_dir / f"bh.{args.version}.bin", rom)
    from f3dex3_assets import convert_rom_model_lists
    link_map = elf.replace(".elf", ".map")
    convert_rom_model_lists(rom, (ROOT / link_map).read_text(encoding="utf-8"),
                            ROOT / f"bh.{args.version}.yaml")
    marker.write_text(config)
    # The header CRC is recomputed for every build, so the changed ROM boots.
    run([sys.executable, "tools/n64crc.py", rom], quiet=True)
    print(f'Built {paths["build"]}/bh.{args.version}.z64', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("setup", "extract", "build"))
    parser.add_argument("--version", choices=("us", "eu"), default="us")
    parser.add_argument("--jobs", type=int, default=min(os.cpu_count() or 1, 4))
    parser.add_argument("--define", action="append", default=[], metavar="NAME",
                        help="extra C preprocessor define")
    parser.add_argument("--rebuild", action="store_true")
    parser.add_argument("--quiet", action="store_true")
    parser.add_argument("--fast", action="store_true",
                        help="extract: the model and texture segments from intro_models onwards as one bin each")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be at least 1")
    os.chdir(ROOT)
    setup()
    if args.action == "setup":
        print("Native Windows tools ready.")
    elif Path(sys.executable).resolve() != PYTHON.resolve():
        sys.exit(subprocess.call([str(PYTHON), __file__, *sys.argv[1:]], cwd=ROOT))
    elif args.action == "extract":
        extract(args.version, args.fast)
    else:
        build(args)


if __name__ == "__main__":
    try:
        main()
    except (RuntimeError, OSError) as error:
        print(f"Error: {error}", file=sys.stderr)
        sys.exit(1)
