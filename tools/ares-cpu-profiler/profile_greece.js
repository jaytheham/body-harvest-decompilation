// CPU function profile of US Body Harvest, Greece outdoor gameplay, from a cold boot.
// usage (via run.sh): ares-test profile_greece.js <rom.z64> <outPrefix> [seconds=10] [overlayBase...]
// overlayBase: code addresses of the overlays (run.sh gets them from the ELF with
// `analyze_profile.py <elf> --overlay-bases`; they shift in non-matching builds)
//
// Writes <outPrefix>_swaps.json   per-function totals over completed framebuffer swaps (game frames)
//        <outPrefix>_total.json   same, continuous (includes the partial frames at both ends)
//        <outPrefix>_rdram.json   256 bytes at each overlay VRAM base, so analyze_profile.py can tell
//                                 which overlay was resident when naming shared-VRAM addresses
//        <outPrefix>_{start,mid,end}.png  screenshots to confirm the window really was gameplay
//
// The menu route was worked out by screenshot on the retail US ROM (it should also hold for builds
// that keep the same frontend): Start/A alternately skips the intros, picks the first save slot,
// fills the name with "AAAAAA" until it auto-completes, picks Easy and lands on the loadout screen;
// A presses Play; ~15 s of landing cutscene; A pages through the "Mission Directive" dialogue.
// All waits are emulated time, so the run is deterministic for a given ROM.
const [rom, out, secsArg, ...baseArgs] = ares.args;
const overlayBases = baseArgs.length ? baseArgs.map(Number) : [0x80070270, 0x802D4CD0];  // retail
const secs = Number(secsArg || 10);
ares.setRenderer("angrylion");
ares.loadRom(rom);
ares.resume();
const p1 = ares.controller(1);
const press = (b, hold = 0.1) => { p1.hold(b); ares.wait(hold); p1.release(b); ares.wait(0.2); };
const hex = (buf) => Array.from(new Uint8Array(buf), b => b.toString(16).padStart(2, '0')).join('');

// boot -> intro -> slot -> name "AAAAAA" -> Easy -> loadout screen
ares.wait(6);
for (let k = 0; k < 14; k++) { press(k % 2 ? "A" : "Start"); ares.wait(1.3); }
ares.wait(2);
press("A");                 // Play
ares.wait(15);              // landing cutscene, then the "Mission Directive" box
for (let k = 0; k < 12; k++) { press("A"); ares.wait(1.0); }   // page through the dialogue
ares.wait(2);
ares.screenshot().save(`${out}_start.png`);

// Profile window: walk into the open field (stick back = away from the landing craft),
// curving left and right so the camera and terrain streaming keep changing.
ares.cpuProfileStart();
const t0 = ares.frameCount();
const steps = Math.round(secs / 0.5);
for (let s = 0; s < steps; s++) {
  const turn = [0, 0.6, 0, -0.6][s % 4];
  p1.stick(turn, -1.0);
  ares.wait(0.5);
  if (s == Math.floor(steps / 2)) ares.screenshot().save(`${out}_mid.png`);
}
p1.clear();
const prof = ares.cpuProfile({source: "swaps"});
const total = ares.cpuProfile({source: "total"});
ares.cpuProfileStop();
ares.screenshot().save(`${out}_end.png`);
prof.viTicks = ares.frameCount() - t0;
prof.seconds = secs;
total.seconds = secs;
const rd = {};
for (const a of overlayBases)
  rd[(a >>> 0).toString(16)] = hex(ares.readRdram(a, 256));
ares.writeFile(`${out}_swaps.json`, JSON.stringify(prof));
ares.writeFile(`${out}_total.json`, JSON.stringify(total));
ares.writeFile(`${out}_rdram.json`, JSON.stringify(rd));
console.log(`frames(swaps)=${prof.frames} viTicks=${prof.viTicks} rows=${prof.rows.length} symbols=${prof.symbolsLoaded}`);
