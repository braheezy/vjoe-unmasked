/* A small, dependency-free planetarium. Decorative motion carries no ETA;
   modules, runner satellites and arrival blooms are driven by real snapshots. */
export function observatoryCoverage(units) {
  // Match the Regions view's unknown/ classification. Weight by code bytes so
  // splitting one region into many modules cannot inflate either percentage.
  let bytes=0, discovered=0, decompiled=0;
  for (const unit of units) {
    const size=Number.isFinite(unit.code_bytes)?Math.max(0,unit.code_bytes):0;
    bytes+=size;
    if(typeof unit.name==='string'&&!unit.name.startsWith('unknown/'))discovered+=size;
    decompiled+=Number.isFinite(unit.registered_bytes)?Math.min(size,Math.max(0,unit.registered_bytes)):0;
  }
  return {discovery:bytes?discovered/bytes:0, decompile:bytes?decompiled/bytes:0};
}

export function createObservatory(canvas, {motionButton, expandButton, openRun}) {
  const ctx = canvas.getContext('2d', {alpha:false});
  if (!ctx) {
    motionButton.disabled = true;
    expandButton.disabled = true;
    return {update(){}, setStale(){}, celebrate(){}};
  }
  const stage = canvas.parentElement;
  const reduced = matchMedia('(prefers-reduced-motion: reduce)');
  const tau = Math.PI * 2;
  const palette = {cyan:[100,219,240], mint:[255,205,49], violet:[173,144,242], gold:[255,193,130], rose:[248,148,191]};
  const kinds = {factory:'cyan', focused:'rose', region:'violet', donor:'gold', submission:'mint', preflight:'cyan'};
  let width=1, height=1, ratio=1, time=0, last=0, raf=0, visible=true, stale=true;
  let hasData=false, reveal=0, sceneOpacity=1, sourceUnits=null, moduleNodes=[];
  let coverage={discovery:0,decompile:0}, targetCoverage={...coverage};
  stage.dataset.scene='loading';
  let paused = reduced.matches;
  try { paused = reduced.matches || localStorage.getItem('factory-observatory-paused') === 'true'; } catch {}
  let progress=null, units=[], runners=[], previousTotal=null, bursts=[], hitTargets=[];
  let pointer={x:0,y:0,inside:false}, drift={x:0,y:0};
  const backdrop = document.createElement('canvas');
  const sprites = Object.fromEntries(Object.entries(palette).map(([key, rgb]) => {
    const sprite=document.createElement('canvas'); sprite.width=sprite.height=96;
    const c=sprite.getContext('2d'), g=c.createRadialGradient(48,48,0,48,48,48);
    g.addColorStop(0,`rgba(255,255,255,.95)`);
    g.addColorStop(.07,`rgba(${rgb},.85)`);
    g.addColorStop(.23,`rgba(${rgb},.22)`);
    g.addColorStop(1,`rgba(${rgb},0)`);
    c.fillStyle=g;c.fillRect(0,0,96,96);return [key,sprite];
  }));
  function seed(n) {const x=Math.sin(n*127.1+311.7)*43758.5453;return x-Math.floor(x);}
  // Fixed, bounded dust pool: density is coverage-driven, not module-count-driven.
  const dust=Array.from({length:420},(_,i)=>{
    const y=seed(i+1200)*2-1,a=seed(i+1700)*tau,r=Math.sqrt(1-y*y);
    return {x:Math.cos(a)*r,y,z:Math.sin(a)*r,depth:.65+seed(i+2200)*.6,phase:seed(i+2700)*tau};
  });
  function glow(x,y,size,color='cyan',alpha=1) {
    ctx.globalAlpha=alpha*sceneOpacity;ctx.drawImage(sprites[color],x-size/2,y-size/2,size,size);ctx.globalAlpha=sceneOpacity;
  }
  function geometry() {
    const narrow=width<700;
    return {cx:width*(narrow ? .55 : .68)+drift.x*12, cy:height*(narrow ? .61 : .48)+drift.y*9,
      r:Math.min(width*(narrow ? .27 : .235),height*.34)};
  }
  function project(x,y,z,g,spin=time*(.035-.013*coverage.decompile)) {
    const a=x*Math.cos(spin)+z*Math.sin(spin), b=-x*Math.sin(spin)+z*Math.cos(spin);
    const tilt=-.25+drift.y*.05, yy=y*Math.cos(tilt)-b*Math.sin(tilt), zz=y*Math.sin(tilt)+b*Math.cos(tilt);
    const perspective=3.8/(3.8-zz);
    return {x:g.cx+a*g.r*perspective,y:g.cy+yy*g.r*perspective,z:zz,scale:perspective};
  }
  function orbit(angle,index,g) {
    const radius=1.22+(index%3)*.13, tilt=.28+(index%4)*.42, yaw=index*1.13;
    const x=Math.cos(angle)*radius, y=Math.sin(angle)*Math.sin(tilt)*radius, z=Math.sin(angle)*Math.cos(tilt)*radius;
    return project(x*Math.cos(yaw)-y*Math.sin(yaw),x*Math.sin(yaw)+y*Math.cos(yaw),z,g,.25);
  }
  function resize() {
    const bounds=stage.getBoundingClientRect();width=Math.max(1,bounds.width);height=Math.max(1,bounds.height);
    ratio=Math.min(devicePixelRatio||1,1.75);canvas.width=Math.round(width*ratio);canvas.height=Math.round(height*ratio);
    backdrop.width=canvas.width;backdrop.height=canvas.height;
    const b=backdrop.getContext('2d');b.scale(ratio,ratio);b.fillStyle='#301329';b.fillRect(0,0,width,height);
    // Cache the printed speed lines and halftone screen at display resolution.
    const {cx,cy,r}=geometry();
    b.save();
    b.translate(cx,cy);
    for(let i=0;i<160;i++) {
      b.rotate(tau/160);
      b.fillStyle=['#831931','#c21c31','#57142d','#f34324'][i%4];
      const reach=Math.hypot(width,height);
      b.beginPath();
      b.moveTo(r*(.55+seed(i)*.48),0);
      b.lineTo(reach,-reach*.04);
      b.lineTo(reach,reach*seed(i+50)*.04);
      b.fill();
    }
    b.restore();
    b.fillStyle='#120c2299';
    for(let y=0;y<height;y+=7) for(let x=y%2*3.5;x<width;x+=7) {
      b.beginPath();b.arc(x,y,1.6,0,tau);b.fill();
    }
    for(let i=0;i<320;i++) {
      const x=seed(i)*width,y=seed(i+400)*height,s=seed(i+800);
      b.fillStyle=`rgba(182,205,231,${.08+s*.34})`;b.beginPath();b.arc(x,y,s>.97?1.25:.3+s*.45,0,tau);b.fill();
      if(s>.98){b.strokeStyle='#b5dcf933';b.beginPath();b.moveTo(x-4,y);b.lineTo(x+4,y);b.moveTo(x,y-4);b.lineTo(x,y+4);b.stroke();}
    }
    request();
  }
  function drawAmbient(g, opacity) {
    // A few cached glow sprites and two ellipses, with no invented worker data.
    sceneOpacity=opacity;ctx.globalAlpha=opacity;
    const breath=1+Math.sin(time*.7)*.035;
    glow(g.cx,g.cy,g.r*1.6*breath,'cyan',.24);
    glow(g.cx+g.r*.18,g.cy-g.r*.1,g.r*.8,'violet',.2);
    for(let ring=0;ring<2;ring++) {
      ctx.beginPath();ctx.ellipse(g.cx,g.cy,g.r*(.65+ring*.18),g.r*(.25+ring*.1),-.3+Math.sin(time*.12)*.08,0,tau);
      ctx.strokeStyle=ring?'#a99ce52a':'#87d8e333';ctx.lineWidth=.8;ctx.stroke();
    }
    for(let i=0;i<24;i++) {
      const a=i/24*tau+time*.07, r=g.r*(.55+seed(i)*.4);
      glow(g.cx+Math.cos(a)*r,g.cy+Math.sin(a)*r*.43,6+seed(i+30)*7,i%3?'cyan':'violet',.3+seed(i)*.35);
    }
    glow(g.cx,g.cy,32*breath,'mint',.65);
  }
  function emblem(g, fraction) {
    ctx.save();
    ctx.translate(g.cx,g.cy);
    ctx.scale(g.r,g.r);
    ctx.globalCompositeOperation='source-over';
    ctx.lineCap='round';
    // The inner ring measures the active dashboard metric.
    for(const [radius,size,color,end] of [
      [.5,.13,'#100914',1],[.5,.068,'#53405a',1],[.5,.068,'#ffca23',fraction],
    ]) {
      if(!end)continue;
      ctx.beginPath();ctx.arc(0,0,radius,-tau/4,tau*(end-.25));
      ctx.strokeStyle=color;ctx.lineWidth=size;ctx.stroke();
    }
    ctx.beginPath();
    for(let i=0;i<24;i++) {
      const a=i*tau/24+time*.06, r=i%2?.29:.42;
      ctx.lineTo(Math.cos(a)*r,Math.sin(a)*r);
    }
    ctx.closePath();ctx.fillStyle='#ffbd22';ctx.fill();
    ctx.strokeStyle='#130c16';ctx.lineWidth=.03;ctx.stroke();
    ctx.beginPath();
    ctx.moveTo(-.31,-.24);ctx.lineTo(-.08,-.19);ctx.lineTo(-.035,.07);
    ctx.lineTo(.22,-.25);ctx.lineTo(.46,-.31);ctx.lineTo(.02,.32);
    ctx.lineTo(-.14,.34);ctx.closePath();
    ctx.lineJoin='round';ctx.lineWidth=.1;ctx.stroke();
    ctx.strokeStyle='#fff3cd';ctx.lineWidth=.045;ctx.stroke();
    ctx.fillStyle='#ed202a';ctx.fill();
    ctx.restore();
  }
  function draw() {
    ctx.globalAlpha=1;ctx.globalCompositeOperation='source-over';
    ctx.setTransform(1,0,0,1,0,0);ctx.drawImage(backdrop,0,0);ctx.setTransform(ratio,0,0,ratio,0,0);
    if (paused || reduced.matches) { drift.x=drift.y=0; }
    else { drift.x+=(pointer.x-drift.x)*.035;drift.y+=(pointer.y-drift.y)*.035; }
    const g=geometry();ctx.globalCompositeOperation='lighter';
    const blend=reveal*reveal*(3-2*reveal);
    if(blend<1)drawAmbient(g,1-blend);
    if(!hasData || blend===0) {
      hitTargets=[];canvas.style.cursor='default';
      ctx.globalAlpha=1;ctx.globalCompositeOperation='source-over';return;
    }
    sceneOpacity=blend;ctx.globalAlpha=blend;g.r*=.92+.08*blend;
    ctx.globalCompositeOperation='source-over';
    ctx.beginPath();ctx.arc(g.cx,g.cy,g.r*1.055,0,tau);
    ctx.fillStyle='#211534';ctx.fill();
    ctx.lineWidth=6;ctx.strokeStyle='#110917';ctx.stroke();
    ctx.lineWidth=2;ctx.strokeStyle='#ffa134';ctx.stroke();
    ctx.globalCompositeOperation='lighter';
    const discovery=coverage.discovery, decompile=coverage.decompile;
    const light=Math.sqrt(decompile), haze=1-decompile;
    // Unidentified code is diffuse violet dust. Named regions bring density and
    // structure; registered C brings clarity and gold light. Dust is atmospheric,
    // separate from the one-point-per-module constellation below.
    glow(g.cx,g.cy,g.r*(2.7-.7*discovery),'violet',.11*haze);
    glow(g.cx,g.cy,g.r*2,'mint',light*.18);
    const density=40+380*discovery, turbulence=(1-discovery)*.16+haze*.05;
    for(let i=0;i<Math.min(dust.length,Math.ceil(density));i++) {
      const mote=dust[i], presence=Math.min(1,Math.max(0,(density-i)/8));
      const radius=mote.depth*(1.4-.4*discovery)+Math.sin(time*.22+mote.phase)*turbulence;
      const p=project(mote.x*radius,mote.y*radius,mote.z*radius,g);
      const depth=(p.z+2)/3.5, color=seed(i+3200)<decompile?'mint':seed(i+3700)<discovery?'cyan':'violet';
      const alpha=presence*depth*(.12+.25*discovery+.3*light);
      if(i%5===0)glow(p.x,p.y,(9+light*12)*p.scale,color,alpha*.5);
      ctx.fillStyle=`rgba(${palette[color]},${alpha})`;
      ctx.beginPath();ctx.arc(p.x,p.y,(.45+light*.5)*p.scale,0,tau);ctx.fill();
    }
    // Wide, translucent silk ribbons surround the sphere, like a long exposure.
    for(let band=0;band<9;band++) {
      const strength=Math.min(1,Math.max(0,2+discovery*7-band));
      if(!strength)continue;
      ctx.beginPath();
      for(let i=0;i<=110;i++) {
        const u=i/110, a=u*tau, ripple=.02+.065*(1-discovery)+.035*haze;
        const radius=1.18+band*.022+Math.sin(a*3+time*.15)*ripple;
        const p=project(Math.cos(a)*radius,Math.sin(a)*.29+Math.sin(a*2+time*.08+band*.12)*ripple*2,Math.sin(a)*radius,g,.45);
        if(!i)ctx.moveTo(p.x,p.y);else ctx.lineTo(p.x,p.y);
      }
      ctx.strokeStyle=band===3?'#ffc329':'#ff4135';
      ctx.globalAlpha=blend*strength*(band===3?.85:.4);
      ctx.lineWidth=band===3?3:1;ctx.stroke();ctx.globalAlpha=blend;
    }
    // Meridians, parallels and a slowly revolving point cloud give depth without WebGL.
    for(let ring=0;ring<9;ring++) {
      ctx.beginPath();
      for(let i=0;i<=96;i++) {
        const a=i/96*tau, longitude=ring/9*Math.PI;
        const p=project(Math.cos(a)*Math.cos(longitude),Math.sin(a),Math.cos(a)*Math.sin(longitude),g);
        if(!i)ctx.moveTo(p.x,p.y);else ctx.lineTo(p.x,p.y);
      }
      ctx.strokeStyle=`rgba(113,169,205,${.012+.065*discovery})`;ctx.lineWidth=.6;ctx.stroke();
    }
    const points=moduleNodes.map(node => ({...node,...project(node.x,node.y,node.z,g)}));
    // Local filaments connect nearby modules; no implied dependency graph.
    ctx.lineWidth=.65;
    for(let i=0;i<points.length;i++) {
      const a=points[i];if(a.z<-.2)continue;
      for(const step of [21,34]) {
        const b=points[i+step];if(!b||b.z<-.2||Math.hypot(a.x-b.x,a.y-b.y)>g.r*.25)continue;
        ctx.strokeStyle=a.lit&&b.lit?`rgba(112,231,205,${.08+.16*light})`:`rgba(139,161,216,${.015+.06*discovery})`;
        ctx.beginPath();ctx.moveTo(a.x,a.y);ctx.lineTo(b.x,b.y);ctx.stroke();
      }
    }
    points.sort((a,b)=>a.z-b.z);
    for(const p of points) {
      const alpha=(p.z+1.6)/2.6;
      if(p.lit)glow(p.x,p.y,(p.complete?17:11)*p.scale*(1+light*.4),p.color,alpha*(.45+.4*light));
      ctx.fillStyle=`rgba(${palette[p.color]},${alpha*(p.lit ? .92 : .32)})`;
      const size=(p.complete?4:p.lit?3:1.5)*p.scale;
      ctx.beginPath();
      for(let i=0;i<8;i++) {
        const r=i%2?size*.32:size, a=i*tau/8;
        ctx.lineTo(p.x+r*Math.cos(a),p.y+r*Math.sin(a));
      }
      ctx.fill();
    }
    emblem(g,progress ?? decompile);
    // Exactly one satellite per live session. Trails stop on stale data/cooldown.
    hitTargets=[];
    runners.forEach((run,index) => {
      const color=kinds[run.kind]||'cyan', frozen=run.pipeline?.rate_limit?.paused;
      const angle=(frozen?0:time*.16*(index%2?-1:1))+index*2.4;
      ctx.beginPath();
      for(let j=0;j<=100;j++){const p=orbit(j/100*tau,index,g);if(!j)ctx.moveTo(p.x,p.y);else ctx.lineTo(p.x,p.y);}
      ctx.strokeStyle=`rgba(${palette[color]},.12)`;ctx.lineWidth=.7;ctx.stroke();
      for(let j=30;j>=0;j--) {
        const p=orbit(angle-j*.012*(index%2?-1:1),index,g);
        glow(p.x,p.y,j===0?38:8,color,(1-j/31)*(frozen ? .25 : .65));
      }
      const p=orbit(angle,index,g);glow(p.x,p.y,13,color,1);
      hitTargets.push({...p,id:run.id,label:run.options?.unit||({factory:'Matching batch',region:'Region research',donor:'SDK reuse',focused:'Dedicated attempt'}[run.kind]||run.kind),color});
    });
    bursts=bursts.filter(b=>time-b.at<4);
    bursts.forEach(b=> {
      const age=time-b.at, fade=Math.max(0,1-age/4);
      ctx.beginPath();ctx.ellipse(g.cx,g.cy,g.r*(.3+age*.42),g.r*(.18+age*.23),-.3,0,tau);
      ctx.strokeStyle=`rgba(154,255,211,${fade*.32})`;ctx.lineWidth=1.5;ctx.stroke();
      for(let i=0;i<32;i++) {
        const a=i/32*tau+b.at, radius=age*(.25+seed(i)*.35);
        const p=project(Math.cos(a)*radius,Math.sin(a)*radius,Math.sin(a*3)*radius*.5,g);
        glow(p.x,p.y,14*fade+2,i%3?'mint':'gold',fade*.7);
      }
    });
    ctx.globalCompositeOperation='source-over';
    // Delicate calibration marks anchor the airy scene to its real codebase.
    ctx.strokeStyle='#7893ac35';ctx.lineWidth=.75;
    for(let i=0;i<64;i++) {
      const a=i/64*tau, r=g.r*1.65;
      ctx.beginPath();ctx.moveTo(g.cx+Math.cos(a)*r,g.cy+Math.sin(a)*r*.72);
      ctx.lineTo(g.cx+Math.cos(a)*(r+(i%8?3:8)),g.cy+Math.sin(a)*(r+(i%8?3:8))*.72);ctx.stroke();
    }
    const hovered=pointer.inside?hitTargets.find(p=>Math.hypot(p.x-(pointer.x+1)*width/2,p.y-(pointer.y+1)*height/2)<25):null;
    canvas.style.cursor=hovered&&!stale?'pointer':'default';
    if(hovered) {
      const label=hovered.label.slice(0,46);ctx.font='11px ui-monospace, monospace';
      const w=ctx.measureText(label).width+22,x=Math.max(8,Math.min(width-w-8,hovered.x-w/2)),y=Math.max(12,hovered.y-42);
      ctx.fillStyle='#101c2ef0';ctx.fillRect(x,y,w,27);ctx.strokeStyle='#93cdd455';ctx.strokeRect(x,y,w,27);
      ctx.fillStyle='#d1f4ee';ctx.fillText(label,x+11,y+18);
    }
  }
  function animate(now) {
    raf=0;if(!visible||document.hidden)return;
    const moving=!paused&&!reduced.matches&&(!hasData||!stale);
    if(moving&&now-last<(hasData?32:50)){raf=requestAnimationFrame(animate);return;}
    const delta=Math.min((now-last)/1000,.06);
    if(moving)time+=delta;
    if(hasData) {
      const ease=paused||reduced.matches?1:moving?1-Math.exp(-delta/1.4):0;
      for(const key of ['discovery','decompile'])coverage[key]+=(targetCoverage[key]-coverage[key])*ease;
    }
    if(hasData && reveal<1) {
      reveal=paused||reduced.matches ? 1 : Math.min(1,reveal+(moving?delta/.85:0));
      stage.dataset.scene=reveal===1?'live':'revealing';
    }
    last=now;draw();if(moving)raf=requestAnimationFrame(animate);
  }
  function request(){if(!raf&&visible&&!document.hidden)raf=requestAnimationFrame(animate);}
  function controls(){motionButton.textContent=paused||reduced.matches?'Resume motion':'Pause motion';motionButton.setAttribute('aria-pressed',String(paused||reduced.matches));motionButton.disabled=reduced.matches;motionButton.title=reduced.matches?'Your system prefers reduced motion':'';}
  motionButton.addEventListener('click',()=>{paused=!paused;try{localStorage.setItem('factory-observatory-paused',String(paused));}catch{}controls();request();});
  reduced.addEventListener('change',()=>{controls();request();});
  expandButton.addEventListener('click',()=>{const expanded=stage.classList.toggle('is-expanded');expandButton.setAttribute('aria-expanded',String(expanded));expandButton.textContent=expanded?'Collapse ↙':'Expand ↗';});
  canvas.addEventListener('pointermove',event=>{const b=canvas.getBoundingClientRect();pointer={x:(event.clientX-b.left)/width*2-1,y:(event.clientY-b.top)/height*2-1,inside:true};request();});
  canvas.addEventListener('pointerleave',()=>{pointer={x:0,y:0,inside:false};request();});
  canvas.addEventListener('click',event=>{if(stale||reveal<1)return;const b=canvas.getBoundingClientRect();const hit=hitTargets.find(p=>Math.hypot(p.x-event.clientX+b.left,p.y-event.clientY+b.top)<25);if(hit)openRun(hit.id);});
  new ResizeObserver(resize).observe(stage);
  new IntersectionObserver(entries=>{visible=entries[0].isIntersecting;if(!visible&&raf){cancelAnimationFrame(raf);raf=0;}else request();},{rootMargin:'50px'}).observe(stage);
  document.addEventListener('visibilitychange',()=>{if(document.hidden&&raf){cancelAnimationFrame(raf);raf=0;}else request();});
  controls();resize();
  return {
    update(data){
      if(!data.ready)return;
      targetCoverage=observatoryCoverage(data.units);
      progress=data.progress ?? null;
      if(!hasData){hasData=true;coverage={...targetCoverage};stage.dataset.scene='revealing';}
      if(sourceUnits!==data.units) {
        sourceUnits=data.units;units=data.units.filter(u=>u.code_bytes>0);
        moduleNodes=units.map((unit,i)=>{
          const y=1-2*(i+.5)/Math.max(units.length,1),a=i*2.3999632297,r=Math.sqrt(1-y*y);
          const complete=unit.code_bytes>0&&unit.registered_bytes===unit.code_bytes,lit=unit.registered_bytes>0;
          return {x:Math.cos(a)*r,y,z:Math.sin(a)*r,color:complete?'mint':lit?'cyan':'violet',complete,lit};
        });
      }
      runners=data.runs;
      if(Number.isFinite(data.total)) {
        if(previousTotal!==null&&data.total>previousTotal&&!paused&&!reduced.matches)bursts.push({at:time});
        previousTotal=data.total;
      }
      bursts=bursts.slice(-3);request();
    },
    setStale(value){if(stale!==value){stale=value;request();}},
    celebrate(){if(!paused&&!reduced.matches){bursts.push({at:time});bursts=bursts.slice(-3);request();}},
  };
}
