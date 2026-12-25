// tracew.js <rom> <out> <per> <syms...>: traces <per> updates at each of several demo updates
const a = ares.args, rom=a[0], out=a[1], n=+a[2];
const [DEMO, FLAG, PHASE, MODE, CPU] = a.slice(3,8).map(Number);
const W=[660,740,820,900,980,1060,1140,1220];
ares.setRenderer("none"); ares.setHomebrew(true); ares.loadRom(rom); ares.resume();
let last=-1, g=0, state=0, k=0;
for (let vi=1; vi<40000 && k<W.length; vi++) {
  ares.waitVI();
  const cpu = ares.read32(CPU); if (cpu===last) continue; last=cpu;
  if (!ares.read32(DEMO) || !(ares.read16(FLAG)&8) || ares.read8(PHASE)!==0 || ares.read32(MODE)!==1) continue;
  g++;
  if (state===0 && g>=W[k]) { ares.cpuTraceStart(out+"_"+k+".xtrace", {maxBytes: 1e9}); state=1; }
  else if (state===1 && g>=W[k]+n) { console.log(JSON.stringify(ares.cpuTraceStop())); state=0; k++; }
}
