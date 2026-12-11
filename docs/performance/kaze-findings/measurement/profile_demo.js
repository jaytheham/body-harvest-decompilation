// args: rom out startFrame endFrame demoAddr modeAddr frameAddr overlayBase...
const [rom, out, sfS, efS, demoS, modeS, frameS, ...baseArgs] = ares.args;
const demoA = Number(demoS), modeA = Number(modeS), frameA = Number(frameS), sf = Number(sfS), ef = Number(efS);
const overlayBases = baseArgs.map(Number);
const hex = (buf) => Array.from(new Uint8Array(buf), b => b.toString(16).padStart(2, '0')).join('');
ares.setRenderer("angrylion"); ares.loadRom(rom); ares.resume();
let vi = 0;
const inDemo = () => ares.read32(demoA) === 1 && (ares.read32(modeA) >>> 0) === 1;
while (!(inDemo() && ares.read32(frameA) >= sf) && vi < 20000) { ares.waitVI(); vi++; }
const vi0 = vi; ares.cpuProfileStart();
let shot = false;
while (ares.read32(frameA) < ef && vi < 30000) { ares.waitVI(); vi++; if (!shot && ares.read32(frameA) >= (sf+ef)/2) { shot = true; ares.screenshot().save(`${out}_mid.png`); } }
const prof = ares.cpuProfile({source: "swaps"}); const total = ares.cpuProfile({source: "total"});
ares.cpuProfileStop(); ares.screenshot().save(`${out}_end.png`);
prof.viTicks = vi - vi0; prof.seconds = (vi - vi0) / 59.826; total.seconds = prof.seconds;
const rd = {}; for (const a of overlayBases) rd[(a >>> 0).toString(16)] = hex(ares.readRdram(a, 256));
ares.writeFile(`${out}_swaps.json`, JSON.stringify(prof)); ares.writeFile(`${out}_total.json`, JSON.stringify(total));
ares.writeFile(`${out}_rdram.json`, JSON.stringify(rd));
console.log(`startVI=${vi0} endVI=${vi} swaps=${prof.frames}`);
