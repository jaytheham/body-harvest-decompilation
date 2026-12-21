// Logs F3DEX3's default performance counters for each outdoor demo gameplay update.
// ares-test f3dex3_counters.js ROM OUT showDemoText D_800313C8 D_80052ACA gameplayMode cpuFramePrepTime YIELD_BUFFER
// Addresses come from the build's map (YIELD_BUFFER is D_80160B00). Each line: update, vertices,
// triangles drawn, triangles started on the RSP, rectangles, RSP cycles stalled on a full RDP FIFO.
// ares does not time the RDP, so the stall count is only meaningful on hardware (SC64_TRACE_F3DEX3).
const [rom, out, demo, flag, phase, mode, cpu, yb] = ares.args;
ares.setRenderer("none"); ares.setHomebrew(true); ares.loadRom(rom); ares.resume();
let last = -1, g = 0; const lines = []; const footer = (+yb) + 0xC00 - 0x18;
for (let vi = 1; vi < 40000; vi++) {
  ares.waitVI(); const c = ares.read32(+cpu); if (c === last) continue; last = c;
  if (!ares.read32(+demo) || !(ares.read16(+flag) & 8) || ares.read8(+phase) !== 0 || ares.read32(+mode) !== 1) continue;
  g++;
  if (g >= 650) {
    const w0 = ares.read32(footer), w1 = ares.read32(footer + 4), w2 = ares.read32(footer + 8);
    lines.push([g, w0 >>> 16, w0 & 0xffff, w1 >>> 14, w1 & 0x3fff, w2].join(" "));
  }
  if (g >= 1550) break;
}
ares.writeFile(out, lines.join("\n")); console.log("done", g);
