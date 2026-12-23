import fs from 'node:fs';
import path from 'node:path';
import {spawn} from 'node:child_process';
import assert from 'node:assert/strict';
const bin=path.resolve('build-vs/stage957'),cfg=process.argv[2];
const repeat=process.env.TREE_REPEAT==='1';
const dir=repeat?path.resolve('build-vs/stage959'):bin;
fs.mkdirSync(dir,{recursive:true});
assert(['Release','Debug'].includes(cfg));
const queue=[];
for(const name of fs.readdirSync('testapp/ASMT').filter(f=>/^TreePuller.*\.asmt$/.test(f))){
    const file=path.resolve('testapp/ASMT',name);
    for(const mode of ['I','A','M']){
        // Preserve the primary collection's historical result keys.
        const id='original-'+name.slice(0,-5),tag=id+'-'+mode;
        for(const policy of ['base','final']){
            const key=tag+'-'+policy;
            if(cfg==='Debug'){
                if(!fs.existsSync(dir+'/Release-'+key+'.json'))continue;
                const prev=JSON.parse(fs.readFileSync(dir+'/Release-'+key+'.json'));
                if(prev.status==='ok'&&!prev.checks)continue;
                if(prev.status==='timeout')continue;
            }
            const prefix=dir+'/'+cfg+'-'+key;
            if(process.argv[3] && !new RegExp(process.argv[3]).test(key))continue;
            if(fs.existsSync(prefix+'.json')){
                if(JSON.parse(fs.readFileSync(prefix+'.json')).status!=='timeout')continue;
                fs.copyFileSync(prefix+'.json',prefix+'.timeout');
            }
            queue.push({prefix,mode,policy,id,file,tag});
        }
    }
}
// Generate all scales from the current models before starting the momentum controls.
async function run(pending){
    while(pending.length){
        const {prefix,mode,policy,id,file,tag}=pending.shift();
        const cwd=prefix+'-work',env={...process.env};
        delete env.TREE957_FINAL;delete env.TREE957_WEIGHTS;
        if(policy==='final')env.TREE957_FINAL='1';
        if(mode==='M'){
            const raw=JSON.parse(fs.readFileSync(repeat?dir+'/Release-'+id+'-A-base.json':'build-vs/stage951/'+id+'-D-A-Release.json'));
            const units=raw.meta.match(/^units (.+)$/m)?.[1];
            if(repeat)assert(units&&units.split(' ').length===3&&units.split(' ').every(x=>Number(x)>0));
            if(units)env.TREE957_WEIGHTS=units;
        }
        fs.mkdirSync(cwd,{recursive:true});
        const child=spawn(bin+'/tree'+cfg+'.exe',[file,'D',mode==='I'?'I':'A',prefix+'.bin'],{cwd,env,windowsHide:true});
        let meta='',text='',timeout=false;
        child.stdout.on('data',b=>text+=b);
        child.stderr.on('data',b=>meta+=b);
        const timer=setTimeout(()=>{timeout=true;child.kill()},1800000);
        const code=await new Promise(resolve=>child.on('close',resolve));
        clearTimeout(timer);
        const events=text.split(/\r?\n/).filter(l=>l.startsWith('PROBE '));
        const count=s=>events.filter(l=>l.startsWith('PROBE '+s)).length;
        const accepted=events.filter(l=>l.startsWith('PROBE accepted '));
        const passes=accepted.filter(l=>l.split(' ')[3]==='1');
        assert(passes.every(l=>Number(l.split(' ')[4])<=1.0));
        const status=timeout?'timeout':code===0?'ok':code===3?'stop':'error';
        fs.writeFileSync(prefix+'.events',events.join('\n'));
        const result={tag,policy,code,status,meta,weights:env.TREE957_WEIGHTS,checks:count('check'),pass:count('pass'),used:passes.length,steps:accepted.length,last:accepted.at(-1),tail:text.slice(-500)};
        fs.writeFileSync(prefix+'.json',JSON.stringify(result));
        console.log(tag,policy,status,result.checks,result.pass,result.used,result.steps);
    }
}
for(const pending of repeat?[queue.filter(x=>x.mode==='A'),queue.filter(x=>x.mode!=='A')]:[queue]){
    await Promise.all(Array.from({length:cfg==='Release'?5:3},()=>run(pending)));
}
