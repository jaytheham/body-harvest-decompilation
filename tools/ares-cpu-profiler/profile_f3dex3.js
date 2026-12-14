// US Greece renderer benchmark from a cold boot. Addresses come from the ROM's link map.
// ares-test profile_f3dex3.js ROM OUT land|water MODE FRAME CPU GFX PHASE PLAYER WATER_LEVEL
const [rom, out, route, ...addresses] = ares.args;
const [mode, gameFrame, cpu, gfx, phase, player, waterLevel] = addresses.map(Number);
if ((route !== "land" && route !== "water") || addresses.length !== 7 || addresses.some(a => !Number(a))) {
  throw new Error("Expected ROM OUT land|water MODE FRAME CPU GFX PHASE PLAYER WATER_LEVEL");
}

ares.setRenderer("angrylion");
ares.loadRom(rom);
ares.resume();
const p1 = ares.controller(1);

function press(button) {
  p1.hold(button);
  ares.wait(0.1);
  p1.release(button);
  ares.wait(0.2);
}

function atFrame(target) {
  let stalled = 0;
  let frame = ares.read32(gameFrame);
  while (frame < target && stalled < 120) {
    ares.waitVI();
    const next = ares.read32(gameFrame);
    stalled = next === frame ? stalled + 1 : 0;
    frame = next;
  }
  if (frame !== target) throw new Error("Expected gameplay frame " + target + ", reached " + frame);
}

function position() {
  const entity = ares.read32(player) >>> 0;
  return [0, 2, 4].map(offset => (ares.read16(entity + offset) << 16) >> 16);
}

// Start a fresh Easy game, select Play, then clear the landing dialogue.
ares.wait(6);
for (let i = 0; i < 14; i++) {
  press(i % 2 ? "A" : "Start");
  ares.wait(1.3);
}
ares.wait(2);
press("A");
ares.wait(15);
for (let i = 0; i < 50 && ares.read32(mode) !== 1; i++) {
  press("A");
  ares.wait(1);
}
ares.wait(2);
if (ares.read32(mode) !== 1 || ares.read8(phase) === 3) throw new Error("Greece gameplay was not reached");

let start = 300;
let length = 200;
if (route === "water") {
  atFrame(295);
  p1.stick(1, 0);
  atFrame(335);
  p1.stick(0, -1);
  start = 445;
  length = 100;
}
atFrame(start);

const rows = [];
const startPosition = position();
const level = ares.read32(waterLevel);
ares.screenshot().save(out + "_start.png");
let fields = 0, lastAdvance = 0, lastFrame = start, waterFrames = 0;
let lastCpu = ares.read32(cpu), lastGfx = ares.read32(gfx);
while (lastFrame < start + length && fields - lastAdvance < 120) {
  if (route === "land") p1.stick([0, 0.6, 0, -0.6][Math.floor((lastFrame - start) / 10) % 4], -1);
  ares.waitVI();
  fields++;
  const frame = ares.read32(gameFrame), c = ares.read32(cpu), g = ares.read32(gfx);
  if (frame !== lastFrame) {
    lastAdvance = fields;
    if (position()[1] <= level) waterFrames++;
  }
  rows.push([fields, frame, c === lastCpu ? -1 : c, g === lastGfx ? -1 : g]);
  lastFrame = frame;
  lastCpu = c;
  lastGfx = g;
}
ares.screenshot().save(out + "_end.png");
ares.writeFile(out + ".json", JSON.stringify({
  route, start, frames: lastFrame - start, fields, rows, waterFrames, level,
  startPosition, endPosition: position(),
}));
if (lastFrame !== start + length) throw new Error("Graphics benchmark stalled at frame " + lastFrame);
if (route === "water" && !waterFrames) throw new Error("Shoreline route did not reach the water");
