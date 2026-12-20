// ares-test state.js <rom> <out.json> <showDemoText> <D_800313C8> <D_80052ACA> <gameplayMode> <cpuFramePrepTime>
// Hashes alienInstances and vehicleInstances at fixed demo updates, to show a change keeps game state identical.
// alienInstances/vehicleInstances addresses below are for the EU SC64 demo build; update them if they move.
const [rom, out, demo, flag, phase, mode, cpu] = ares.args; const AI=0x800464d0, VI=0x8004c010;
ares.setRenderer("none"); ares.setHomebrew(true); ares.loadRom(rom); ares.resume();
let last=-1, g=0; const res={}; const at=new Set([651,700,800,900,1000,1100,1200,1251]);
function h(buf){let x=2166136261>>>0; const u=new Uint8Array(buf); for(const b of u){x^=b; x=Math.imul(x,16777619)>>>0;} return x.toString(16);}
for (let vi=1; vi<40000; vi++) { ares.waitVI(); const c=ares.read32(+cpu); if (c===last) continue; last=c;
  if (!ares.read32(+demo) || !(ares.read16(+flag)&8) || ares.read8(+phase)!==0 || ares.read32(+mode)!==1) continue;
  g++; if (at.has(g)) { const a=ares.readRdram(AI,0x50*255), v=ares.readRdram(VI,0x400); const raw=new Uint8Array(a);
    let pos=[]; for(let i=0;i<255;i++){ if(raw[i*0x50+0x1a]) pos.push(i+":"+raw[i*0x50+0x1a]+":"+((raw[i*0x50]<<8)|raw[i*0x50+1])+","+((raw[i*0x50+4]<<8)|raw[i*0x50+5])); }
    res[g]={aliens:h(a), veh:h(v), vi, n:pos.length, pos:pos.join(" ")}; }
  if (g>=1251) break; }
ares.writeFile(out, JSON.stringify(res)); console.log("done", g);
