import fs from 'node:fs';
import assert from 'node:assert/strict';
const config=process.argv[2]??'Release',prefix=process.argv[3]??'docs/treepuller';
const L=0.06763843180682387,T=0.63661977236758138,M=0.23136052266430820;
const units=[M*L/T,M*L*L/T,L,1.0];
const group=k=>(k>=42?2:0)+(k%7>=3?1:0);
const rms=a=>Math.hypot(...a)/Math.sqrt(84);
function parse(mode,run){
    const records=[];
    let a={},h;
    for(const line of fs.readFileSync('build-vs/tree955'+config+mode+run+'.tsv','utf8').split(/\r?\n/)){
        const [key,...fields]=line.split('\t'),v=fields.map(Number);
        if(key==='case')h=v[0];
        if(key==='newton'){a.n=v[0]+1;a.norm=v[1];}
        if(key==='backward')a.backward=true;
        if(key==='state')(a.states??=[]).push(v);
        if(key==='trial'&&v[0]===1){
            const seconds=v[3]*(mode==='I'?1.0:T);
            if(h)assert(Math.abs(seconds-h)<1.0e-20);
            a.h=seconds;a.id=v[1];a.err=v[6];
            a.status=v[5]?(a.err>1?'error':'within'):(a.err===888888?'iteration':'singular');
            if(v[5]){
                assert.equal(a.states.length,84);
                a.si=a.states.map(([k,x0,d0,x,e,r,b],i)=>{
                    assert(k===i&&r===1.0e-8&&b===r);
                    const u=mode==='I'?1.0:units[group(i)];
                    // First startup polynomial has known value and derivative at zero.
                    assert(Math.abs(e-((x-x0)-v[3]*d0))<1.0e-13);
                    return [x*u,e*u];
                });
                assert(Math.abs(score(a,mode)-a.err)<1.0e-11*Math.max(1,a.err));
            }
            records.push(a);a={};
        }
        if(key==='end')assert.equal(v[0],mode==='I'?1:0);
    }
    return records;
}
function score(a,mode,only){
    return rms(a.si.map(([x,e],i)=>only!==undefined&&group(i)!==only?0:
        e/(1.0e-8*(Math.abs(x)+(mode==='I'?1.0:units[group(i)])))));
}
const fmt=x=>typeof x==='number'?x.toExponential(10):x;
function save(name,header,rows){
    fs.writeFileSync(prefix+name+'.csv',[header,...rows.map(r=>r.map(fmt).join(','))].join('\n')+'\n');
}
const I=parse('I','0'),A=parse('A','0');
assert(I.length===2&&I[1].status==='within'&&A.length===101);
for(let i=16;i<A.length;i++)assert(A[i].h===A[i-8].h&&A[i].err===A[i-8].err);
save('-startup','mode,try,h_s,status,iterations,last_dx_norm,backward_accept,error,pX,pE,qX,qE',
    [I,A].flatMap((arr,i)=>arr.map(a=>{
        const mode=i?'A':'I';
        return [mode,String(a.id),a.h,a.status,String(a.n??0),!!a.backward,a.si?a.err:null,
            ...units.map((_,j)=>a.si?score(a,mode,j):null)];
    })));
const left=parse('I','sweep'),right=parse('A','sweep');
assert(left.length===15&&right.length===15);
save('-matched','h_s,I_error,A_error,I_rescored_A,A_rescored_I,I_backward,A_backward,A_pX,A_pE,A_qX,A_qE',
    left.map((a,i)=>{
        const b=right[i];
        assert(Math.abs(a.h-b.h)<1.0e-20);
        return [a.h,a.err,b.err,score(a,'A'),score(b,'I'),!!a.backward,!!b.backward,...units.map((_,j)=>score(b,'A',j))];
    }));
