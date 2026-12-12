// Alien stress profile: cold boot -> Greece (same menu route as tools/ares-cpu-profiler/profile_greece.js) on a
// PERF_ALIEN_STRESS=1 build, which spawns 80 aliens around the (invincible) player on the first normal update.
// The window is fixed in game frames (D_80052A8C), and the stick input is keyed to the game frame, so two builds
// play the same input over the same number of game frames even if their frame rates differ.
// args: rom out frames frameA modeA cpuA gfxA alienInstA overlayBase...
const [rom, out, framesS, frameS, modeS, cpuS, gfxS, instS, ...baseArgs] = ares.args;
const nFrames = Number(framesS), frameA = Number(frameS), modeA = Number(modeS), cpuA = Number(cpuS), gfxA = Number(gfxS), instA = Number(instS);
const overlayBases = baseArgs.map(Number);
const hex = (buf) => Array.from(new Uint8Array(buf), b => b.toString(16).padStart(2, '0')).join('');
ares.setRenderer("angrylion"); ares.loadRom(rom); ares.resume();
const p1 = ares.controller(1);
const press = (b, hold = 0.1) => { p1.hold(b); ares.wait(hold); p1.release(b); ares.wait(0.2); };
ares.wait(6);
for (let k = 0; k < 14; k++) { press(k % 2 ? "A" : "Start"); ares.wait(1.3); }
ares.wait(2); press("A"); ares.wait(15);
for (let k = 0; k < 12; k++) { press("A"); ares.wait(1.0); }
// settle: wait until normal gameplay, then 40 more game frames so the swarm has closed in
let vi = 0;
const frame = () => ares.read32(frameA);
const normal = () => (ares.read32(modeA) >>> 0) === 1;
while (!normal() && vi < 3000) { ares.waitVI(); vi++; }
const settle = frame() + 40;
while (frame() < settle && vi < 6000) { ares.waitVI(); vi++; }

function alienStats() {
  const A = new Uint8Array(ares.readRdram(instA, 0x50 * 255));
  let alive = 0, active = 0, inView = 0, dead = 0; const types = {};
  for (let i = 0; i < 255; i++) {
    const o = i * 0x50, t = A[o + 0x1a]; if (!t) continue;
    const f = ((A[o+0x20]<<24)|(A[o+0x21]<<16)|(A[o+0x22]<<8)|A[o+0x23]) >>> 0;
    if (f & 0x100000) { dead++; continue; }
    if (t >= 3) { alive++; types[t] = (types[t] || 0) + 1; }
    if (f & 0x400) active++;
    if (f & 0x10000000) inView++;
  }
  return { gameFrame: frame(), alive, active, inView, dead, types };
}
const stats = { start: alienStats() };
ares.screenshot().save(`${out}_start.png`);
const f0 = frame(), vi0 = vi, fEnd = f0 + nFrames, fMid = f0 + (nFrames >> 1);
const samples = []; let lastCpu = ares.read32(cpuA), lastGfx = ares.read32(gfxA), shot = false;
ares.cpuProfileStart();
while (frame() < fEnd && vi < vi0 + 20000) {
  // turn on the spot, changing direction every 60 game frames, so the camera sweeps across the swarm
  const g = frame() - f0;
  p1.stick([0.6, 0, -0.6, 0][Math.floor(g / 60) % 4], 0);
  ares.waitVI(); vi++;
  const cpu = ares.read32(cpuA), gfx = ares.read32(gfxA), mode = ares.read32(modeA) >>> 0;
  const r = [vi - vi0, mode, frame() - f0, -1, -1];
  if (cpu !== lastCpu) { r[3] = cpu; lastCpu = cpu; }
  if (gfx !== lastGfx) { r[4] = gfx; lastGfx = gfx; }
  samples.push(r);
  if (!shot && frame() >= fMid) { shot = true; stats.mid = alienStats(); ares.screenshot().save(`${out}_mid.png`); }
}
const prof = ares.cpuProfile({ source: "swaps" }); const total = ares.cpuProfile({ source: "total" });
ares.cpuProfileStop(); p1.clear();
stats.end = alienStats();
ares.screenshot().save(`${out}_end.png`);
prof.viTicks = vi - vi0; prof.seconds = (vi - vi0) / 59.826; total.seconds = prof.seconds;
prof.gameFrames = frame() - f0;
const rd = {}; for (const a of overlayBases) rd[(a >>> 0).toString(16)] = hex(ares.readRdram(a, 256));
ares.writeFile(`${out}_swaps.json`, JSON.stringify(prof)); ares.writeFile(`${out}_total.json`, JSON.stringify(total));
ares.writeFile(`${out}_rdram.json`, JSON.stringify(rd));
ares.writeFile(`${out}_timers.json`, JSON.stringify({ rom, gameFrames: prof.gameFrames, fields: vi - vi0, stats, rows: samples }));
console.log(`gameFrames=${prof.gameFrames} fields=${vi - vi0} swaps=${prof.frames} alive=${stats.start.alive}/${stats.mid && stats.mid.alive}/${stats.end.alive} inView=${stats.start.inView}/${stats.mid && stats.mid.inView}/${stats.end.inView}`);
