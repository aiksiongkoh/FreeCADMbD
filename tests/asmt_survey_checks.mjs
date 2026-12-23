import fs from 'node:fs';
import assert from 'node:assert/strict';
import {dir} from './asmt_survey.mjs';

function history(id,mode){
    const name=dir+'/'+id+'-'+mode+'-Release';
    const {meta,status}=JSON.parse(fs.readFileSync(name+'.json'));
    assert.equal(status,'ok');
    const names=type=>meta.split(/\r?\n/).filter(s=>s.startsWith(type+' ')).map(s=>s.slice(type.length+1));
    const bodies=names('body'),loads=names('load'),stride=1+24*bodies.length+6*loads.length;
    const buf=fs.readFileSync(name+'.bin');
    const values=new Float64Array(buf.buffer,buf.byteOffset,buf.length/8);
    assert.equal(values.length%stride,0);
    return {bodies,loads,rows:Array.from({length:values.length/stride},(_,k)=>values.subarray(k*stride,(k+1)*stride))};
}

const m=2.7553207130286,d=10/(2*m),w=Math.sqrt(100/m-d*d);
const eq=1-m*9.81/100,a=0.72970303805189-eq,b=(-3+d*a)/w;
const oscillator=t=>eq+Math.exp(-d*t)*(a*Math.cos(w*t)+b*Math.sin(w*t));
const crank=t=>0.8*Math.sin(2*Math.PI*t)+Math.sqrt(1.3**2-(0.8*Math.cos(2*Math.PI*t))**2);
for(const group of ['original','converted'])for(const mode of ['I','A']){
    for(const [file,fn,limit,count] of [['springdamper-D',oscillator,5e-4,101],['pistonKineXY-K',crank,1e-7,26]]){
        if(!fs.existsSync(dir+'/'+group+'-'+file+'-'+mode+'-Release.json'))continue;
        const {bodies,rows}=history(group+'-'+file,mode);
        const j=fn===crank?bodies.indexOf('Part3'):0;
        assert.ok(j>=0);
        assert.equal(rows.length,count);
        const max=Math.max(...rows.map(row=>Math.abs(row[2+24*j]-fn(row[0]))));
        console.log(group,file,mode,rows.length,'max |dy| m',max.toExponential(8));
        assert.ok(max<limit);
    }
    const {bodies,loads,rows}=history(group+'-00backhoe-K',mode);
    const trn=loads.indexOf('trn3');
    assert.ok(trn>=0);
    const index=1+24*bodies.length+6*trn;
    const row=rows.find(row=>Math.abs(row[0]-0.62)<1e-10);
    console.log(group,'00backhoe-K',mode,'trn3 N at 0.62 s',Array.from(row.slice(index,index+3),n=>n.toExponential(8)));
}
