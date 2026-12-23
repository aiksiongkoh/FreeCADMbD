// Read-only, specific to the TreePuller fixtures. Run from the repository root.
import fs from 'node:fs';
import assert from 'node:assert/strict';
const root='testapp/ASMT/';
const dot=(a,b)=>a.reduce((s,x,i)=>s+x*b[i],0);
const sub=(a,b)=>a.map((x,i)=>x-b[i]);
const add=(a,b)=>a.map((x,i)=>x+b[i]);
const cross=(a,b)=>[0,1,2].map(i=>a[(i+1)%3]*b[(i+2)%3]-a[(i+2)%3]*b[(i+1)%3]);
const col=(A,j)=>A.map(row=>row[j]);
const transform=(a,b)=>({
    p:add(a.p,a.A.map(row=>dot(row,b.p))),
    A:a.A.map(row=>[0,1,2].map(j=>dot(row,col(b.A,j))))
});
const gaussian='0.557d - 0.5d * (2.718281828459045d ^ (-((time - 1.0d)^2 / (2.0d * 0.3d^2))))';
const laws=new Map([
    [gaussian,[0.557-0.5*Math.exp(-1.0/0.18),-0.5*Math.exp(-1.0/0.18)/0.09]],
    ['0.557d + -0.1d * sin(0.5d * pi * time)',[0.557,-0.05*Math.PI]],
    ['0.557d - 0.5d * sin(0.5d * pi * time)',[0.557,-0.25*Math.PI]],
    ['0.557d + 0.5d * (sin(pi * time + pi/2) - 1.0d)',[0.557,0.0]],
    ['0.557d - 0.25d *( sin(pi * time - pi/2) + 1.0d)',[0.557,0.0]],
    ['0.557d - 0.5d * exp(-( (time - 1.0)^2 / (2 * 0.3 ^ 2)))',
        [0.557-0.5*Math.exp(-1.0/0.18),-0.5*Math.exp(-1.0/0.18)/0.09]]
]);
export function parse(file,source=fs.readFileSync(root+file,'utf8')){
    const l=source.split(/\r?\n/).map(x=>x.trim());
    if(l.includes('TimeSeries'))l.length=l.indexOf('TimeSeries');
    const vec=i=>{
        const a=l[i].split(/\s+/).map(Number);
        assert(a.length===3&&a.every(Number.isFinite),file+' line '+(i+1));
        return a;
    };
    const mat=i=>[vec(i+1),vec(i+2),vec(i+3)];
    const pose=i=>{
        assert.equal(l[i],'Position3D');assert.equal(l[i+2],'RotationMatrix');
        return {p:vec(i+1),A:mat(i+2)};
    };
    const body=i=>({...pose(i),v:vec(i+7),w:vec(i+9)});
    const base='/'+l[5]+'/';
    const bodies={'':body(6)},markers={},joints={},drives={},springs={},masses={},bad=[];
    let part='',ref,gravity,schedule,orth=0,frames=0;
    for(const [i,s] of l.entries()){
        const name=l[i+2];
        if(s==='RotationMatrix'){
            ++frames;
            const A=mat(i),det=dot(A[0],cross(A[1],A[2]));
            const err=Math.max(...A.flatMap((r,j)=>A.map((q,k)=>Math.abs(dot(r,q)-Number(j===k)))));
            orth=Math.max(orth,err);
            if(err>1.0e-8||Math.abs(det-1.0)>1.0e-8)
                bad.push([i+1,l[i-3],det,err]);
        }
        if(s==='Part'){
            assert(!bodies[name]);part=name;bodies[part]=body(i+3);
        }
        if(s==='PrincipalMassMarker'){
            const m=Number(l[i+10]),J=vec(i+12);
            assert(Number.isFinite(m)&&m>0&&Math.min(...J)>0&&2*Math.max(...J)<=J.reduce((a,b)=>a+b)*(1+1.0e-10),file+' '+name);
            assert(!masses[part]);masses[part]={name,...pose(i+3),m,J};
        }
        if(s==='RefPoint')ref=pose(i+1);
        if(s==='Marker'){
            const path=base+(part?part+'/':'')+name;
            assert(!markers[path],path);markers[path]={part,...transform(ref,pose(i+3))};
        }
        if(/^(Revolute|Spherical|Translational|Cylindrical)Joint$/.test(s)||s==='InLineForceTorque'){
            const I=l[i+4],J=l[i+6];
            assert(markers[I]&&markers[J]&&markers[I].part!==markers[J].part,file+' '+I+' '+J);
            if(s==='InLineForceTorque'){
                const [bias,k,negLength,c]=l[i+8].match(/-?[\d.]+d/g).map(x=>Number(x.slice(0,-1)));
                assert(Number.isFinite(bias)&&k>0&&negLength<0&&c>=0&&Number(l[i+10])===0);
                springs[name]={I,J,law:l[i+8]};
            }else joints[base+name]={s,I,J};
        }
        if(s==='TranslationalMotion'){
            const path=l[i+4],law=l[i+6];
            assert(joints[path]&&!drives[path]&&(laws.has(law)||Number.isFinite(Number(law))),file+' '+law);
            drives[path]=law;
        }
        if(s==='ConstantGravity')gravity=vec(i+1);
        if(s==='SimulationParameters'){
            schedule=[2,4,6,8,10,12].map(j=>Number(l[i+j]));
            const [t,end,min,max,out,tol]=schedule;
            assert(schedule.every(Number.isFinite)&&t===0&&end>0&&min>0&&max>=min&&out>0&&tol>0);
        }
    }
    assert(gravity&&schedule&&Object.keys(bodies).length===7&&Object.keys(masses).length===6&&
        Object.keys(joints).length===8&&Object.keys(springs).length===3&&Object.keys(drives).length>0,file);
    return {model:{bodies,markers,joints,drives,springs,masses,gravity,schedule},bad,orth,frames};
}
export function check({markers,joints,drives,springs},bodies,time=0.0){
    function world(path){
        const m=markers[path],a=bodies[m.part],b=transform(a,m);
        return {...b,v:add(a.v,cross(a.w,sub(b.p,a.p))),w:a.w};
    }
    const result={gap:0,axis:0,speed:0,rate:0,drive:0,driveSpeed:0};
    const gaps=[];
    for(const [key,{s,I,J}] of Object.entries(joints)){
        const a=world(I),b=world(J),d=sub(b.p,a.p),v=sub(b.v,a.v);
        const u=i=>col(a.A,i);
        const dist=i=>dot(u(i),d),speed=i=>dot(u(i),v)+dot(cross(a.w,u(i)),d);
        const slider=s==='TranslationalJoint',slide=slider||s==='CylindricalJoint';
        const gap=Math.hypot(...(slide?[0,1].map(dist):d));
        if(gap>1.0e-8)gaps.push(key.split('_').at(-1));
        result.gap=Math.max(result.gap,gap);
        result.speed=Math.max(result.speed,Math.hypot(...(slide?[0,1].map(speed):v)));
        if(s!=='SphericalJoint')for(const [i,j] of slider?[[2,0],[2,1],[1,0]]:[[2,0],[2,1]]){
            result.axis=Math.max(result.axis,Math.abs(dot(u(i),col(b.A,j))));
            result.rate=Math.max(result.rate,Math.abs(dot(cross(sub(a.w,b.w),u(i)),col(b.A,j))));
        }
        if(drives[key]){
            const law=drives[key];
            let [z,dz]=laws.get(law)??[Number(law),0.0];
            if(law===gaussian){
                const u=time-1.0,g=0.5*Math.exp(-u*u/0.18);
                z=0.557-g;
                dz=u*g/0.09;
            }else if(law==='0.557d + 0.5d * (sin(pi * time + pi/2) - 1.0d)'||
                     law==='0.557d - 0.25d *( sin(pi * time - pi/2) + 1.0d)'){
                const amplitude=law.includes('0.25d')?0.25:0.5;
                z+=amplitude*(Math.cos(Math.PI*time)-1.0);
                dz=-amplitude*Math.PI*Math.sin(Math.PI*time);
            }else if(time!==0.0&&!Number.isFinite(Number(law))){
                assert(law==='0.557d - 0.5d * sin(0.5d * pi * time)'||
                    law==='0.557d + -0.1d * sin(0.5d * pi * time)');
                const phase=0.5*Math.PI*time;
                z+=dz*Math.sin(phase)/(0.5*Math.PI);
                dz*=Math.cos(phase);
            }
            result.drive=Math.max(result.drive,Math.abs(dist(2)-z));
            result.driveSpeed=Math.max(result.driveSpeed,Math.abs(speed(2)-dz));
        }
    }
    for(const {I,J} of Object.values(springs))assert(Math.hypot(...sub(world(I).p,world(J).p))>0);
    assert(Object.values(result).every(Number.isFinite));
    return {...result,gaps:gaps.sort().join('|')};
}
function assembled(file,mode,model){
    // Avoid attributing pre-repair output histories to the corrected inputs.
    const repaired=/(^|\/)TreePuller(2|InitialVel|1152026)?\.asmt$/.test(file);
    const prefix='build-vs/stage951/'+('original-'+file).slice(0,-5)+'-D-'+mode+'-';
    for(const suffix of ['Release','Partial']){
        const path=repaired?'build-vs/tree958/Release-'+('original-'+file).slice(0,-5)+'-'+mode:prefix+suffix;
        if(!fs.existsSync(path+'.bin'))continue;
        const {meta}=JSON.parse(fs.readFileSync(path+'.json'));
        const buf=fs.readFileSync(path+'.bin');
        assert.equal(buf.readDoubleLE(0),0.0);
        const bodies={'':model.bodies['']};
        const names=[...meta.matchAll(/^body (\S+)/gm)].map(m=>m[1]);
        assert.equal(names.length,6);
        names.forEach((name,i)=>{
            assert(model.bodies[name]);
            const v=j=>[0,1,2].map(k=>buf.readDoubleLE(8*(1+24*i+j+k)));
            bodies[name]={p:v(0),A:[v(3),v(6),v(9)],v:v(12),w:v(15)};
        });
        return check(model,bodies);
    }
}
if(import.meta.main){
const fmt=x=>typeof x==='number'?x.toExponential(7):x;
console.log('file,frames,maxOrthError,invalidFrameLines,exp,rawGap_m,rawAxis,rawSpeed_m_s,rawAxisRate_per_s,driveGap_m,driveSpeed_m_s,rawGapJoints,I_gap_m,I_axis,I_drive_m,I_speed_m_s,I_axisRate_per_s,I_driveSpeed_m_s,I_gapJoints,A_gap_m,A_axis,A_drive_m,A_speed_m_s,A_axisRate_per_s,A_driveSpeed_m_s,A_gapJoints');
for(const file of fs.readdirSync(root).filter(x=>/^TreePuller.*\.asmt$/.test(x))){
    const {model,bad,orth,frames}=parse(file);
    if(bad.length)console.error(file,bad);
    const raw=check(model,model.bodies);
    const solved=['I','A'].flatMap(mode=>{
        const s=assembled(file,mode,model);
        return [s?.gap,s?.axis,s?.drive,s?.speed,s?.rate,s?.driveSpeed,s?.gaps];
    });
    console.log([file,String(frames),fmt(orth),bad.map(x=>x[0]).join('|'),Object.values(model.drives).some(x=>x.includes('exp(')),
        ...Object.values(raw).map(fmt),...solved.map(fmt)].join(','));
}
}
