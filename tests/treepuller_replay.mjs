// Stage 9.5.3. Replay decisions on recorded C++ histories, without advancing a solver.
import fs from 'node:fs';
import assert from 'node:assert/strict';

const [log, dest] = process.argv.slice(2);
const lines = fs.readFileSync('docs/treepuller-attempts.csv','utf8').trim().split(/\r?\n/);
const keys = lines.shift().split(',');
const attempts = lines.map(s => Object.fromEntries(s.split(',').map((x,i)=>[keys[i],x])));
const norms = [...fs.readFileSync(log,'utf8').matchAll(/MbD: Convergence = (\S+)/g)].map(m=>Number(m[1]));
assert.ok(norms.every(Number.isFinite));

// In TreePuller2 each original row represents one distinct constraint identity.
function decide(history, rows, cpp) {
    if (!rows.length) return 'empty';
    for (const old of history) {
        if (old.every(id=>rows.includes(id)) && (cpp || old.length===rows.length))
            return old.length===rows.length ? 'same' : 'subset';
    }
    if (history.length>=2 && history.some(old=>old.length===rows.length)) return 'count';
    return 'reactivate';
}
assert.equal(decide([[1]],[1,2],true),'subset');
assert.equal(decide([[1]],[1,2],false),'reactivate');
assert.equal(decide([[1],[2]],[3],false),'count');
assert.equal(decide([[1]],[2],false),'reactivate');
assert.equal(decide([[1],[2]],[1],false),'same');
assert.equal(decide([[1]],[],false),'empty');

// Smalltalk xMath.st:7077 and C++ NewtonRaphson.cpp:104. A negative initial
// count models SIZE_MAX wrapping to zero on the first increment.
function stopAt(dx, fractional, zeroStart, limit=false) {
    const eps=Number.EPSILON, decades=Math.log10(1e-2/eps);
    let count=zeroStart?0:-1;
    for(let i=0;i<dx.length;++i){
        if(limit && i===100)return 'limit';
        if(i===0){if(dx[i]<=eps)return 1;continue;}
        const threshold=eps*10**((fractional?i/100:Math.trunc((i-1)/100))*decades);
        const large=dx[i]>1e-2, rapid=dx[i]<0.5*dx[i-1];
        if(!rapid && !large)++count;
        if(!large && (dx[i]<=threshold || (!rapid && count>=3)))return i+1;
    }
    return '';
}
const output=['case,pass,attempt,active,corrections,cpp_stop,smalltalk_stop,fractional_only,zero_counter_only,cpp_outer,smalltalk_outer'];
let offset=0, history=[], changes=0, outer=0;
for (const [idx,a] of attempts.entries()){
    const next=attempts[idx+1];
    if(a.attempt==='1')history=[];
    const dx=norms.slice(offset,offset+Number(a.corrections));
    offset+=dx.length;
    const cpp=stopAt(dx,false,false), st=stopAt(dx,true,true,true);
    const rows=a.removed_original_rows.split(' ').filter(Boolean);
    assert.equal(43-rows.length,Number(a.active));
    if(cpp!=='')assert.equal(cpp,dx.length);
    if(cpp!==st)++changes;
    let c='',s='';
    if(cpp!==''){
        assert.ok(!next||next.case!==a.case||next.pass!==a.pass);
        c=decide(history,rows,true);
        s=decide(history,rows,false);
        if(c!==s)++outer;
        assert.equal(c==='reactivate',next?.case===a.case);
        history.push(rows);
    }else if(next?.case===a.case)assert.equal(a.pass,next.pass);
    output.push([a.case,a.pass,a.attempt,a.active,a.corrections,cpp,st,stopAt(dx,true,false),stopAt(dx,false,true),c,s].join(','));
}
assert.equal(offset,norms.length);
console.log({attempts:attempts.length,corrections:offset,changes,outer});
fs.writeFileSync(dest,output.join('\n')+'\n');

// Compare full live reruns separately from the fixed-history replay.
if (process.argv[4]) {
    const summary=['policy,case,removed_per_completed_pass,outcome,max_abs_length_m,max_abs_dimensionless'];
    for(const policy of ['library','smalltalk','exact']){
        let current, identifiers, dropped, length, dimensionless, outcome, pass, L;
        function finish(){
            if(!['identity','automatic','flip0_I','flip0_A'].includes(current))return;
            const complete=length.length+dimensionless.length===43;
            if(complete){
                if(policy==='library' && current==='automatic')assert.ok(Math.max(...length)>0.1);
                else assert.ok(Math.max(...length,...dimensionless)<1e-12);
            } else assert.ok(outcome && current==='automatic');
            const peak=xs=>complete?Math.max(...xs).toExponential(9):'';
            summary.push([policy,current,dropped.join(' '),outcome||'returned',peak(length),peak(dimensionless)].join(','));
        }
        for(const line of fs.readFileSync(process.argv[4]+'-'+policy+'.tsv','utf8').split(/\r?\n/)){
            const [key,a,b,c,d]=line.trim().split('\t');
            if(key==='case'){
                finish();
                current=a; L=Number(b); identifiers=new Map(); dropped=[];length=[];dimensionless=[];outcome='';pass=0;
            }
            if(key==='pass')++pass;
            if(key==='constraint')identifiers.set(d,c);
            if(key==='removed')dropped[pass-1]=(dropped[pass-1]||0)+1;
            if(key==='stop'||key==='decision')outcome=a;
            if(key==='final'){
                assert.ok(identifiers.has(a));
                if(/AtPoint|Translation/.test(identifiers.get(a)))length.push(Math.abs(Number(b))*L);
                else dimensionless.push(Math.abs(Number(b)));
            }
        }
        finish();
    }
    assert.equal(summary.length,13);
    fs.writeFileSync(process.argv[5],summary.join('\n')+'\n');
}
