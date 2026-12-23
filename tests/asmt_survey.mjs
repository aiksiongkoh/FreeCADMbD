import fs from 'node:fs';
import path from 'node:path';
import {spawn} from 'node:child_process';
const dir=path.resolve(process.env.ASMT_SURVEY_DIR||'build-vs/stage951');
fs.mkdirSync(dir,{recursive:true});
const cases=[];
for (const sub of ['', 'converted/']) for (const file of fs.readdirSync('testapp/ASMT/'+sub).sort()) {
    if (!file.endsWith('.asmt')) continue;
    const modes=file==='00backhoe.asmt'?['D','K']:[file.includes('Kine')||file==='quasikine.asmt'?'K':file==='springsStatic.asmt'?'S':'D'];
    for(const kind of modes) cases.push({file:sub+file,kind,id:(sub?'converted-':'original-')+file.slice(0,-5)+'-'+kind});
}
export {cases,dir};
const extended=process.argv[2]==='Extended';
const partial=process.argv[2]==='Partial';
const retry=process.argv[2]==='DebugRetry';
const conf=extended||partial?'Release':retry?'Debug':process.argv[2];
if (['Release','Debug'].includes(conf)) {
    const queue=[];
    for (const c of cases) for(const mode of ['I','A']) {
        const key=c.id+'-'+mode;
        if(extended && !c.file.includes('fourbot')) continue;
        if(partial) {
            const run=dir+'/'+key+(c.file.includes('fourbot')?'-Extended':'-Release');
            if(!fs.existsSync(run+'.json')||fs.existsSync(run+'.bin'))continue;
            const {status,meta}=JSON.parse(fs.readFileSync(run+'.json'));
            if(status!=='stop'||Number(meta.match(/^rows (\d+)/m)?.[1]||0)<2)continue;
        }
        if (conf==='Debug') {
            const longer=dir+'/'+key+'-Extended.json';
            const release=fs.existsSync(longer)?longer:dir+'/'+key+'-Release.json';
            if(!fs.existsSync(release)) continue;
            const status=JSON.parse(fs.readFileSync(release)).status;
            if(status==='ok'||status==='timeout') continue;
            if(retry && (c.file.includes('fourbot') || JSON.parse(fs.readFileSync(dir+'/'+key+'-Debug.json')).status!=='timeout'))continue;
        }
        if(!fs.existsSync(dir+'/'+key+'-'+process.argv[2]+'.json')) queue.push({...c,mode,key});
    }
    let done=0;
    async function run(){
        while(queue.length){
            const c=queue.shift(), prefix=dir+'/'+c.key+'-'+process.argv[2];
            const work=prefix+'-work';
            fs.mkdirSync(work,{recursive:true});
            const start=Date.now();
            const child=spawn(path.resolve('build-vs/survey951'+(partial?'Partial':conf)+'.exe'),[path.resolve('testapp/ASMT/'+c.file),c.kind,c.mode,prefix+'.bin'],{cwd:work,windowsHide:true});
            let tail='',meta='',trials=0,iters=0,last='',timeOut=false,fragment='';
            const timer=setTimeout(()=>{timeOut=true;child.kill()},extended||partial?1800000:retry?300000:conf==='Release'?90000:45000);
            child.stdout.on('data',b=>{
                const s=b.toString();
                tail=(tail+s).slice(-3000);
                const lines=(fragment+s).split('\n');fragment=lines.pop().slice(-2000);
                for(const l of lines)if(/^\d+ t=/.test(l)){
                    ++trials;iters+=Number(l.match(/ it=(\d+)/)?.[1]||0);last=l.trim();
                    if((extended||partial) && trials%500===0)fs.writeFileSync(prefix+'.progress',last);
                }
            });
            child.stderr.on('data',b=>{meta+=b.toString()});
            const code=await new Promise(resolve=>child.on('close',resolve));
            clearTimeout(timer);
            const status=timeOut?'timeout':code===0?'ok':code===3?'stop':code===4?'exception':'exit '+code;
            fs.writeFileSync(prefix+'.json',JSON.stringify({...c,conf,status,meta,tail,trials,iters,last,wall:(Date.now()-start)/1000}));
            if(++done%20===0||status!=='ok')console.log(done,queue.length,c.key,status);
        }
    }
    await Promise.all(Array.from({length:Number(process.argv[3]||5)},run));
}
