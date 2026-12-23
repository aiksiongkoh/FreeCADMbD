import assert from 'node:assert/strict';
import fs from 'node:fs';
const data={};
let r,b,k,pass;
for(const line of fs.readFileSync(process.argv[2],'utf8').trim().split(/\r?\n/)){
    const [key,...args]=line.trim().split('\t'), [i,j,v]=args.map(Number);
    if(key==='case'){r=data[args[0]]={L:j,passes:[],input:{},assembled:{},id:{},type:{},final:{}};pass=0;}
    if(key==='pass')++pass;
    if(key==='begin')r.passes.push(b={pass,n:j,q:[],w:[],cs:[],J:{},steps:[],names:[]});
    if(key==='part')b.names.push(args[0]);
    if(key==='q'){b.q.push(j*(i%7<3?r.L:1));b.w.push(v);}
    if(key==='constraint'){
        const id=args[3];
        r.id[id]??=i;
        b.cs[i]=r.id[id];r.type[r.id[id]]=args[2].split('::').at(-1);
    }
    if(key==='residual')b.steps.push(k={g:{},dx:[]});
    if(key==='r'&&i>=42)k.g[b.cs[i]]=j*scale(r,b.cs[i]);
    if(key==='J')b.J[b.cs[i]+','+j]=v*scale(r,b.cs[i])/(j%7<3?r.L:1);
    if(key==='dx')k.dx.push(j*(i%7<3?r.L:1));
    if(key==='input'||key==='assembled')r[key][args[0]]=args.slice(1).map(Number);
    if(key==='final')r.final[r.id[args[0]]]=j*scale(r,r.id[args[0]]);
    if(key==='stop')r.stop=args[0];
}
function scale(r,i){return /AtPoint|Translation/.test(r.type[i])?r.L:1;}
const mag=(a,b={})=>Math.max(0,...Object.keys(a).map(i=>Math.abs(a[i]-(b[i]??0))));
const delta=(a,b)=>a.map((x,i)=>x-b[i]);
const dot=(a,b)=>a.reduce((s,x,i)=>s+x*b[i],0);
const norm=a=>Math.hypot(...a);
const matrix=p=>[p.slice(3,6),p.slice(6,9),p.slice(9)];
const col=(m,i)=>m.map(row=>row[i]);
const transform=(a,b)=>{
    const A=matrix(a),B=matrix(b);
    return [...A.map((row,i)=>dot(row,b.slice(0,3))+a[i]),...A.flatMap(row=>[0,1,2].map(j=>dot(row,col(B,j))))];
};
const identity=[0,0,0,1,0,0,0,1,0,0,0,1];
const file=fs.readFileSync('testapp/ASMT/TreePuller2.asmt','utf8').split(/\r?\n/).map(s=>s.trim());
const poseAt=i=>{
    assert.equal(file[i],'Position3D');assert.equal(file[i+2],'RotationMatrix');
    return [1,3,4,5].flatMap(j=>file[i+j].split(/\s+/).map(Number));
};
const markers={},raw={},joints=[],mass={};
let ref;
for(let i=0;i<file.length;++i){
    const s=file[i];
    if(s==='Part')raw[file[i+2]]=poseAt(i+3);
    if(s==='PrincipalMassMarker')mass[file[i+2]]=poseAt(i+3);
    if(s==='RefPoint')ref=poseAt(i+1);
    if(s==='Marker')markers[file[i+2]]=transform(ref,poseAt(i+3));
    if(['RevoluteJoint','SphericalJoint','TranslationalJoint'].includes(s))joints.push([s,file[i+2],file[i+4],file[i+6]]);
}
assert.equal(joints.length,8);
function geometry(poses){
    function global(path){
        const parts=path.split('/');
        return transform(parts.length===3?identity:poses[parts[2]],markers[parts.at(-1)]);
    }
    return joints.map(([type,name,I,J])=>{
        const i=global(I),j=global(J),d=delta(j.slice(0,3),i),A=matrix(i),B=matrix(j);
        const slider=type==='TranslationalJoint',sphere=type==='SphericalJoint';
        const g=slider?[dot(col(A,0),d),dot(col(A,1),d)]:d;
        if(name.endsWith('1110'))g.push(dot(col(A,2),d)-0.557);
        const h=sphere?[]:[dot(col(A,2),col(B,0)),dot(col(A,2),col(B,1))];
        if(slider)h.push(dot(col(A,1),col(B,0)));
        return {name:name.split('_').at(-1),gap:norm(g),axis:mag(h)};
    });
}
const group=(x,t)=>x.filter((_,i)=>(i%7<3)===t);
const fmt=x=>x.toExponential(9);
const refCase=data.identity;
assert.equal(Object.keys(data).length,15);
assert.equal(Object.keys(refCase.type).length,43);
assert.deepEqual(data.automatic.input,refCase.input);
function det(p){
    const [a,b,c,d,e,f,g,h,i]=p.slice(3);
    return a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g);
}
function distance(left,right){
    const vals=Object.keys(left).map(name=>{
        const d=delta(left[name],right[name]);
        return [norm(d.slice(0,3)),2*Math.asin(Math.min(1,norm(d.slice(3))/Math.sqrt(8)))];
    });
    return [0,1].map(k=>Math.max(...vals.map(v=>v[k])));
}
const marker=mass.MassMarker_4;
const P=matrix(marker);
console.log('MassMarker_4 determinant and orthogonality error',det(marker),
    mag(P.flatMap((row,i)=>P.map((other,j)=>dot(row,other)-Number(i===j)))));
assert.ok(Math.abs(det(marker)+1)<1e-12);
for(const f of fs.readdirSync('testapp/ASMT').filter(s=>/^TreePuller.*\.asmt$/.test(s))){
    const lines=fs.readFileSync('testapp/ASMT/'+f,'utf8').split(/\r?\n/).map(x=>x.trim());
    for(const [index,label] of lines.entries())if(label==='PrincipalMassMarker'){
        assert.equal(lines[index+5],'RotationMatrix');
        const value=det([0,0,0,...lines.slice(index+6,index+9).flatMap(x=>x.split(/\s+/).map(Number))]);
        assert.ok(Number.isFinite(value));
        if(value<0)console.log('left-handed',f,lines[index+2],value);
    }
}
const p4='MbD_ELEMENT_part_4';
console.log('part 4 input position shift and determinant',norm(delta(raw[p4],refCase.input[p4]).slice(0,3)),det(refCase.input[p4]));
const comparisons=['case,reference,max_position_m,max_angle_rad'];
function pair(name,ref){
    const values=distance(data[name].assembled,data[ref].assembled);
    comparisons.push([name,ref,...values.map(fmt)].join(','));
}
pair('automatic','identity');
pair('mass_time','identity');
for(let j=0;j<3;++j){
    pair('flip'+j+'_A','flip'+j+'_I');
    pair('flip'+j+'_C','flip'+j+'_I');
    const [d,angle]=distance(data['flip'+j+'_C'].assembled,data['flip'+j+'_I'].assembled);
    assert.ok(d<1e-12 && angle<1e-12);
}
if(process.argv[4]){
    let test,matched=0;
    for(const line of fs.readFileSync(process.argv[4],'utf8').trim().split(/\r?\n/)){
        const [key,name,...args]=line.trim().split('\t');
        if(key==='dynamic')test=data['flip'+name+(Number(args[0])?'_A':'_I')];
        if(key==='scheduled'){assert.deepEqual(args.map(Number),test.assembled[name]);++matched;}
    }
    assert.ok(matched===18||matched===36);
}
const report=['case,pass,attempt,active,corrections,removed_original_rows,initial_max_length_m,initial_max_unitless,last_max_length_m,last_max_unitless,first_max_translation_component_m,first_max_quaternion_component'];
const jointsCsv=['case,joint,position_gap_m,max_abs_axis_dot'];
function check(name,poses){
    const g=geometry(poses);
    console.log(name,'geometry',g.map(x=>x.name+'='+fmt(x.gap)+'/'+fmt(x.axis)).join(' '));
    for(const x of g)jointsCsv.push([name,x.name,fmt(x.gap),fmt(x.axis)].join(','));
}
check('raw',raw);
check('solver_input',refCase.input);
for(const [mode,a] of Object.entries(data)){
    const p=a.passes[0],q=refCase.passes[0];
    const split=g=>[true,false].map(length=>mag(Object.entries(g).filter(([i])=>/AtPoint|Translation/.test(a.type[i])===length).map(([,x])=>x)));
    console.log(mode,'input delta',mag(Object.values(a.input).flat(),Object.keys(a.input).flatMap(key=>raw[key])),
        'q,w,G,J',...[mag(p.q,q.q),mag(p.w,q.w),mag(p.steps[0].g,q.steps[0].g),mag(p.J,q.J)].map(fmt));
    for(const [l,c] of a.passes.entries()){
        const x=c.steps[0].dx;
        report.push([mode,c.pass,l+1,c.n-42,c.steps.length-1,p.cs.filter(i=>!c.cs.includes(i)).join(' '),
            ...[...split(c.steps[0].g),...split(c.steps.at(-1).g),mag(group(x,true)),mag(group(x,false))].map(fmt)].join(','));
    }
    for(const t of [0,1]){
        const dx=a.passes[1].steps[t].dx,di=refCase.passes[1].steps[t].dx;
        console.log('dx',t+1,...[true,false].flatMap(g=>[mag(group(dx,g)),mag(group(delta(dx,di),g))]).map(fmt));
    }
    if(a.stop){assert.ok(['length','compensated','reverse'].includes(mode));console.log(a.stop);continue;}
    const end=a.passes.at(-1);
    assert.equal(Object.keys(a.final).length,43);
    if(mode!=='automatic')assert.ok(mag(a.final)<1e-12);
    if(mode.startsWith('flip'))assert.ok(geometry(a.assembled).every(g=>g.gap<1e-12&&g.axis<1e-12));
    console.log('final all',split(a.final),'active',split(end.steps.at(-1).g),'removed',p.cs.filter(i=>!end.cs.includes(i)));
    check(mode,a.assembled);
    if(['identity','automatic'].includes(mode)){
        const f='build-vs/stage951/original-TreePuller2-D-'+(mode==='identity'?'I-Release':'A-Partial')+'.bin';
        if(fs.existsSync(f)){
            const buf=fs.readFileSync(f);
            const err=Math.max(...Object.values(a.assembled).map((x,i)=>mag(x,x.map((_,j)=>buf.readDoubleLE((1+24*i+j)*8)))));
            assert.equal(err,0);console.log('survey pose matched');
        }
    }
}
if(process.argv[3]){
    fs.writeFileSync(process.argv[3]+'-attempts.csv',report.join('\n')+'\n');
    fs.writeFileSync(process.argv[3]+'-joints.csv',jointsCsv.join('\n')+'\n');
    fs.writeFileSync(process.argv[3]+'-poses.csv',comparisons.join('\n')+'\n');
}
