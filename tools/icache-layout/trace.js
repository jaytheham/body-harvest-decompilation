// args: rom out startFrame nFrames [maxBytes]
// counts demo gameplay frames as sc64_profile.h does (window = frames 31..631)
const a = ares.args, rom = a[0], out = a[1], start = +a[2], n = +a[3], maxB = +(a[4] || 1.4e9);
const DEMO = 0x800460d4, FLAG = 0x8002ea60, PHASE = 0x80050b6a, MODE = 0x80050b7c, CPU = 0x80050bd8;
ares.setRenderer("none");
ares.setHomebrew(true);
ares.loadRom(rom); ares.resume();
let last = -1, g = 0, state = 0, vi = 0; const t0 = Date.now();
while (vi < 60 * 400) {
  ares.waitVI(); vi++;
  const cpu = ares.read32(CPU);
  if (cpu === last) continue; last = cpu;
  const ok = ares.read32(DEMO) && ((ares.read32(FLAG) >>> 16) & 8) && ares.read8(PHASE) === 0 && (ares.read32(MODE) >>> 0) === 1;
  if (!ok) continue;
  g++;
  if (state === 0 && g >= start) { ares.cpuTraceStart(out + ".xtrace", {maxBytes: maxB}); state = 1; }
  else if (state === 1 && g >= start + n) { const st = ares.cpuTraceStop(); st.vi = vi; st.wall = (Date.now()-t0)/1000; ares.writeFile(out + ".json", JSON.stringify(st)); console.log(JSON.stringify(st)); break; }
}
console.log("g=" + g + " vi=" + vi + " wall=" + (Date.now() - t0) / 1000);
