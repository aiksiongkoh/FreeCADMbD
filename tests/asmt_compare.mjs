import {cases,dir} from './asmt_survey.mjs';
import fs from 'node:fs';
const fields=['position_m','rotation_rad','velocity_m_s','omega_rad_s','acceleration_m_s2','alpha_rad_s2','force_N','torque_Nm'];
const csv=x=>'"'+String(x??'').replaceAll('"','""').replace(/[\r\n]+/g,' ').trim()+'"';
const fmt=x=>Number.isFinite(x)?x.toExponential(10):'';
function read(c,m,conf='Release'){
    if(conf==='Release' && fs.existsSync(dir+'/'+c.id+'-'+m+'-Extended.json'))conf='Extended';
    if(conf==='Debug' && fs.existsSync(dir+'/'+c.id+'-'+m+'-DebugRetry.json'))conf='DebugRetry';
    const file=dir+'/'+c.id+'-'+m+'-'+conf;
    if(!fs.existsSync(file+'.json'))return;
    const r=JSON.parse(fs.readFileSync(file+'.json'));
    const lines=r.meta.split(/\r?\n/);
    const all=k=>lines.filter(l=>l.startsWith(k+' ')).map(l=>l.slice(k.length+1));
    const nums=k=>all(k)[0]?.split(' ').map(Number)||[];
    const message=r.meta.match(/^(?:stop|exception) ([\s\S]*)/m)?.[1]?.trim();
    return {...r,path:file,units:nums('units'),schedule:nums('schedule'),rows:nums('rows'),
        elapsed:nums('elapsed')[0],bodies:all('body'),loads:all('load'),skip:all('skip'),
        message:message|| (r.status==='ok'?'':r.tail.trim().split(/\r?\n/).at(-1)?.replace(/^FileName = .*[/\\]/,'FileName = '))};
}
function compare(row,i,a){
    if(JSON.stringify([i.bodies,i.loads,i.skip,i.schedule])!==JSON.stringify([a.bodies,a.loads,a.skip,a.schedule]))return 'metadata mismatch';
    const [L,T,M]=a.units, F=M*L/T/T, base=[L,1,L/T,1/T,L/T/T,1/T/T,F,F*L];
    const stride=1+24*i.bodies.length+6*i.loads.length;
    const data=r=>{
        const b=fs.readFileSync(r.path+'.bin');
        if(b.length!==8*stride*(r.rows[0]-1))throw Error('row size '+r.path);
        return new Float64Array(b.buffer,b.byteOffset,b.length/8);
    };
    const x=data(i),y=data(a);
    if(!x.length||!y.length|| !i.bodies.length)return 'no part histories';
    const maxima=Array(8).fill(0),rel=Array(8).fill(0);
    let worst=-1,matched=0,dt=0;
    const [start,end,h]=i.schedule, sign=end<start?-1:1;
    for(let p=0,q=0;p<x.length&&q<y.length;){
        const time=x[p],delta=time-y[q];
        if(!Number.isFinite(delta))return 'nonfinite time';
        const eps=Math.min(Math.abs(h||1)*0.01,1e-10*Math.max(1,Math.abs(time),Math.abs(y[q])));
        if(Math.abs(delta)>eps){if(sign*delta<0)p+=stride;else q+=stride;continue;}
        dt=Math.max(dt,Math.abs(delta)); ++matched;
        let k=1;
        function measure(index,name){
            let d=0,u=0,v=0;
            const n=index===1?9:3;
            for(let j=0;j<n;++j,++k){
                const l=x[p+k],r=y[q+k];
                d+=(l-r)**2;u+=l*l;v+=r*r;
            }
            // Frobenius distance between rotations is 2 sqrt(2) sin(angle/2).
            const abs=index===1?2*Math.asin(Math.min(1,Math.sqrt(d/8))):Math.sqrt(d);
            const ratio=index===1?abs:abs/Math.max(base[index],Math.sqrt(u),Math.sqrt(v));
            if(!Number.isFinite(d+ratio+u+v))throw Error('nonfinite output');
            maxima[index]=Math.max(maxima[index],abs);
            rel[index]=Math.max(rel[index],ratio);
            if(ratio>worst){worst=ratio;row.worst=fields[index];row.object=name;row.at_s=fmt(time);}
        }
        for(const body of i.bodies)for(let j=0;j<6;++j)measure(j,body);
        for(const load of i.loads){measure(6,load);measure(7,load);}
        p+=stride;q+=stride;
    }
    row.common=matched;row.max_dt_s=fmt(dt);
    if(matched){
        row.max_ratio=fmt(worst);
        fields.forEach((f,j)=>{if(j<6||i.loads.length){row[f]=fmt(maxima[j]);row['ratio_'+f]=fmt(rel[j]);}});
    }
    if(matched*stride!==x.length||x.length!==y.length)return 'unmatched times';
    if(start!==end && (matched<2 && Math.abs(end-start)>=Math.abs(h)))return 'short history';
    if(h && sign*(end-x[x.length-stride])>=Math.abs(h)*(1-1e-8))return 'short history';
    return worst>1e-3?'discrepancy':'equivalent';
}
const rows=[];
for(const c of cases){
    const i=read(c,'I'),a=read(c,'A');
    if(!i||!a)throw Error('incomplete survey '+c.id);
    for(const r of [i,a]){
        const part=read(c,r.mode,'Partial');
        if(!part)continue;
        if(part.status!==r.status || part.last!==r.last || part.message!==r.message ||
           JSON.stringify([part.rows,part.schedule,part.units])!==JSON.stringify([r.rows,r.schedule,r.units]))
            throw Error('inconsistent partial replay '+part.path);
        Object.assign(r,{path:part.path,bodies:part.bodies,loads:part.loads,skip:part.skip});
    }
    const row={file:c.file,analysis:c.kind,result:'',identity:i.status,automatic:a.status};
    const [start,end,h,tol]=i.schedule;
    Object.assign(row,{start_s:fmt(start),end_s:fmt(end),hout_s:fmt(h),errorTol:fmt(tol),L_m:fmt(a.units[0]),T_s:fmt(a.units[1]),M_kg:fmt(a.units[2])});
    for(const r of [i,a]){
        const m=r.mode+'_';
        row[m+'extended']=fs.existsSync(dir+'/'+c.id+'-'+r.mode+'-Extended.json')?'yes':'no';
        row[m+'elapsed_s']=fmt(r.elapsed);row[m+'wall_s']=fmt(r.wall);row[m+'trial_lines']=r.trials;row[m+'reported_iterations']=r.iters;
        row[m+'last_trial']=r.last;row[m+'solved_rows']=r.rows.length?Math.max(0,r.rows[0]-1):'';row[m+'last_s']=fmt(r.rows[1]);
        row[m+'diagnostic']=r.message;
        const debug=read(c,r.mode,'Debug');
        row[m+'debug']=debug?.status;row[m+'debug_diagnostic']=debug?.message;
    }
    const sample=[i,a].find(r=>r.bodies.length);
    row.parts=sample?.bodies.length;row.loads=sample?.loads.length;row.unreported=sample?.skip.join('|');
    if(i.status==='ok'&&a.status==='ok'){
        try{row.result=compare(row,i,a);}catch(e){row.result='inspect';row.note=e.message;}
    }else if([i,a].some(r=>r.status==='timeout'))row.result='timeout';
    else if(i.status==='ok')row.result='regression';
    else if(a.status==='ok')row.result='improved';
    else if([i,a].some(r=>r.status.startsWith('exit')))row.result='process exit';
    else if([i,a].every(r=>/To be implemented|Unsupported frame combination/.test(r.message)))row.result='unsupported';
    else if(!i.schedule.length&&!a.schedule.length)row.result='input rejected';
    else if([i,a].every(r=>/Unrecognized symbol/.test(r.message)))row.result='input rejected';
    else row.result='both failed';
    if([i,a].some(r=>r.status!=='ok') && [i,a].every(r=>r.bodies.length)){
        compare(row,i,a);
        row.partial='yes';
        if(row.common!==Math.min(i.rows[0],a.rows[0])-1)throw Error('partial grid '+c.file);
    }
    if(['equivalent','discrepancy'].includes(row.result)){
        const exceed=fields.map(f=>Number(row['ratio_'+f])>1e-3);
        row.exceeds=fields.filter((f,j)=>exceed[j]).join('|');
        row.first_difference=['pose','velocity','acceleration','load'].find((_,j)=>exceed[2*j]||exceed[2*j+1])||'none';
    }
    rows.push(row);
}
const keys=[...new Set(rows.flatMap(r=>Object.keys(r)))];
const dest=process.argv[2]||dir+'/summary.csv';
fs.writeFileSync(dest,[keys.join(','),...rows.map(r=>keys.map(k=>csv(r[k])).join(','))].join('\n')+'\n');
console.log(rows.length, Object.fromEntries(Object.entries(Object.groupBy(rows,r=>r.result)).map(([k,v])=>[k,v.length])));
