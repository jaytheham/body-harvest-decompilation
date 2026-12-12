// Greece performance scenario with 2× terrain and 20 living aliens.
const [rom, out, framesS, frameS, modeS, cpuS, gfxS, instS, distanceS, memoryS, shieldS, settingsS, ...baseArgs] = ares.args;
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
const distanceA = Number(distanceS), memoryA = Number(memoryS);
const shieldA = Number(shieldS), settingsA = Number(settingsS);
let vi = 0;
const frame = () => ares.read32(frameA);
const normal = () => (ares.read32(modeA) >>> 0) === 1;
while (!normal() && vi < 3000) { ares.waitVI(); vi++; }
if (!normal()) throw new Error("Failed to enter normal Greece gameplay");
const p2 = ares.controller(2);
p2.hold("C-Up");
for (let i = 0; i < 60 && ares.read32(distanceA) !== 2; i++) ares.waitVI();
p2.release("C-Up");
if (ares.read32(distanceA) !== 2) throw new Error("Failed to activate the 2× terrain stress fixture");
vi = 0;
const settle = frame() + 40;
while (frame() < settle && vi < 500) { ares.waitVI(); vi++; }
if (frame() < settle) {
  ares.screenshot().save(`${out}_stalled.png`);
  const registers = {};
  for (const address of [0xa4040000, 0xa4040004, 0xa4040010, 0xa4080000,
                         0xa4100000, 0xa4100004, 0xa4100008, 0xa410000c]) {
    registers[address.toString(16)] = ares.read32(address).toString(16);
  }
  ares.writeFile(`${out}_stall.json`, JSON.stringify({
    frame: frame(), target: settle, mode: ares.read32(modeA), distance: ares.read32(distanceA),
    stats: alienStats(), registers
  }));
  throw new Error(`Warmup stalled at frame ${frame()} (target ${settle}, mode ${ares.read32(modeA)})`);
}

function alienStats() {
  const A = new Uint8Array(ares.readRdram(instA, 0x50 * 255));
  let alive = 0, active = 0, inView = 0, dead = 0; const types = {};
  for (let i = 0; i < 255; i++) {
    const o = i * 0x50, t = A[o + 0x1a]; if (t < 2) continue;
    const f = ((A[o+0x20]<<24)|(A[o+0x21]<<16)|(A[o+0x22]<<8)|A[o+0x23]) >>> 0;
    if (f & 0x300000) { dead++; continue; }
    alive++; types[t] = (types[t] || 0) + 1;
    if (f & 0x400) active++;
    if (f & 0x10000000) inView++;
  }
  return { gameFrame: frame(), alive, active, inView, dead, types };
}
function checkWorkload(stats) {
  const distance = ares.read32(distanceA), memory = ares.read32(memoryA);
  const invincible = ares.read32(shieldA) === 1, option = (ares.read8(settingsA) & 0x10) !== 0;
  if (!normal() || distance !== 2 || memory < 0x800000 || stats.alive !== 20 || !invincible || !option) {
    throw new Error(`Invalid workload at frame ${frame()}: alive=${stats.alive}, mode=${ares.read32(modeA)}, distance=${distance}, memory=${memory}, invincible=${invincible}, option=${option}`);
  }
}

const stats = { start: alienStats() };
checkWorkload(stats.start);
let minActive = stats.start.active, maxActive = stats.start.active;
let minInView = stats.start.inView, maxInView = stats.start.inView;
ares.screenshot().save(`${out}_start.png`);
if (nFrames === 0) {
  console.log(`Warmup completed at frame ${frame()} with ${stats.start.alive} living aliens`);
  ares.exit(0);
}
const f0 = frame(), vi0 = vi, fEnd = f0 + nFrames, fMid = f0 + (nFrames >> 1);
const samples = []; let lastCpu = ares.read32(cpuA), lastGfx = ares.read32(gfxA), shot = false;
let lastFrame = f0, lastAdvance = vi;
ares.cpuProfileStart();
while (frame() < fEnd && vi - lastAdvance < 120) {
  // turn on the spot, changing direction every 60 game frames, so the camera sweeps across the swarm
  const g = frame() - f0;
  p1.stick([0.6, 0, -0.6, 0][Math.floor(g / 60) % 4], 0);
  ares.waitVI(); vi++;
  const current = alienStats();
  checkWorkload(current);
  if (current.gameFrame !== lastFrame) {
    lastFrame = current.gameFrame;
    lastAdvance = vi;
  }
  minActive = Math.min(minActive, current.active);
  maxActive = Math.max(maxActive, current.active);
  minInView = Math.min(minInView, current.inView);
  maxInView = Math.max(maxInView, current.inView);
  const cpu = ares.read32(cpuA), gfx = ares.read32(gfxA), mode = ares.read32(modeA) >>> 0;
  const r = [vi - vi0, mode, frame() - f0, -1, -1];
  if (cpu !== lastCpu) { r[3] = cpu; lastCpu = cpu; }
  if (gfx !== lastGfx) { r[4] = gfx; lastGfx = gfx; }
  samples.push(r);
  if (!shot && frame() >= fMid) { shot = true; stats.mid = alienStats(); ares.screenshot().save(`${out}_mid.png`); }
}
if (frame() !== fEnd) throw new Error(`Expected ${fEnd}, reached ${frame()}`);
const prof = ares.cpuProfile({ source: "swaps" }); const total = ares.cpuProfile({ source: "total" });
ares.cpuProfileStop(); p1.clear();
stats.end = alienStats();
ares.screenshot().save(`${out}_end.png`);
prof.viTicks = vi - vi0; prof.seconds = (vi - vi0) / 59.826; total.seconds = prof.seconds;
prof.gameFrames = frame() - f0;
const rd = {}; for (const a of overlayBases) rd[(a >>> 0).toString(16)] = hex(ares.readRdram(a, 256));
ares.writeFile(`${out}_swaps.json`, JSON.stringify(prof)); ares.writeFile(`${out}_total.json`, JSON.stringify(total));
ares.writeFile(`${out}_rdram.json`, JSON.stringify(rd));
ares.writeFile(`${out}_timers.json`, JSON.stringify({ gameFrames: prof.gameFrames, fields: vi - vi0, distance: 2, terrainOptionEveryField: true, invincibleEveryField: true, aliveEveryField: 20, minActive, maxActive, minInView, maxInView, stats, rows: samples }));
console.log(`gameFrames=${prof.gameFrames} fields=${vi - vi0} swaps=${prof.frames} alive=${stats.start.alive}/${stats.mid && stats.mid.alive}/${stats.end.alive} inView=${stats.start.inView}/${stats.mid && stats.mid.inView}/${stats.end.inView}`);
