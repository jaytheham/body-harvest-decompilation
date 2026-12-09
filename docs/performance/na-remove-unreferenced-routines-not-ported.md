# Remove unreferenced game routines (not ported, not measured)

Source commit: `56800c345` on `performance-enhancement-experiments` (*Remove unreferenced game routines and preserve fixed US layout*)

## What it does

It deletes 251 statically unreferenced functions across core, libultra, frontend, inside, outside and the five level overlays (about 4,300 lines). It also adds the experiment's fixed-layout linker step (`tools/outside_layout.py`), which pins the original data/BSS bases because the experiment's build was not shiftable.

## Why it wasn't applied

- QoL has already removed unused code by its own route ("Remove unused funcs to make space", which deleted most of the MIDI sequence player and more), and has renamed or merged many of the affected functions and files (for example `AE0E0.c` is now part of `AAA70.c`). A 3-way apply produced 40 conflicting files and 98 conflict blocks that couldn't be resolved automatically. Most are deletions of code QoL has since renamed, restructured or already removed.
- QoL's build is shiftable, so the fixed-layout linker step isn't needed.
- The experiment measured this commit on its own (its experiments 2 and 29): landing 31.80 → 31.66 ms (−0.4%) and movement 32.16 → 32.04 ms. It concluded that removing the functions made little difference to outdoor CPU time. In this series, code-size changes mostly act through instruction-cache layout, which moved results by up to about ±0.3 ms per change (see any document's Method section), so a hand port would be expected to land in the noise.

The follow-up audio-stub commit `9bf745bff` *was* ported (as far as QoL's code allowed) and measured. See `-0.66-audio-stub-inlining.md`.
