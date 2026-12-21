const fs=require("fs");
let rate=48000, n=rate*7, snd=[new Float32Array(n),new Float32Array(n)],twopi=2*Math.PI;
function note(at,midi,lvl,pan,d,mode=0){
 const f=440*2**((midi-69)/12);
 for(let i=Math.floor(at*rate);i<n;i++){
   let t=i/rate-at,u=t*twopi*f;
   let tone=mode===1?((.54*Math.sin(u)+.34*Math.sin(u*1.0022)+.12*Math.sin(2*u+.5*Math.sin(1.7*t)))*(1-Math.exp(-t*6))*Math.exp(-t/d)):
   ((Math.sin(u+.2*Math.exp(-6*t)*Math.sin(2.01*u))+.33*Math.sin(2.005*u)*Math.exp(-t*4)+.14*Math.sin(3.994*u)*Math.exp(-t*5))*(1-Math.exp(-310*t))*Math.exp(-t/d));
   snd[0][i]+=tone*lvl*Math.sqrt(1-pan);snd[1][i]+=tone*lvl*Math.sqrt(1+pan);
 }
}
for(const [start,notes] of [[0,[50,57,61,64,69]],[1.57,[47,54,62,66,71]],[3.61,[43,50,57,62,66]],[5.09,[50,57,61,64,69]]])
 notes.forEach((x,j)=>note(start+j*.038,x,.075-.008*j,Math.sin(j*5.5)*.6,1.27,1));
for(const [start,key,vol,pan,len] of [[.07,78,.116,-.35,.38],[.225,81,.086,.25,.45],[.46,88,.064,.4,.52],[1.23,85,.073,0,.36],[1.62,83,.088,-.35,.6],[2.26,78,.066,.24,.36],[2.78,74,.073,.16,.4],[3.63,71,.088,-.2,.56],[3.75,78,.062,.32,.6],[4.32,81,.08,-.32,.46],[4.79,76,.063,.39,.42],[5.21,78,.095,.1,.77],[5.38,81,.085,-.3,.73],[5.64,86,.097,.25,.85],[6.05,90,.038,.1,.46]])note(start,key,vol,pan,len);
let buf=Buffer.alloc(4*n);
for(let ch=0;ch<2;ch++){
 let sc=snd[ch],osc=0,slow=0,br=0; let rand=133+ch;
 for(let i=0;i<n;i++){
   let t=i/rate;rand=(rand*16807)%2147483647;
   osc=.877*osc+.123*(rand/1073741824-1);slow=.983*slow+.017*osc;
   let wind=.06*Math.exp(-(((t-1.12)/.17)**2))+.055*Math.exp(-(((t-3.52)/.18)**2))+.021*Math.exp(-(((t-5.22)/.23)**2));
   sc[i]+=(osc-slow)*wind;
   for(let a of [11983,9677,7649,4517]){let j=i-a-ch*397;if(j>=0)sc[i]+=.11*sc[j];}
   let gain=(1-Math.exp(-t*40))*Math.min(1,Math.max(0,(7-t)*1.66));
   buf.writeInt16LE(Math.round(28000*Math.tanh(sc[i]*1.47)*gain),4*i+2*ch);
 }
}fs.writeFileSync('chime.pcm',buf);
