import fs from 'node:fs';
import path from 'node:path';
import {spawn} from 'node:child_process';
import assert from 'node:assert/strict';
const cfg=process.argv[2],dir=path.resolve('build-vs/stage9510');
assert(['Release','Debug'].includes(cfg));
const model=path.resolve('testapp/ASMT/TreePuller2.asmt');
const units=JSON.parse(fs.readFileSync('build-vs/stage959/Release-original-TreePuller2-A-base.json')).meta.match(/^units (.+)$/m)[1];
const [L,T]=units.split(' ').map(Number);
async function run(id,mode,factor=1,src){
    const cwd=dir+'/'+cfg+id;
    fs.mkdirSync(cwd,{recursive:true});
    const env={...process.env,TP_FACTOR:String(factor),TP_L:String(mode==='I'?1:L),TP_T:String(mode==='I'?1:T)};
    delete env.TREE957_FINAL;delete env.TREE957_WEIGHTS;delete env.TP_INPUT;
    if(src)env.TP_INPUT=dir+'/'+cfg+src+'/state.txt';
    if(mode==='M')env.TREE957_WEIGHTS=units;
    const p=spawn(dir+'/tree'+cfg+'.exe',[model,'D',mode==='I'?'I':'A',cwd+'/out.bin'],{cwd,env,windowsHide:true});
    let text='',meta='';
    p.stdout.on('data',b=>text+=b);p.stderr.on('data',b=>meta+=b);
    const code=await new Promise(resolve=>p.on('close',resolve));
    fs.writeFileSync(cwd+'/out.log',text+'\n'+meta);
    const steps=(text.match(/PROBE accepted /g)||[]).length;
    const status=code===0?'ok':/specified minimum/.test(meta)?'minStep':/too demanding/.test(meta)?'retryLimit':'error';
    console.log(id,status,steps);
    assert([0,3].includes(code)&&status!=='error',meta.slice(-450));
    if(mode!=='I')assert.equal(meta.match(/^units (.+)$/m)[1],units);
    fs.writeFileSync(cwd+'/out.json',JSON.stringify({id,mode,factor,src,status,steps,meta}));
}
if(process.argv[3]!=='cross'){
    await Promise.all([run('I','I'),run('A','A'),run('M','M')]);
    await Promise.all([run('C','A',L*L),run('CM','M',L*L),run('R','I',1/(L*L)),
        run('IA','A',1,'I'),run('IM','M',1,'I'),run('AI','I',1,'A')]);
}
if(cfg==='Release')await Promise.all([run('CI','A',L*L,'I'),run('AC','A',1,'C')]);
