// Run only with the pinned Nobody checkout, under Node's permission model.
// Upstream geometry and age parameters are generated offline, never loaded
// from a network or embedded into the engine. Redirect stdout to a JSON file.
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import {endianness} from 'node:os';

if(process.argv.length!==3 || endianness()!=='LE')throw Error('Expected Nobody checkout on little endian host');
const source=file=>import(pathToFileURL(resolve(process.argv[2],'src',file)));
const {ADAM}=await source('sozlesme/kisi.ts');
const {agizKur,agizYas}=await source('agiz/kur.ts');
const {dilAg,DIL0}=await source('agiz/dil.ts');
const {agirlik}=await source('yas/yas.ts');
const mouth=agizKur(ADAM), tongue=dilAg(DIL0,mouth.k);
if(mouth.dis.length!==28)throw Error('Expected 28 teeth');
function encode(data){
  return Buffer.from(data.buffer,data.byteOffset,data.byteLength).toString('base64');
}
const ages={};
for(const age of [8,24,58,90])ages[age]=Array.from(agizYas(mouth.dis,ADAM,age).Y);
const data={version:1,ages,mature:agirlik(34)[2],
  surfaces:[[encode(mouth.kose),encode(mouth.ucgen2)],[encode(tongue.v),encode(tongue.u2)]]};
process.stdout.write(JSON.stringify(data));
