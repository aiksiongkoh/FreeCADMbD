// Offline replay of the same captured binary64 equations. No changes to history.
import assert from 'node:assert/strict';
import fs from 'node:fs';
const cfg=process.argv[2]??'Release',out=process.argv[3]??'docs/treepuller-newton.csv';
const L=0.06763843180682387,T=0.63661977236758138,M=0.23136052266430820;
const force=M*L/T**2,torque=force*L;
const N=125,range=n=>Array.from({length:n},(_,i)=>i);
const ids=range(N),max=a=>Math.max(...a.map(Math.abs));
function read(n){
    const raw=fs.readFileSync('build-vs/tree956'+cfg+'_'+n+'.tsv','utf8').split(/\r?\n/);
    let r;const steps=[],types={},parts={};
    for(const line of raw){
        const [key,...fields]=line.split('\t'),[i,x,f,v,a,b]=fields.map(Number);
        if(key==='constraint')types[i]=fields[1].split('::')[1];
        if(key==='part')parts[i]=fields[1].split('_').at(-1);
        if(key==='before')steps.push(r={alpha:x,J:ids.map(()=>[]),rows:[]});
        if(key==='row')r.rows.push({x,f,v,a,b});
        if(key==='J')r.J[i].push([x,f]);
        if(key==='after')Object.assign(r.rows[i],{dx:x,next:f,res:v,rate:a});
        if(key==='decision')r.ok=x;
        if(key==='newton'&&r)r.norm=x;
    }
    return {steps,types,parts,raw};
}
const base=read(0),extra=read(16),{steps,types,parts}=read(-16);
assert.equal(steps.length,16);
assert.deepEqual(steps.slice(0,4),base.steps);
assert.deepEqual(steps.slice(0,5),extra.steps);
const last=read(4);
assert.equal(last.steps[3].ok,1);
assert.deepEqual(last.steps,base.steps.map((r,i)=>({...r,ok:Number(i===3)})));
assert(last.raw.some(s=>s.startsWith('trial\t20\t1\t5\t')&&Number(s.split('\t')[7])<1));
const previous=fs.readFileSync('build-vs/tree955ctrl'+cfg+'Amomentum.tsv','utf8').split(/\r?\n/);
const trials=lines=>lines.filter(x=>/^(newton|trial|accepted|end)\t/.test(x));
assert.deepEqual(trials(base.raw),trials(previous));
assert(extra.raw.some(s=>s.startsWith('trial\t20\t1\t5\t')&&Number(s.split('\t')[7])<1));
assert.equal(steps.findIndex(r=>r.ok),4);
for(const i of [86,88]){
    assert.equal(types[i],'EulerConstraint');
    const k=(i-84)*7;
    assert(steps[0].J[i].every(([j])=>j>=k+45&&j<k+49));
    console.log(i,parts[k]);
}
// Four right-hand sides separate the contributions to each Newton correction.
// Partial pivoting on fixed-point copies, checking two precisions independently.
function solve(r,bits){
    const S=1n<<BigInt(bits),q=x=>BigInt(Math.round(x*Number(S)));
    const A=r.J.map((row,i)=>{
        const a=Array(N+4).fill(0n);
        for(const [j,v] of row)a[j]=q(v);
        a[N+(i<42?0:i<84?1:i<90?2:3)]=-q(r.rows[i].f);
        return a;
    });
    const abs=x=>x<0n?-x:x;
    for(let j=0;j<N;++j){
        let k=j;
        for(let i=j+1;i<N;++i)if(abs(A[i][j])>abs(A[k][j]))k=i;
        [A[j],A[k]]=[A[k],A[j]];
        const p=A[j][j];assert(p!==0n);
        for(let i=j+1;i<N;++i){
            const m=A[i][j];if(!m)continue;
            for(let t=j+1;t<N+4;++t)if(A[j][t])A[i][t]-=m*A[j][t]/p;
        }
    }
    const sol=[];
    for(let i=N-1;i>=0;--i)sol[i]=range(4).map(k=>{
        let v=A[i][N+k]*S;
        for(let j=i+1;j<N;++j)v-=A[i][j]*sol[j][k];
        return v/A[i][i];
    });
    return sol.map(a=>a.map(x=>Number(x)/Number(S)));
}
const csv=['correction,dxRMS,acceptIfAllowed,largestWeightedIndex,dMu,muFromMomentum,muFromBalance,muFromEuler,muFromOtherConstraints,linearSolveRelDiff,postBackwardRatio,worstRow,missedUpdatesQ,maxGap_m,maxAxis,maxEuler,maxForce_N,maxTangentTorque_Nm,maxMomentumDefect_kg_m_s,maxRotMomentumDefect_kg_m2_s,roundingRow17,actualRow17,roundingRow46,actualRow46,roundingMomentumRelMiss,roundingBalanceRelMiss'];
for(const [n,r] of steps.entries()){
    const rows=r.rows,post=steps[n+1];
    const ratios=post?.J.map((row,i)=>{
        const sum=row.reduce((s,[j,v])=>s+Math.abs(v)*Math.max(Math.abs(rows[j].next),rows[j].a),0);
        assert.equal(rows[i].res,post.rows[i].f);
        return Math.abs(rows[i].res)/(8*Number.EPSILON*sum);
    });
    const peak=ratios&&max(ratios);
    const z=rows.map(t=>Math.abs(t.dx)/(t.a+t.b*Math.abs(t.x)));
    assert(Math.abs(Math.hypot(...z)/Math.sqrt(N)/r.norm-1)<1.0e-12);
    const k=z.indexOf(max(z));
    const sol=solve(r,256);
    assert.deepEqual(sol,solve(r,384));
    const diff=max(sol.map((a,i)=>a.reduce((s,x)=>s+x,0)-rows[i].dx))/max(rows.map(t=>t.dx));
    const rounded=i=>r.J[i].reduce((s,[j,v])=>s+v*((rows[j].next-rows[j].x)-rows[j].dx),0);
    // Compare the predicted effect of rounding x+dx with actual residuals.
    const miss=(lo,hi)=>{
        const indices=ids.slice(lo,hi);
        return max(indices.map(i=>rows[i].res-rounded(i)))/max(indices.map(i=>rows[i].res));
    };
    const residual=(lo,hi,filter)=>max(ids.slice(lo,hi).filter(filter).map(i=>rows[i].res));
    const xyz=i=>i%7<3,rot=i=>!xyz(i),length=i=>/AtPoint|Translation/.test(types[i]);
    // Project out the quaternion-normal component before converting to torque.
    const tangent=max(range(6).map(b=>{
        const t=rows.slice(45+7*b,49+7*b);
        const scale=t.reduce((s,x)=>s+x.next*x.res,0)/t.reduce((s,x)=>s+x.next*x.next,0);
        return 0.5*torque*Math.hypot(...t.map(x=>x.res-scale*x.next));
    }));
    const missed=rows.slice(42,84).filter(x=>x.dx!==0&&x.x===x.next).length;
    const line=[String(n+1),r.norm,!!r.ok,String(k),rows[k].dx,...sol[k],diff,peak,ratios&&String(ratios.indexOf(peak)),String(missed),
        L*residual(90,N,length),residual(90,N,i=>!length(i)),residual(84,90,()=>true),
        force*residual(42,84,xyz),tangent,force*T*residual(0,42,xyz),torque*T*residual(0,42,rot),
        rounded(17),rows[17].res,rounded(46),rows[46].res,miss(0,42),miss(42,84)];
    csv.push(line.map(x=>typeof x==='number'?x.toExponential(9):x).join(','));
}
fs.writeFileSync(out,csv.join('\n')+'\n');
