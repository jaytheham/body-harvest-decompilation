// args: rom outPath cpuAddr gfxAddr modeAddr demoAddr phaseAddr frameAddr maxSeconds
const a = ares.args;
const rom = a[0], outPath = a[1];
const cpuA = parseInt(a[2]), gfxA = parseInt(a[3]), modeA = parseInt(a[4]), demoA = parseInt(a[5]), phaseA = parseInt(a[6]), frameA = parseInt(a[7]);
const maxVI = Math.round(parseFloat(a[8] || "400") * 60);
ares.setRenderer(a[9] || "none");
ares.loadRom(rom);
ares.resume();
const rows = []; const shotAt=[300,900,1500]; let shotIdx=0, shotLeft=0, shotK=0;
let lastCpu = -1, lastGfx = -1, started = false, ended = false, vi = 0, startVI = -1;
const t0 = Date.now();
while (vi < maxVI) {
  ares.waitVI(); vi++;
  const demo = ares.read32(demoA), mode = ares.read32(modeA) >>> 0, phase = ares.read8(phaseA), frame = ares.read32(frameA);
  const cpu = ares.read32(cpuA), gfx = ares.read32(gfxA);
  if (!started && demo === 1 && mode !== 13) { started = true; startVI = vi; }
  if (started && (demo !== 1 || mode === 13 || mode === 15 || phase === 3)) { ended = true; break; }
  if (started) {
    const r = [vi, mode, phase, frame, -1, -1];
    if (cpu !== lastCpu) { r[4] = cpu; lastCpu = cpu; }
    if (gfx !== lastGfx) { r[5] = gfx; lastGfx = gfx; }
    rows.push(r);
    if (shotLeft === 0 && shotIdx < shotAt.length && frame >= shotAt[shotIdx] && mode === 1) { shotLeft = 6; shotK = 0; }
    if (shotLeft > 0) { ares.screenshot().save(outPath.replace('.json','') + '_f' + shotAt[shotIdx] + '_' + shotK + '.png'); shotK++; shotLeft--; if (shotLeft === 0) shotIdx++; }
  }
}
const shot = ares.screenshot();
ares.writeFile(outPath, JSON.stringify({ rom, startVI, endVI: vi, ended, wallSec: (Date.now() - t0) / 1000, rows }));
console.log("done startVI=" + startVI + " endVI=" + vi + " ended=" + ended + " wall=" + (Date.now() - t0) / 1000);
