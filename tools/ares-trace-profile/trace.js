// ares-test trace.js <rom> <out prefix> <start update> <updates> <showDemoText> <D_800313C8> <D_80052ACA> <gameplayMode> <cpuFramePrepTime>
// Writes <out>.xtrace: a CPU execution trace of normal-mode attract-demo updates (counted like sc64_profile.h).
const a = ares.args, rom=a[0], out=a[1], start=+a[2], n=+a[3];
const [DEMO, FLAG, PHASE, MODE, CPU] = a.slice(4,9).map(Number);
ares.setRenderer("none"); ares.setHomebrew(true); ares.loadRom(rom); ares.resume();
let last=-1, g=0, state=0;
for (let vi=1; vi<40000; vi++) {
  ares.waitVI();
  const cpu = ares.read32(CPU); if (cpu===last) continue; last=cpu;
  if (!ares.read32(DEMO) || !(ares.read16(FLAG)&8) || ares.read8(PHASE)!==0 || ares.read32(MODE)!==1) continue;
  g++;
  if (state===0 && g>=start) { ares.cpuTraceStart(out+".xtrace", {maxBytes: 3e9}); state=1; }
  else if (state===1 && g>=start+n) { const st=ares.cpuTraceStop(); ares.writeFile(out+".json", JSON.stringify(st)); console.log(JSON.stringify(st)); break; }
}
console.log("g="+g);
