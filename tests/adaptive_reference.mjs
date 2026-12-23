// Independent SI reference check at the double pendulum's 61 output times.
// Integrate canonical momenta and reconstruct centre velocities and accelerations.
import {ok} from 'node:assert/strict';
const m=0.2,n=0.15,r=0.2,s=0.15,l=0.4,g=9.81;
const A=m*r*r+n*l*l+0.004, B=n*s*s+0.002, C=n*l*s;
const {sin,cos}=Math;
function solve(a,b,x,y) {
    const D=C*cos(a-b), det=A*B-D*D;
    return [(x*B-y*D)/det,(y*A-x*D)/det];
}
function canonical([a,b,p,q]) {
    const [u,v]=solve(a,b,p,q), coupling=C*sin(a-b)*u*v;
    return [u,v,-(m*r+n*l)*g*cos(a)-coupling,-n*s*g*cos(b)+coupling];
}
function angular([a,b,u,v]) {
    const S=C*sin(a-b);
    return [u,v,...solve(a,b,-(m*r+n*l)*g*cos(a)-S*v*v,-n*s*g*cos(b)+S*u*u)];
}
function integrate(rate,steps) {
    let z=[0,0,0,0];
    const result=[], h=0.02/steps;
    for(let sample=0;sample<=60;sample++){
        const [a,b]=z;
        const [u,v]=rate(z);
        let du,dv;
        if(rate===canonical) {
            const [,,dp,dq]=canonical(z), dD=-C*sin(a-b)*(u-v);
            [du,dv]=solve(a,b,dp-dD*v,dq-dD*u);
        } else [,,du,dv]=angular(z);
        const arm=(L,q,w,dw)=>{
            const x=L*cos(q), y=L*sin(q);
            return [x,y,-w*y,w*x,-dw*y-w*w*x,dw*x-w*w*y];
        };
        const elbow=arm(l,a,u,du);
        result.push(arm(r,a,u,du),arm(s,b,v,dv).map((x,i)=>x+elbow[i]));
        for(let j=0;j<steps;++j) {
            const offset=(k,f)=>z.map((x,i)=>x+h*f*k[i]);
            const k1=rate(z),k2=rate(offset(k1,0.5)),k3=rate(offset(k2,0.5)),k4=rate(offset(k3,1));
            z=z.map((x,i)=>x+h*(k1[i]+2*k2[i]+2*k3[i]+k4[i])/6);
        }
    }
    return result;
}
const base=integrate(angular,128), fine=integrate(canonical,256);
const peak=[r,Math.sqrt(g*r),g].map((scale,k)=>Math.max(...base.map((x,i)=>
    Math.hypot(x[2*k]-fine[i][2*k],x[2*k+1]-fine[i][2*k+1])/scale)));
console.log(peak);
ok(peak.every(x=>x<1.0e-8));
