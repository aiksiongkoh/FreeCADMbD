import fs from 'node:fs';
import path from 'node:path';
import {spawn} from 'node:child_process';
import assert from 'node:assert/strict';
const cfg=process.argv[2],dir=path.resolve('build-vs/tree958');
assert(['Release','Debug'].includes(cfg));
const jobs=[];
for(const name of ['TreePuller1152026','TreePullerInitialVel','TreePuller','TreePuller2'])
for(const mode of ['I','A']){
    if(process.argv[3]&&name!==process.argv[3])continue;
    const id='original-'+name+'-'+mode;
    if(cfg==='Debug'&&JSON.parse(fs.readFileSync(dir+'/Release-'+id+'.json')).code===0)continue;
    jobs.push({id,file:path.resolve('testapp/ASMT',name+'.asmt'),mode});
}
async function run(){
    while(jobs.length){
        const {id,file,mode}=jobs.shift(),prefix=dir+'/'+cfg+'-'+id,cwd=prefix+'-work';
        fs.mkdirSync(cwd,{recursive:true});
        const child=spawn(dir+'/survey'+cfg+'.exe',[file,'D',mode,prefix+'.bin'],{cwd,windowsHide:true});
        let meta='',tail='';
        child.stdout.on('data',b=>tail=(tail+b).slice(-1000));
        child.stderr.on('data',b=>meta+=b);
        const code=await new Promise(resolve=>child.on('close',resolve));
        fs.writeFileSync(prefix+'.json',JSON.stringify({file,code,meta,tail}));
        console.log(id,code,meta.match(/^rows .+/m)?.[0],meta.match(/^stop .+/m)?.[0]);
    }
}
await Promise.all(Array.from({length:4},run));
