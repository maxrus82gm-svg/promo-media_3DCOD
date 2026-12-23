// Exercise the offline controls and the embedded PCM, independently of a browser.
const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict');
const dir=(process.argv[2]||'../../Editing/V19')+'/';
const html=fs.readFileSync(dir+'Show_V19.html','utf8')
for(const [,key] of html.matchAll(/src="([^"]+)"/g))assert(fs.statSync(dir+key).size>10000)
const element=()=>({cb:{},hidden:true,currentTime:0,readyState:1,played:0,
 addEventListener(name,h){this.cb[name]=h},play(){this.played++;return Promise.resolve()},pause(){}})
const videos=[element(),element(),element()],main=element(),alert=element()
const doc={...element(),querySelectorAll(){return videos},querySelector(s){return s==='main'?main:alert},body:{classList:{toggle(){}}},documentElement:{}}
let cycles=0, stops=0, sound;
class AudioContext{
 currentTime=1
 resume(){return Promise.resolve()}
 createBuffer(n,len,sr){assert.deepEqual([n,len,sr],[1,192000,48000]);sound=new Float32Array(len);return {getChannelData(){return sound}}}
 createGain(){return {connect(){},disconnect(){},gain:{value:1,setValueAtTime(){},linearRampToValueAtTime(){},cancelScheduledValues(){}}}}
 createBufferSource(){return {connect(){},disconnect(){},start(){assert(this.loop);assert.equal(this.loopEnd,4);cycles++},stop(t){assert(Math.abs(t-1.047)<.001);stops++}}}
}
let ctx=vm.createContext({document:doc,AudioContext,atob})
vm.runInContext(html.split('<script>')[1].split('</script>')[0],ctx)
const state=()=>vm.runInContext('stage',ctx)
const press=code=>doc.cb.keydown({code,preventDefault(){}})
const wait=()=>new Promise(r=>setImmediate(r))
async function call(){
 assert.equal(state(),'ready');await doc.cb.click()
 assert(!videos[0].hidden);press('Space');assert.equal(state(),'break')
 videos[0].cb.ended();assert.equal(state(),'black');assert([...videos,main].every(x=>x.hidden))
 press('Space');await wait();assert.equal(state(),'ringing')
 assert(videos[1].muted&&!videos[1].hidden)
}
(async()=>{
 await call()
 const pcm=fs.readFileSync(__dirname+'/../../Editing/V18/A3_Call_V18_4s.wav').subarray(44)
 for(let i=0;i<sound.length;i++)assert.equal(pcm.readInt16LE(4*i),sound[i]*32768)
 videos[1].cb.ended?.();assert.equal(state(),'ringing');assert.equal(stops,0)
 await doc.cb.click();assert.equal(stops,1);assert.equal(state(),'answer')
 videos[2].cb.ended();await doc.cb.click();assert.equal(state(),'done')
 press('KeyR');await call();press('Space');await wait();assert.equal(state(),'answer')
 press('KeyR');await call();press('KeyR');assert.equal(state(),'ready')
 assert.equal(stops,3);assert.equal(cycles,3)
 press('Enter');await wait();videos[0].cb.error();assert.equal(state(),'ready');assert(!alert.hidden)
 console.log("Full PCM matches the WAV. Hold, early answer, late answer, restart and error handling OK.")
})().catch(e=>{console.error(e);process.exitCode=1})
