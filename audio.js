/* Browser audio bridge. Both takes share a 120 BPM timeline. One file,
   one decode, identical start times and loop lengths. Playback time is
   independent of frame rate. The mix and settings are driven by C. */
function orbitMusic(ac,app){
 const gain=(v=0)=>{const g=ac.createGain();g.gain.value=v;return g}
 const filter=(type,hz)=>{
  const f=ac.createBiquadFilter();f.type=type;f.frequency.value=hz;f.Q.value=.61
  return f
 }
 const piano=gain(),strings=gain(),stars=gain(),mix=gain(.715),out=gain(),wet=gain()
 const bass=filter('highpass',240),air=filter('lowpass',4400)
 piano.connect(bass).connect(mix);strings.connect(mix)
 stars.connect(filter('highpass',1500)).connect(mix)
 mix.connect(air).connect(out);out.connect(ac.destination)
 // Two different early reflections and soft, damped tails. No IR assets.
 for(const side of [-1,1]){
  const d=ac.createDelay(1),pan=ac.createStereoPanner(),feedback=gain(.50)
  d.delayTime.value=side===1?.375:.25
  pan.pan.value=.87*side
  air.connect(d).connect(filter('lowpass',5300)).connect(pan).connect(wet)
  pan.connect(feedback).connect(d)
 }
 wet.connect(out)
 const period=32,guard=.25
 // Keep the high notes on the same chords, including the second eight
 // bars. Each half-second beat answers itself an octave up, once.
 function shimmer(b){
  const hz=b.sampleRate,n=period*hz,keys=b.getChannelData(0),head=Math.round(guard*hz)
  const a=ac.createBuffer(1,n,hz),dst=a.getChannelData(0)
  const beat=Math.round(hz*.5),pulse=Math.floor(beat*.5)
  for(let i=0;i<n;i+=beat){
   for(let j=0;j<pulse;j++){
    const amp=Math.min(1,j/(hz*.005),(pulse-j)/(hz*.038))
    dst[i+j]=keys[head+i+2*j]*amp
   }
  }
  return a
 }
 let bed=.715,tail=1,buffer,glints,sources=[],start=0,offset=0,last=-2,flags=-1,session=-1
 const ramp=(param,x,t,tau)=>param.setTargetAtTime(x,t,tau)
 function update(){
  if(!buffer)return
  const t=ac.currentTime,f=app.score(1),id=app.score(2),p=app.score(0)
  const reset=id!==session
  if(reset||f&1){
   if(sources.length){
    offset=(offset+Math.max(0,t-start))%period
    for(const node of sources)node.stop(t+.035)
    sources=[]
   }
   if(reset)offset=0
   session=id
  }
  if(!(f&1)&&!sources.length){
   start=t+.016
   for(const [dest,head,data] of [[piano,guard,buffer],[strings,period+3*guard,buffer],[stars,0,glints]]){
    const node=ac.createBufferSource()
    node.buffer=data;node.loop=true;node.loopStart=head;node.loopEnd=head+period
    node.connect(dest);node.start(start,head+offset);sources.push(node)
   }
  }
  const level=app.score(3)
  if(f!==flags||reset||level!==tail)ramp(out.gain,f&7?0:level,t,f&7?.007:level<1?.042:.12)
  tail=level
  flags=f
  // Keep the melody present, leaving room for small contacts. Ease the
  // accompaniment back on a fracture, never on each individual grain.
  const target=.715-.074*Math.max(0,(p-.38)/.62)-.085*app.score(4)
  if(reset||Math.abs(target-bed)>.003){
   ramp(mix.gain,target,t,reset?.035:target<bed?.024:.23)
   bed=target
  }
  if(!reset&&Math.abs(p-last)<.005)return
  last=p
  const curve=(a,b)=>{const v=Math.min(1,Math.max(0,(p-a)/(b-a)));return v*v*(3-2*v)}
  const town=curve(.11,.31),bloom=curve(.29,.97),space=curve(.55,1)
  const slew=reset?.035:.54
  ramp(bass.frequency,245-205*town,t,slew)
  ramp(air.frequency,4400+3400*town+6100*bloom,t,slew)
  ramp(piano.gain,.305-.088*town-.115*bloom,t,slew)
  ramp(strings.gain,.020*town+.235*bloom,t,slew)
  ramp(stars.gain,.090*space,t,slew)
  ramp(wet.gain,.015+.045*town+.18*bloom+.11*space,t,slew)
 }
 fetch('orbit.mp3?v=7.2').then(r=>{if(!r.ok)throw Error('audio');return r.arrayBuffer()})
  .then(a=>ac.decodeAudioData(a)).then(b=>{glints=shimmer(b);buffer=b;update()})
  .catch(()=>console.warn('BGM unavailable'))
 return update
}
