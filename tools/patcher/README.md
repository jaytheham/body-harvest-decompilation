# Super Body Harvest web patcher

Makes one HTML file that turns a player's own US or EU Body Harvest ROM into Super Body Harvest. The page works offline
and is the only file to give to players. **Never distribute the built ROMs**: they contain the original game.

| File | Purpose |
| :--- | :--- |
| `make_patcher.py` | Compares the built ROMs with the originals and writes the page |
| `template.html` | The page itself: layout, messages and the code that applies the patch. Edit this, not the finished page. It opens in a browser for a preview |
| `images/`, `fonts/` | The pictures and typefaces, which the generator puts into the page. The fonts are under the SIL Open Font License |
| `test_patcher.js` | Checks a finished page |

## Making a release

You need both original ROMs in the repository root, as `baserom.us.z64` and `baserom.eu.z64`, and a repository that is set
up to build both versions (see "Building" in the [main README](../../README.md)). In PowerShell, from the repository root:

1. Install the one extra package. This is needed once, and again if `tools/windows` is deleted.

   ```powershell
   .\tools\windows\venv\Scripts\python.exe -m pip install bsdiff4==1.4.4
   ```

2. Build both versions, without any `-Define` options, and play-test them.

   ```powershell
   .\tools\make.ps1
   .\tools\make.ps1 -Version eu
   ```

3. Make the page, which goes in the repository root. The release name goes into the page's file name and the names of the ROMs that players download.

   ```powershell
   .\tools\windows\venv\Scripts\python.exe tools\patcher\make_patcher.py --release v2
   ```

4. Check it (needs [Node.js](https://nodejs.org) 18 or newer).

   ```powershell
   node tools\patcher\test_patcher.js "Super Body Harvest Patcher (v2).html"
   ```

5. Open the page in a browser, patch a ROM and start it. The test in step 4 doesn't cover the buttons or the download.

On Linux, build with `make`, then run the same two scripts with `python3` (with PyYAML and bsdiff4 installed) and `node`.
`--us`, `--eu` and `--output` choose other paths.

## Updating the feature list

The feature list, the render distance pictures and the Superhero spread are plain HTML in `template.html`. When the mod
changes, check these in particular: the number of new aliens (76 in v1, the entries of `sModAlienLooks` in `884C0.c`), the
pause menu options, which of them need an Expansion Pak, and what each weapon crystal upgrades.

To add a picture, put a `.webp` in `images/` and link to it as `images/name.webp`. Names may use letters, digits, `-` and `_`.
Use each file once: the page gets a copy for every link. The cover, `processor.webp`, is a drawing. The rest are captures of
the mod in an emulator, with the aliens and Adam posed, cut out and outlined.

## How it works

Player's side, in `template.html`:

1. Put the ROM into big-endian (.z64) order, going by its first four bytes.
2. Compare its SHA-1 with the two originals. Anything else is refused.
3. Translate the listed display lists from F3DEX to F3DEX3, as the build does.
4. Apply the patch: a list of copies from the player's ROM, each with a number to add to every byte, and new bytes between them.
5. Compare the result's SHA-1 with the built ROM's, and only then download it.

The page holds each region's patch as zlib data in base64. `pack` in `make_patcher.py` writes the layout and `applyPatch` in
`template.html` reads it: **change both together**.

`translateCommand` in `template.html` is a copy of `convert_command` in [`tools/f3dex3_assets.py`](../f3dex3_assets.py).
If that changes, change the copy too. The generator doesn't run the JavaScript, so only the test in step 4 notices a mismatch.

## Original game data

Apart from the screenshots, the page must not carry data from the original game. The generator turns any new bytes that match 12 or more in a row in the
original into copies from the player's ROM, and stops if any are left. In v1 about 232 KB per region was new, all in the
program code segments: this is the mod's compiled code, including changed versions of the game's own functions.

Look at the "new" figure that the generator prints. If it jumps, find out why before releasing. Likely causes are original
assets that the build now stores in another form (recompressed, or converted like the display lists). Do that conversion in
the page instead, as for the display lists. New artwork or sound made for the mod also raises it, and is fine.

## When something goes wrong

| Message | What to do |
| :--- | :--- |
| `... is older than the source code` | Build that version again. If the build has nothing to do because only file dates changed, use `.\tools\make.ps1 -Rebuild` |
| `baserom... is not the original ROM` | Its SHA-1 must match the table in the main README, and it must be in .z64 order |
| `the patch does not reproduce ...` | A bug in `make_ops` or `apply_ops` |
| `Unsupported F3DEX command` or `display lists are unknown` | The segment layout in `bh.<version>.yaml` no longer matches the original ROM |
| The page says the ROM "came out wrong" | `template.html` no longer matches the generator: see "How it works", and run the test |
