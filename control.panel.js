(()=>{
const PIN = '42027';
const KEY = 'mjj_lounge_v2';

const RUNDOWN = [
  { time:'7:30 AM', title:'Pre-Flight & Seed Check', note:'Verify $10K roll, check House RTP slider & rotate Client Seed.', action:'seed', prompt:'7:30 AM PRE-FLIGHT: PitBoss 27 verified the floor seed & fresh felt. Doors open at 8:00 AM!' },
  { time:'7:45 AM', title:'Early Bird Warm-Up Rain', note:'Drop a $1,000 warm-up rain for early chatters before going live.', action:'rain1k', prompt:'7:45 AM WARM-UP: Early birds on the felt just caught a $1,000 Make It Rain before the 8:00 AM bell!' },
  { time:'8:00 AM', title:'HIT LIVE — Opening Bell', note:'Official stream start! Pin active Bounty & open the floor.', action:'live', prompt:'8:00 AM — WE ARE LIVE AT MYITCHELL\'S JUICE JOINT! Active Bounty is pinned. Drop your VIP badges in chat!' },
  { time:'8:30 AM', title:'Bonus Hunt & High-Roller Sweat', note:'Switch to 97.5% Juice Mode or arm the $1K Secret Code.', action:'drop1k', prompt:'BONUS HUNT TIME: PitBoss 27 just armed a $1,000 Secret Code Drop — watch chat & claim fast in The Cage!' },
  { time:'9:00 AM', title:'Steve & Eddie Number Pull', note:'Pull live raffle numbers & drop the $10K high-roller code.', action:'pull', prompt:'SATURDAY / STREAM NUMBER PULL: PitBoss 27 is spinning the live ticket drum — drop a 7 in chat!' },
  { time:'9:30 AM', title:'Community Table & Tip Wave', note:'Open Midnight Blackjack seats & run player-to-player tips.', action:'rain2500', prompt:'COMMUNITY TABLE OPEN: $2,500 Make It Rain on the floor — pull up a chair at Midnight Blackjack!' },
  { time:'10:00 AM', title:'Hotbox Vault Lock & Recap', note:'Remind chat to lock profits in The Vault before session close.', action:'wrap', prompt:'SESSION WRAP: Lock your profits in The Hotbox Vault before the House edge collects. Catch you next stream!' }
];
function buildPopoutHTML(){
  return `<!DOCTYPE html><html><head><meta charset="UTF-8"><title>PitBoss 27 — Off-Stream Control Panel</title>
  <style>
    :root{--bg:#08101c;--panel:#0c1726;--felt:#0f2d24;--felt2:#163e32;--mango:#ff5e14;--gold:#f5b921;--green:#22c55e;--text:#f4f6f9;--muted:#94a3b8}
    *{box-sizing:border-box;margin:0;padding:0}
    body{background:var(--bg);color:var(--text);font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif;padding:12px;font-variant-numeric:tabular-nums}
    .hdr{display:flex;justify-content:space-between;align-items:center;background:var(--felt);border:1.5px solid var(--gold);border-radius:12px;padding:10px 14px;margin-bottom:12px}
    .hdr h1{font-size:15px;color:var(--gold);letter-spacing:.6px}
    .clock{font-size:13px;font-weight:900;color:var(--green);background:#050a12;padding:5px 10px;border-radius:8px;border:1px solid rgba(245,185,33,.35)}
    .cp-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(290px,1fr));gap:12px}
    .tile{background:var(--panel);border:1px solid rgba(245,185,33,.4);border-radius:12px;padding:12px}
    .tile-head{display:flex;align-items:center;justify-content:space-between;border-bottom:1px solid rgba(245,185,33,.25);padding-bottom:7px;margin-bottom:10px}
    .tile-head h2{font-size:12px;text-transform:uppercase;letter-spacing:1px;color:var(--gold)}
    .cue{background:rgba(15,45,36,.45);border:1px solid rgba(255,255,255,.08);border-radius:9px;padding:8px;margin-bottom:7px}
    .cue.done{opacity:.5;border-color:var(--green)}
    .cue-top{display:flex;justify-content:space-between;align-items:center;margin-bottom:4px}
    .cue-time{background:var(--mango);color:#fff;font-size:10px;font-weight:900;padding:2px 7px;border-radius:5px}
    .cue-title{font-size:12px;font-weight:800;margin-left:6px}
    .cue-note{font-size:11px;color:var(--muted);margin-bottom:6px}
    .row{display:flex;gap:6px;align-items:center;flex-wrap:wrap;margin-bottom:7px}
    button{cursor:pointer;border-radius:7px;font-weight:800;font-size:11px;padding:6px 10px;border:1px solid var(--gold);background:var(--felt2);color:#fff}
    button.mango{background:var(--mango)}
    button.green{background:var(--green);color:#04130d}
    input[type=text],input[type=number]{background:#050a12;border:1px solid rgba(245,185,33,.35);color:#fff;padding:6px 8px;border-radius:7px;font-size:12px;flex:1;min-width:80px}
    input[type=range]{width:100%;accent-color:var(--mango)}
    .sw{display:flex;justify-content:space-between;align-items:center;padding:5px 0;border-bottom:1px solid rgba(255,255,255,.06);font-size:12px}
    .num-box{font-size:26px;font-weight:900;color:var(--gold);text-align:center;background:#050a12;border:1px solid var(--mango);border-radius:9px;padding:8px;margin:6px 0}
  </style></head><body>
  <div class="hdr">
    <div><h1>PITBOSS 27 · OFF-STREAM CONTROL PANEL</h1><div style="font-size:11px;color:var(--muted)">Private Streamer Deck · Live Synced to Main Floor</div></div>
    <div class="clock" id="cp-clock">--:--:--</div>
  </div>
  <div class="cp-grid">
    <div class="tile">
      <div class="tile-head"><h2>Stream Rundown & 1-Tap Prompts</h2><span style="font-size:10px;color:var(--green)">● LIVE SYNC</span></div>
      <div id="cp-rundown"></div>
    </div>
    <div>
      <div class="tile" style="margin-bottom:12px">
        <div class="tile-head"><h2>Steve & Eddie Giveaway / Number Pull</h2></div>
        <div class="num-box" id="cp-num-out">READY TO PULL</div>
        <div class="row">
          <input type="number" id="cp-max-num" value="100" min="2" max="10000">
          <button class="mango" onclick="pullNumber()">PULL NUMBER</button>
          <button class="green" onclick="pullRaffle()">DRAW RAFFLE TICKET</button>
        </div>
        <div class="row" style="margin-top:8px">
          <input type="text" id="cp-c1" value="SOLO1K"><button class="green" onclick="fireDrop('cp-c1',1000)">DROP $1K</button>
        </div>
        <div class="row">
          <input type="text" id="cp-c10" value="JUICY10K"><button class="mango" onclick="fireDrop('cp-c10',10000)">DROP $10K</button>
        </div>
        <div class="row">
          <input type="text" id="cp-c25" value="OBSIDIAN25K"><button class="mango" onclick="fireDrop('cp-c25',25000)">DROP $25K</button>
        </div>
      </div>
      <div class="tile" style="margin-bottom:12px">
        <div class="tile-head"><h2>House RTP & Volatility Dial</h2><span id="cp-rtp-lbl" style="font-size:11px;color:var(--green)">96.5%</span></div>
        <input type="range" id="cp-rtp-slider" min="92" max="98.5" step="0.5" value="96.5" oninput="slideRTP(this.value)">
        <div class="row" style="margin-top:8px">
          <button onclick="slideRTP(94.0)">94% HOUSE</button>
          <button class="mango" onclick="slideRTP(96.5)">96.5% STAKE</button>
          <button class="green" onclick="slideRTP(97.5)">97.5% JUICE</button>
        </div>
      </div>
      <div class="tile">
        <div class="tile-head"><h2>System Floor Switches</h2></div>
        <div id="cp-switches"></div>
      </div>
    </div>
  </div>`;
}
function buildPopoutScript(){
  return `<script>
  const KEY='${KEY}';
  const RUNDOWN=${JSON.stringify(RUNDOWN)};
  function getS(){try{return JSON.parse(localStorage.getItem(KEY))||{}}catch(e){return {}}}
  function setS(s){
    localStorage.setItem(KEY,JSON.stringify(s));
    if(window.opener&&!window.opener.closed&&window.opener.syncFromPopout)window.opener.syncFromPopout();
  }
  function postStream(sender,text,type='rain',badge='HOST'){
    const s=getS();
    s._popEvent={sender,text,type,badge,id:Date.now()+Math.random()};
    setS(s);
  }
  setInterval(()=>{document.getElementById('cp-clock').textContent=new Date().toLocaleTimeString()},1000);

  function renderRundown(){
    const wrap=document.getElementById('cp-rundown');
    wrap.innerHTML=RUNDOWN.map((c,i)=>\`
      <div class="cue" id="cue-\${i}">
        <div class="cue-top">
          <div><span class="cue-time">\${c.time}</span><span class="cue-title">\${c.title}</span></div>
          <button onclick="document.getElementById('cue-\${i}').classList.toggle('done')">✓</button>
        </div>
        <div class="cue-note">\${c.note}</div>
        <button class="mango" onclick="fireCue(\${i})">▶ FIRE PROMPT & ACTION</button>
      </div>
    \`).join('');
  }
  function fireCue(i){
    const c=RUNDOWN[i];
    document.getElementById('cue-'+i).classList.add('done');
    if(c.action==='rain1k')triggerRain(1000);
    if(c.action==='rain2500')triggerRain(2500);
    if(c.action==='drop1k')fireDrop('cp-c1',1000);
    if(c.action==='pull')pullNumber();
    postStream('PITBOSS 27',c.prompt,'rain','HOST');
  }
  function triggerRain(amt){
    const s=getS();const share=Math.round(amt/4);
    s.bal=(s.bal||0)+share;setS(s);
    postStream('MAKE IT RAIN','Solomitch27 dropped $'+amt.toLocaleString()+' Make It Rain (+$'+share.toLocaleString()+' floor share)!','rain','HOST');
  }
  function fireDrop(id,amt){
    const code=document.getElementById(id).value.trim().toUpperCase();
    if(!code)return;
    const s=getS();s.activeDrops=s.activeDrops||{};
    s.activeDrops[code]={amount:amt,claims:5,claimedBy:[]};setS(s);
    postStream('LIVE STREAM DROP','Solomitch27 armed code [ '+code+' ] for $'+amt.toLocaleString()+' (First 5 claims in The Cage)!','rain','HOST');
  }
  function pullNumber(){
    const max=Math.max(2,Number(document.getElementById('cp-max-num').value)||100);
    const box=document.getElementById('cp-num-out');
    let ticks=0;
    const iv=setInterval(()=>{
      box.textContent='#'+Math.floor(1+Math.random()*max);
      if(++ticks>14){
        clearInterval(iv);
        const win=Math.floor(1+Math.random()*max);
        box.textContent='WINNER: #'+win;
        postStream('NUMBER PULL','PitBoss 27 pulled winning number #'+win+' (out of 1–'+max+')!','rain','HOST');
      }
    },55);
  }
  function pullRaffle(){
    const s=getS();const tix=Math.max(1,Math.floor((s.xp||0)/1000));
    const winTix=Math.floor(1+Math.random()*tix);
    document.getElementById('cp-num-out').textContent='TICKET #'+winTix+' ('+s.user+')';
    s.bal=(s.bal||0)+2500;setS(s);
    postStream('WEEKLY RAFFLE','Winning Ticket #'+winTix+' drawn! '+s.user+' wins $2,500.00!','rain','HOST');
  }
  function slideRTP(val){
    const v=Number(val);
    const lbl=v>=97?v+'% JUICE MODE':(v<=94.5?v+'% HOUSE EATS':v+'% STANDARD STAKE');
    document.getElementById('cp-rtp-lbl').textContent=lbl;
    document.getElementById('cp-rtp-slider').value=v;
    const s=getS();s.rtp=v;s.rtpLabel=lbl;setS(s);
    postStream('PITBOSS 27','House RTP dial set to '+lbl+'.','sys','HOST');
  }
  function renderSw(){
    const s=getS();const sw=s.switches||{};
    const map={tabEnabled:'The Tab (Loan)',vaultEnabled:'Hotbox Vault',reloadsEnabled:'Daily Reloads',tippingEnabled:'Chat Tipping',rainEnabled:'Make It Rain',ambientFloor:'Ambient Floor'};
    document.getElementById('cp-switches').innerHTML=Object.keys(map).map(k=>\`
      <div class="sw"><span>\${map[k]}</span><button class="\${sw[k]?'green':''}" onclick="togSw('\${k}')">\${sw[k]?'ON':'OFF'}</button></div>
    \`).join('');
  }
  function togSw(k){const s=getS();s.switches[k]=!s.switches[k];setS(s);renderSw();}
  renderRundown();renderSw();
  <\/script></body></html>`;
}
window.syncFromPopout = function(){
  if(typeof loadState === 'function' && typeof syncUI === 'function'){
    state = loadState();
    syncUI();
    if(state._popEvent && state._popEvent.id !== window.__lastPopId){
      window.__lastPopId = state._popEvent.id;
      if(typeof addChat === 'function'){
        addChat(state._popEvent.sender, state._popEvent.text, state._popEvent.type, state._popEvent.badge);
      }
    }
  }
};

window.addEventListener('storage', e => {
  if(e.key === KEY) window.syncFromPopout();
});
window.openPopoutControlPanel = function(){
  let wrap = document.getElementById('pb27-mobile-deck');
  if(!wrap){
    wrap = document.createElement('div');
    wrap.id = 'pb27-mobile-deck';
    wrap.style.cssText = 'position:fixed;inset:0;z-index:99999;background:#08101c;display:flex;flex-direction:column;';
    wrap.innerHTML = `
      <div style="display:flex;justify-content:space-between;align-items:center;padding:10px 14px;background:#0f2424;border-bottom:1.5px solid #f5b921;">
        <span style="color:#f5b921;font-weight:800;font-size:13px;letter-spacing:0.6px;">PITBOSS 27 • MOBILE STREAM DECK</span>
        <button id="pb27-close-deck" style="background:#ff5e14;color:#fff;border:none;border-radius:7px;padding:6px 12px;font-weight:800;cursor:pointer;">CLOSE ✕</button>
      </div>
      <iframe id="pb27-deck-frame" style="flex:1;width:100%;border:none;background:#08101c;"></iframe>
    `;
    document.body.appendChild(wrap);
    document.getElementById('pb27-close-deck').onclick = () => { wrap.style.display = 'none'; };
    const frame = document.getElementById('pb27-deck-frame');
    frame.contentWindow.document.open();
    frame.contentWindow.document.write(buildPopoutHTML() + buildPopoutScript());
    frame.contentWindow.document.close();
  }
  wrap.style.display = 'flex';
};

// Upgrade PITBOSS 27 button to launch the Off-Stream Pop-Out Control Panel after PIN 42027
const origHostAuth = window.openHostAuth;
window.openHostAuth = function(){
  if(typeof state !== 'undefined' && state.isHost){
    window.openPopoutControlPanel();
    return;
  }
  const pin = prompt('Enter PitBoss 27 Host PIN:');
  if(pin === PIN){
    if(typeof state !== 'undefined'){ state.isHost = true; saveState(); }
    window.openPopoutControlPanel();
  } else if(pin !== null){
        alert('Invalid Host PIN.');
  }
};
document.querySelectorAll('button').forEach(b => { if(b.textContent.includes('PITBOSS 27')) b.onclick = () => window.openHostAuth(); });
})();
