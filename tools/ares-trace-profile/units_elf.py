# units_elf.py <elf> <out.tsv>: FUNC symbols (global+local) in core, outside and greece text sections
import sys
from elftools.elf.elffile import ELFFile
from elftools.elf.sections import SymbolTableSection
f = ELFFile(open(sys.argv[1], 'rb'))
secs = list(f.iter_sections())
def ok(name):
    if not name.startswith('.overlay_'): return 'text' in name or name in ('.main', '.boot') or True
    return name.startswith('.overlay_gameplay_outside') or name.startswith('.overlay_level_greece')
st = f.get_section_by_name('.symtab')
fn = {}
for s in st.iter_symbols():
    if s['st_info']['type'] != 'STT_FUNC' or s['st_shndx'] in ('SHN_UNDEF', 'SHN_ABS'): continue
    sec = secs[s['st_shndx']]
    if not (sec['sh_flags'] & 4): continue  # executable
    if sec.name.startswith('.overlay_') and not ok(sec.name): continue
    a = s['st_value'] & 0xffffffff
    if a < 0x80000000: continue
    sz = s['st_size']
    if a not in fn or (s['st_info']['bind'] == 'STB_GLOBAL'): fn[a] = (sz, s.name, sec.name)
out = open(sys.argv[2], 'w'); prev_end = 0; prev_sec = None; prev_nm = ''
for a in sorted(fn):
    sz, nm, sec = fn[a]
    if sz == 0: continue
    if prev_end and prev_sec == sec and prev_end < a and a - prev_end < 0x4000:
        out.write(f"{prev_end:x}\t{a:x}\t{sec}\tstatic_after_{prev_nm}\n")
    out.write(f"{a:x}\t{a+sz:x}\t{sec}\t{nm}\n"); prev_end, prev_sec, prev_nm = a+sz, sec, nm
