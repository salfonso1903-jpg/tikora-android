// TIME SHIFT 0.7.0 - realistic CC0 PBR asset set
import * as THREE from 'three';
import { GLTFLoader } from 'three/addons/loaders/GLTFLoader.js';
import * as SkeletonUtils from 'three/addons/utils/SkeletonUtils.js';

const canvas = document.querySelector('#game');
const renderer = new THREE.WebGLRenderer({canvas, antialias:true, alpha:false, powerPreference:'high-performance'});
renderer.setPixelRatio(Math.min(devicePixelRatio, 1.7));
renderer.setSize(innerWidth, innerHeight);
renderer.shadowMap.enabled = true;
renderer.shadowMap.type = THREE.PCFSoftShadowMap;
renderer.outputColorSpace = THREE.SRGBColorSpace;
renderer.toneMapping = THREE.ACESFilmicToneMapping;
renderer.toneMappingExposure = 1.12;

const scene = new THREE.Scene();
scene.background = new THREE.Color('#a9bdc9');
scene.fog = new THREE.Fog('#a9bdc9', 34, 120);
const camera = new THREE.PerspectiveCamera(62, innerWidth/innerHeight, .1, 220);
camera.position.set(0,6,10);
const hemi = new THREE.HemisphereLight(0xc9e5ff, 0x4b3824, 2.0); scene.add(hemi);
const sun = new THREE.DirectionalLight(0xffe0b2, 3.1); sun.position.set(-22,32,18); sun.castShadow=true;
sun.shadow.mapSize.set(2048,2048); sun.shadow.camera.left=-48; sun.shadow.camera.right=48; sun.shadow.camera.top=48; sun.shadow.camera.bottom=-48; sun.shadow.bias=-.0003; scene.add(sun);

const mat=(color,rough=.85,metal=0)=>new THREE.MeshStandardMaterial({color,roughness:rough,metalness:metal});
const mats={
 grass:mat('#526b43'), dirt:mat('#88704c'), stone:mat('#777d7e'), darkStone:mat('#40494d'), wood:mat('#60452e'),
 metal:mat('#8796a2',.35,.72), gold:mat('#c59c4c',.38,.5), cloth:mat('#6c2930'), skin:mat('#c58f6c'), leather:mat('#65452f'),
 enemy:mat('#6e3430'), blue:mat('#314f71'), glass:mat('#78cfe9',.25,.25), neon:mat('#25dfff',.25,.5),
 sand:mat('#a78a5a'), concrete:mat('#68717a'), asphalt:mat('#252e39'), white:mat('#c6d5e1')
};
const boxGeo=new THREE.BoxGeometry(1,1,1);
function box(parent, material, x,y,z,sx,sy,sz, cast=true){
 const m=new THREE.Mesh(boxGeo,material);m.position.set(x,y,z);m.scale.set(sx,sy,sz);m.castShadow=cast;m.receiveShadow=true;parent.add(m);return m;
}
function cylinder(parent,material,x,y,z,rt,rb,h,seg=12){
 const m=new THREE.Mesh(new THREE.CylinderGeometry(rt,rb,h,seg),material);m.position.set(x,y,z);m.castShadow=true;m.receiveShadow=true;parent.add(m);return m;
}
function sphere(parent,material,x,y,z,sx,sy=sx,sz=sx){
 const m=new THREE.Mesh(new THREE.SphereGeometry(1,16,12),material);m.position.set(x,y,z);m.scale.set(sx,sy,sz);m.castShadow=true;parent.add(m);return m;
}
function group(parent=scene){const g=new THREE.Group();parent.add(g);return g;}

const groundGeo=new THREE.PlaneGeometry(190,190,80,80);groundGeo.rotateX(-Math.PI/2);
const pos=groundGeo.attributes.position;
for(let i=0;i<pos.count;i++){const x=pos.getX(i),z=pos.getZ(i);pos.setY(i,Math.sin(x*.12)*.32+Math.cos(z*.09)*.27+Math.sin((x+z)*.05)*.18);}
groundGeo.computeVertexNormals();
const ground=new THREE.Mesh(groundGeo,mats.grass);ground.receiveShadow=true;scene.add(ground);

const eras={
 medieval:{sky:'#9fb8c2',fog:'#9fb8c2',ground:'#526b43',title:'ORTA ÇAĞ • SINIR KALESİ',mission:'Haydutları yen ve kaleye giden yolu aç.',accent:'#c59c4c'},
 ancient:{sky:'#d2b58c',fog:'#c9ad86',ground:'#a18a62',title:'ANTİK DÖNEM • ROMA SINIRI',mission:'Arenaya ilerle ve lejyon haydutlarını yen.',accent:'#d2a85d'},
 modern:{sky:'#8cabbf',fog:'#7f9aaf',ground:'#525b64',title:'GÜNÜMÜZ • KUŞATILMIŞ ŞEHİR',mission:'Şehir meydanını düşmanlardan temizle.',accent:'#78cbe5'},
 future:{sky:'#1a2745',fog:'#1a2745',ground:'#242c45',title:'GELECEK • NEON MEGAKENT',mission:'Enerji çekirdeğini koruyan dronları etkisiz hâle getir.',accent:'#25dfff'}
};
let era='medieval';
const worlds={};
function createCastle(){ return group(); }
function createArena(){ return group(); }
function createModern(){ return group(); }
function createFuture(){ return group(); }
worlds.medieval=createCastle();worlds.ancient=createArena();worlds.modern=createModern();worlds.future=createFuture();

function makePerson(team='player'){
 const root=group();
 const skin=team==='enemy'?mat('#9b6c54'):mats.skin;
 const armor=team==='enemy'?mats.enemy:(era==='future'?mat('#283e5e',.3,.7):mats.blue);
 const torso=box(root,armor,0,1.45,0,.78,.9,.42);torso.rotation.z=-.04;
 box(root,mats.leather,0,.92,0,.68,.18,.38);
 const head=sphere(root,skin,0,2.12,0,.25,.3,.25);
 const helmet=sphere(root,team==='enemy'?mats.darkStone:mats.gold,0,2.34,0,.29,.13,.29);
 const leftArm=group(root);leftArm.position.set(-.49,1.78,0);cylinder(leftArm,armor,0,-.32,0,.12,.15,.65,8);
 const rightArm=group(root);rightArm.position.set(.49,1.78,0);cylinder(rightArm,armor,0,-.32,0,.12,.15,.65,8);
 const leftLeg=group(root);leftLeg.position.set(-.2,.85,0);cylinder(leftLeg,mats.leather,0,-.32,0,.13,.17,.72,8);
 const rightLeg=group(root);rightLeg.position.set(.2,.85,0);cylinder(rightLeg,mats.leather,0,-.32,0,.13,.17,.72,8);
 const sword=group(rightArm);sword.position.set(0,-.57,-.05);cylinder(sword,mats.metal,0,-.2,0,.045,.045,.48,8);box(sword,mats.gold,0,-.45,0,.38,.08,.12);box(sword,mats.stone,0,.05,0,.15,.2,.08);
 root.userData={leftArm,rightArm,leftLeg,rightLeg,sword,team,phase:Math.random()*5,health:100};
 return root;
}
const player=makePerson('player');player.position.set(0,0,7);scene.add(player);
const enemies=[];
for(let i=0;i<8;i++){const e=makePerson('enemy');e.position.set((Math.random()-.5)*22,0,-7-Math.random()*25);e.userData.health=70;e.userData.cool=Math.random();scene.add(e);enemies.push(e);}
const horse=group();horse.visible=false;
const hbody=sphere(horse,mat('#64452f'),0,1.1,0,1.25,.65,.55);const hneck=cylinder(horse,mat('#64452f'),.72,1.55,-.05,.28,.43,1.1,10);hneck.rotation.z=-.45;sphere(horse,mat('#493123'),1,2,-.28,.38,.3,.3);
for(const x of [-.75,.75])for(const z of [-.3,.3])cylinder(horse,mat('#493123'),x,.46,z,.1,.13,.9,8);
horse.position.set(5,0,3);scene.add(horse);

// Imported CC0 game-ready GLB assets: animated knight/enemies, textured castle and horse.
const gltfLoader = new GLTFLoader();
const assetBase = import.meta.env.BASE_URL + 'assets/';
function fitAsset(model, targetHeight, faceForward=true) {
 const bounds = new THREE.Box3().setFromObject(model);
 const size = new THREE.Vector3(); bounds.getSize(size);
 const factor = targetHeight / Math.max(size.y, .001);
 model.scale.setScalar(factor);
 model.position.y -= bounds.min.y * factor;
 if (faceForward) model.rotation.y = Math.PI;
 model.traverse(o => { if (o.isMesh) { o.castShadow = true; o.receiveShadow = true; } });
 return model;
}
function addStaticAsset(gltf, parent, targetHeight, position, rotationY=0) {
 const model = SkeletonUtils.clone(gltf.scene);
 fitAsset(model, targetHeight, false);
 model.position.set(position[0], position[1], position[2]);
 model.rotation.y = rotationY;
 parent.add(model);
 return model;
}
function attachAnimatedAsset(target, gltf, targetHeight, extraClips = [], swordAsset = null) {
 const model = SkeletonUtils.clone(gltf.scene);
 fitAsset(model, targetHeight, true);
 // Keep the controller/root and physics logic, replace only the temporary blockout body.
 for (const child of target.children) child.visible = false;
 target.add(model);
 const mixer = new THREE.AnimationMixer(model);
 const clips = [...(gltf.animations || []), ...extraClips];
 const findClip = (...names) => clips.find(c => names.some(n => c.name.toLowerCase().includes(n)));
 const selected = {
  idle: findClip('idle'),
  walk: findClip('walking_a','walking','walk','running_a'),
  run: findClip('running_a','running','run'),
  attack: findClip('1h_melee_attack_chop','melee_attack','attack'),
  death: findClip('death_a','death')
 };
 const actions = {};
 for (const [key, clip] of Object.entries(selected)) if (clip) actions[key] = mixer.clipAction(clip);
 target.userData.assetModel = model;
 if (swordAsset) addRealisticSword(model, swordAsset);
 target.userData.assetMixer = mixer;
 target.userData.assetActions = actions;
 target.userData.activeAssetAction = '';
 return model;
}
function playAssetAction(target, key) {
 const actions = target.userData.assetActions;
 if (!actions || !actions[key] || target.userData.activeAssetAction === key) return;
 const next = actions[key], previous = actions[target.userData.activeAssetAction];
 next.reset().fadeIn(.18).play();
 if (previous) previous.fadeOut(.18);
 target.userData.activeAssetAction = key;
}
function addRealisticSword(model, swordAsset) {
 let hand = null;
 model.traverse(node => {
  const name = node.name.toLowerCase().replace(/[^a-z0-9]/g, '');
  if (!hand && (name === 'righthand' || name.endsWith('righthand') || name.includes('mixamorigrighthand'))) hand = node;
 });
 if (!hand) {
  console.warn('Right-hand bone not found; realistic sword skipped for this model.');
  return;
 }
 const weapon = SkeletonUtils.clone(swordAsset.scene);
 const bounds = new THREE.Box3().setFromObject(weapon);
 const size = new THREE.Vector3();
 bounds.getSize(size);
 const longest = Math.max(size.x, size.y, size.z, 0.001);
 weapon.scale.setScalar(1.05 / longest);
 weapon.position.set(0, -0.22, -0.04);
 weapon.rotation.set(Math.PI / 2, Math.PI, 0);
 hand.add(weapon);
}
async function loadGameAssets() {
 const jobs = [
  ['knight','knight.glb'],['soldier','soldier.glb'],
  ['captain','captain.glb'],['inquisitor','inquisitor.glb'],['motion','motion.glb'],
  ['castle','castle.glb'],['colosseum','colosseum.glb'],
  ['city','city.glb'],['future','future.glb'],
  ['horse','horse.glb'],['sword','sword.glb']
 ];
 const loaded = {};
 await Promise.all(jobs.map(async ([key,file]) => {
  try { loaded[key] = await gltfLoader.loadAsync(assetBase + file); }
  catch (err) { console.error('Required high-detail asset failed:', file, err); }
 }));
 const sharedClips = ['motion','captain','inquisitor']
  .flatMap(key => loaded[key]?.animations || []);
 if (loaded.knight) {
  attachAnimatedAsset(player, loaded.knight, 2.05, sharedClips, loaded.sword);
  playAssetAction(player,'idle');
 }
 const enemyVariants = [loaded.soldier, loaded.captain, loaded.inquisitor].filter(Boolean);
 if (enemyVariants.length) {
  enemies.forEach((enemy, index) => {
   attachAnimatedAsset(enemy, enemyVariants[index % enemyVariants.length], 2.0, sharedClips, loaded.sword);
   playAssetAction(enemy,'idle');
  });
 }
 if (loaded.castle) addStaticAsset(loaded.castle, worlds.medieval, 18, [0,0,-28]);
 if (loaded.colosseum) addStaticAsset(loaded.colosseum, worlds.ancient, 17, [0,0,-25]);
 if (loaded.city) {
  const citySpots = [
   [-19,-31,13], [19,-31,13], [-20,-10,12], [20,-10,12],
   [-30,-49,15], [30,-49,15], [-31,10,12], [31,10,12]
  ];
  citySpots.forEach(([x,z,h], index) => {
   const building = addStaticAsset(loaded.city, worlds.modern, h, [x,0,z], index % 2 ? Math.PI : 0);
  });
 }
 if (loaded.future) {
  const futureSpots = [
   [-20,-31,16], [20,-31,16], [-21,-9,14], [21,-9,14],
   [-31,-49,17], [31,-49,17], [-31,11,14], [31,11,14]
  ];
  futureSpots.forEach(([x,z,h], index) => {
   addStaticAsset(loaded.future, worlds.future, h, [x,0,z], index % 2 ? Math.PI / 2 : 0);
  });
 }
 if (loaded.horse) {
  const mount = SkeletonUtils.clone(loaded.horse.scene);
  fitAsset(mount, 1.7, true);
  for (const child of horse.children) child.visible = false;
  horse.add(mount);
  horse.userData.hasRealModel = true;
  horse.visible = false;
 }
 const missing = jobs.filter(([key]) => !loaded[key]).map(([,file]) => file);
 if (missing.length) say('Eksik 3D varlık: ' + missing.join(', '));
 else say('Gerçekçi PBR savaş varlıkları yüklendi.');
}
loadGameAssets();


const state={hp:100,gold:1200,level:1,kills:0,xp:0,yaw:0,pitch:.18,vy:0,onGround:true,moveX:0,moveY:0,attackTime:0,attackCooldown:0,invuln:0};
const ui={hpText:document.querySelector('#hpText'),hpBar:document.querySelector('#hpBar'),level:document.querySelector('#levelText'),gold:document.querySelector('#goldText'),kills:document.querySelector('#killsText'),missionTitle:document.querySelector('#missionTitle'),missionText:document.querySelector('#missionText'),message:document.querySelector('#message')};
let msgTimer=0;
function say(t){ui.message.textContent=t;ui.message.classList.add('show');msgTimer=2.0;}
function updateHud(){ui.hpText.textContent=Math.max(0,Math.ceil(state.hp))+' / 100';ui.hpBar.style.width=Math.max(0,state.hp)+'%';ui.level.textContent=state.level;ui.gold.textContent=state.gold.toLocaleString('tr-TR');ui.kills.textContent=state.kills;}
function setEra(key){
 era=key;const e=eras[key];scene.background.set(e.sky);scene.fog.color.set(e.fog);ground.material= key==='medieval'?mats.grass:key==='ancient'?mats.sand:key==='modern'?mats.asphalt:mat('#252b43',.4,.3);
 Object.keys(worlds).forEach(k=>worlds[k].visible=k===key);
 hemi.intensity=key==='future'?1.05:2.0;sun.intensity=key==='future'?1.1:3.1;
 document.querySelectorAll('[data-era]').forEach(b=>b.classList.toggle('active',b.dataset.era===key));
 ui.missionTitle.textContent=e.title;ui.missionText.textContent=e.mission;say(e.title);
 // Give each era a distinct weapon finish.
 player.userData.sword.children[0].material=key==='future'?mats.neon:mats.metal;
}
document.querySelectorAll('[data-era]').forEach(b=>b.addEventListener('click',()=>setEra(b.dataset.era)));

let keys={};addEventListener('keydown',e=>{keys[e.key.toLowerCase()]=true;if([' ','arrowup','arrowdown','arrowleft','arrowright'].includes(e.key.toLowerCase()))e.preventDefault();});
addEventListener('keyup',e=>keys[e.key.toLowerCase()]=false);
let joyPointer=null;const stickOuter=document.querySelector('#stickOuter'),stick=document.querySelector('#stick');
function joy(e){const r=stickOuter.getBoundingClientRect(),cx=r.left+r.width/2,cy=r.top+r.height/2;let dx=e.clientX-cx,dy=e.clientY-cy;const max=35,len=Math.hypot(dx,dy);if(len>max){dx=dx/len*max;dy=dy/len*max;}state.moveX=dx/max;state.moveY=-dy/max;stick.style.transform='translate('+dx+'px,'+dy+'px)';}
stickOuter.addEventListener('pointerdown',e=>{joyPointer=e.pointerId;stickOuter.setPointerCapture(joyPointer);joy(e);});
stickOuter.addEventListener('pointermove',e=>{if(e.pointerId===joyPointer)joy(e);});
function releaseJoy(){joyPointer=null;state.moveX=state.moveY=0;stick.style.transform='translate(0,0)';}
stickOuter.addEventListener('pointerup',releaseJoy);stickOuter.addEventListener('pointercancel',releaseJoy);

let drag=null;
canvas.addEventListener('pointerdown',e=>{drag={x:e.clientX,y:e.clientY,id:e.pointerId};canvas.setPointerCapture(e.pointerId);});
canvas.addEventListener('pointermove',e=>{if(!drag||drag.id!==e.pointerId)return;const dx=e.clientX-drag.x,dy=e.clientY-drag.y;state.yaw-=dx*.004;state.pitch=THREE.MathUtils.clamp(state.pitch+dy*.002,-.05,.55);drag.x=e.clientX;drag.y=e.clientY;});
canvas.addEventListener('pointerup',()=>drag=null);canvas.addEventListener('pointercancel',()=>drag=null);
document.querySelector('#attack').addEventListener('pointerdown',e=>{e.preventDefault();attack();});
document.querySelector('#jump').addEventListener('pointerdown',e=>{e.preventDefault();if(state.onGround){state.vy=7.2;state.onGround=false;}});
document.querySelector('#interact').addEventListener('pointerdown',e=>{e.preventDefault();if(player.position.distanceTo(horse.position)<3.3 && horse.userData.hasRealModel){horse.visible=true;say('Eyerli ata yaklaştın.');}else say('Yakında etkileşime girilecek bir nesne yok.');});

function attack(){
 if(state.attackCooldown>0)return;
 playAssetAction(player,'attack');state.attackTime=.42;state.attackCooldown=.62;
 let target=null,best=3.5;
 const forward=new THREE.Vector3(-Math.sin(state.yaw),0,-Math.cos(state.yaw));
 for(const e of enemies){if(e.userData.health<=0)continue;const d=e.position.clone().sub(player.position);const dist=d.length();d.y=0;d.normalize();if(dist<best&&d.dot(forward)>.05){best=dist;target=e;}}
 if(target){target.userData.health-=38;if(target.userData.health<=0){target.visible=false;state.kills++;state.gold+=120;state.xp+=45;say('Düşman yenildi • +120 altın • +45 XP');if(state.xp>=state.level*100){state.xp=0;state.level++;state.hp=100;say('SEVİYE ARTTI!');}}else say('Vuruş isabet etti!');}
 else say('Saldırı boşa gitti.');
 updateHud();
}
function damage(amount){if(state.invuln>0)return;state.hp=Math.max(0,state.hp-amount);state.invuln=.75;if(state.hp===0){state.hp=100;player.position.set(0,0,7);playAssetAction(player,'idle');say('Yenildin. Kalede yeniden doğdun.');}updateHud();}

const clock=new THREE.Clock();
const vForward=new THREE.Vector3(),vRight=new THREE.Vector3(),move=new THREE.Vector3();
const camOffset=new THREE.Vector3();
function animate(){
 requestAnimationFrame(animate);const dt=Math.min(clock.getDelta(),.04),t=clock.elapsedTime;
 state.attackCooldown=Math.max(0,state.attackCooldown-dt);state.attackTime=Math.max(0,state.attackTime-dt);state.invuln=Math.max(0,state.invuln-dt);
 if(msgTimer>0){msgTimer-=dt;if(msgTimer<=0)ui.message.classList.remove('show');}
 let mx=state.moveX,my=state.moveY;
 mx+=((keys.d||keys.arrowright)?1:0)-((keys.a||keys.arrowleft)?1:0);
 my+=((keys.w||keys.arrowup)?1:0)-((keys.s||keys.arrowdown)?1:0);
 mx=THREE.MathUtils.clamp(mx,-1,1);my=THREE.MathUtils.clamp(my,-1,1);
 vForward.set(-Math.sin(state.yaw),0,-Math.cos(state.yaw));vRight.set(Math.cos(state.yaw),0,-Math.sin(state.yaw));
 move.copy(vRight).multiplyScalar(mx).addScaledVector(vForward,my);if(move.length()>1)move.normalize();
 const speed=keys.shift?8:5.2;player.position.addScaledVector(move,speed*dt);
 player.position.x=THREE.MathUtils.clamp(player.position.x,-33,33);player.position.z=THREE.MathUtils.clamp(player.position.z,-53,25);
 if(move.lengthSq()>.01){const targetYaw=Math.atan2(-move.x,-move.z);player.rotation.y=THREE.MathUtils.lerp(player.rotation.y,targetYaw,Math.min(1,dt*10));}
 state.vy-=18*dt;player.position.y+=state.vy*dt;if(player.position.y<=0){player.position.y=0;state.vy=0;state.onGround=true;}
 const moving=move.lengthSq()>.01;
 if (player.userData.assetMixer) {
  player.userData.assetMixer.update(dt);
  playAssetAction(player, state.attackTime > 0 ? 'attack' : (moving ? 'run' : 'idle'));
 }
 const walk=Math.sin(t*10)*(moving?0.7:0.04);
 player.userData.leftLeg.rotation.x=walk;player.userData.rightLeg.rotation.x=-walk;
 player.userData.leftArm.rotation.x=-walk*.7;player.userData.rightArm.rotation.x=state.attackTime>0?-2.4+state.attackTime*4:walk*.7;
 player.userData.sword.rotation.z=state.attackTime>0?Math.sin((.42-state.attackTime)/.42*Math.PI)*1.2:0;
 // Enemy pursuit and attack loops
 for(const e of enemies){if(!e.visible)continue;const d=player.position.clone().sub(e.position);d.y=0;const dist=d.length();if(dist<17){d.normalize();if(dist>1.55)e.position.addScaledVector(d,1.65*dt);else{e.userData.cool-=dt;if(e.userData.cool<=0){damage(7);playAssetAction(e,'attack');e.userData.attackAnimTime=.7;e.userData.cool=1.25;}}e.rotation.y=Math.atan2(-d.x,-d.z);}
 const phase=t*7+e.userData.phase;e.userData.leftLeg.rotation.x=Math.sin(phase)*.4;e.userData.rightLeg.rotation.x=-Math.sin(phase)*.4;e.userData.rightArm.rotation.x=Math.sin(phase)*.2;e.userData.attackAnimTime=Math.max(0,(e.userData.attackAnimTime||0)-dt);if(e.userData.assetMixer){e.userData.assetMixer.update(dt);if(e.userData.attackAnimTime<=0)playAssetAction(e,dist>1.8?'walk':'idle');}}
 const cameraDistance=8.6;camOffset.set(Math.sin(state.yaw)*cameraDistance,4.1+state.pitch*5,Math.cos(state.yaw)*cameraDistance);
 const desired=player.position.clone().add(camOffset);camera.position.lerp(desired,1-Math.pow(.001,dt));camera.lookAt(player.position.x,player.position.y+1.25,player.position.z);
 sun.position.set(player.position.x-22,32,player.position.z+18);sun.target.position.copy(player.position);sun.target.updateMatrixWorld();
 renderer.render(scene,camera);
}
updateHud();setEra('medieval');animate();
addEventListener('resize',()=>{camera.aspect=innerWidth/innerHeight;camera.updateProjectionMatrix();renderer.setSize(innerWidth,innerHeight);renderer.setPixelRatio(Math.min(devicePixelRatio,1.7));});
