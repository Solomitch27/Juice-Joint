(() => {
    const BUBBLE_ID = '6c8f14189280f0bfb1f1328714061819';
  const CDN = 'https://' + BUBBLE_ID + '.cdn.bubble.io/';
  const ASSETS = {
    snowball: {
      frame: CDN + 'f1797606336950x884712849740367400/Snowball%20Blitz_%20Enchanted%20Ice%20Slot%20Frame.png',
      sheet: CDN + 'f1797606319652x332116905827546050/Neon%20Winter%20Slot%20Symbol%20Showcase.png'
    },
    biohazard: {
      frame: CDN + 'f1797098366371x490903635163396400/1000021727.png',
      sheet: CDN + 'f1797095793774x599415486737968500/Neon%20Toxic%20Horror%20Slot%20Icon%20Set.png'
    },
    heist: {
      sheet: CDN + 'f1797228038817x163413420356053000/Neon%20Christmas%20Heist%20Slot%20Icons.png'
    }
  };

  const style = document.createElement('style');
  style.textContent = `
    #slot-grid.cab-snowball, #slot-grid.cab-biohazard, #slot-grid.cab-heist { display:grid !important; width:100%; box-sizing:border-box; }
    #slot-grid.cab-snowball { background:url('${ASSETS.snowball.frame}') center/100% 100% no-repeat!important; padding:15% 19% 11% 19%!important; border-radius:14px; min-height:260px; grid-template-columns:repeat(5,1fr)!important; gap:4px!important; }
    #slot-grid.cab-biohazard { background:url('${ASSETS.biohazard.frame}') center/100% 100% no-repeat!important; padding:17% 19% 11% 11%!important; border-radius:14px; min-height:270px; grid-template-columns:repeat(6,1fr)!important; gap:3px!important; position:relative; }
    #bio-top-mult { position:absolute; top:4.5%; left:45.5%; transform:translateX(-50%); color:#a8ff00; font-weight:900; font-size:16px; text-shadow:0 0 8px #000; pointer-events:none; z-index:5; }
    #slot-grid.cab-heist { background:radial-gradient(circle,#0e241b,#07130e)!important; border:2.5px solid #f5b921!important; padding:10px!important; border-radius:14px; min-height:240px; grid-template-columns:repeat(5,1fr)!important; gap:6px!important; }
    #slot-grid .cell { background:rgba(8,16,28,.78)!important; border:1px solid rgba(255,255,255,.12)!important; border-radius:8px; aspect-ratio:1/1; display:flex; align-items:center; justify-content:center; position:relative; overflow:hidden; }
    #slot-grid .cell.win { border-color:#f5b921!important; box-shadow:0 0 12px #f5b921; transform:scale(1.04); }
    .sym-sprite { width:92%; height:92%; background-repeat:no-repeat; border-radius:6px; }
    .spot-tag { position:absolute; bottom:2px; right:3px; background:#ff5e14; color:#fff; font-size:10px; font-weight:900; padding:1px 4px; border-radius:4px; z-index:3; }
  `;
  document.head.appendChild(style);

  document.head.appendChild(style);

  const s4 = (u, c, r) => `<div class="sym-sprite" style="background-image:url('${u}');background-size:400% 400%;background-position:${(c*33.333).toFixed(2)}% ${(r*33.333).toFixed(2)}%;"></div>`;
  const sH = (x, y, sx = 300) => `<div class="sym-sprite" style="background-image:url('${ASSETS.heist.sheet}');background-size:${sx}% 400%;background-position:${x}% ${y}%;"></div>`;
  const SNOW_SYMS = [
    ['STAR',1,0,0],['ORN',1.2,1,0],['CONE',1.4,2,0],['COOK',1.6,3,0],
    ['MITT',2,0,1],['COCO',2.4,1,1],['BELL',3,2,1],['LANT',3.5,3,1],
    ['FOX',5,0,2],['OWL',6.5,1,2],['WOLF',8.5,2,2],['CRWN',12,3,2],
    ['BALL',0,0,3],['WILD',0,1,3],['SCAT',0,2,3],['MYST',0,3,3]
  ].map(([id,mult,c,r]) => ({ id, mult, html: s4(ASSETS.snowball.sheet, c, r) }));

  const BIO_SYMS = [
    ['SIGN',.8,0,0],['EYE',1,1,0],['TUBE',1.2,2,0],['SKUL',1.5,3,0],
    ['BARL',2,0,1],['MASK',2.5,1,1],['CORE',3.2,2,1],['POTN',4,3,1],
    ['DNA',5.5,0,2],['BRN',7.5,1,2],['SYR',10,2,2],['RAT',15,3,2],
    ['WILD',0,0,3],['SCAT',0,1,3],['ORB',0,2,3],['DOOR',20,3,3]
  ].map(([id,mult,c,r]) => ({ id, mult, html: s4(ASSETS.biohazard.sheet, c, r) }));

  const HEIST_SYMS = [
    { id:'BLUE', mult:1.2, html:sH(0,66.6) }, { id:'KEYS', mult:1.5, html:sH(100,66.6) },
    { id:'LIST', mult:1.8, html:sH(15,100,230) }, { id:'SLEI', mult:2.5, html:sH(100,33.3) },
    { id:'DEER', mult:3.5, html:sH(50,33.3) }, { id:'SAFE', mult:5.0, html:sH(50,66.6) },
    { id:'BAG',  mult:8.0, html:sH(100,0) },   { id:'ELF',  mult:0,   html:sH(0,33.3) },
    { id:'WILD', mult:0,   html:sH(0,0) },      { id:'SCAT', mult:0,   html:sH(50,0) },
    { id:'BOMB', mult:0,   html:sH(85,100,230) }
  ];
  if (typeof state !== 'undefined' && Array.isArray(state.games)) {
    [
      { id:'biohazard', name:'Bio Hazard 1000', tag:'SCATTER TUMBLE', desc:'6x5 toxic cascade. 8+ anywhere pays & purple orbs stack up to 1000x.', enabled:true },
      { id:'heist', name:'Christmas Heist', tag:'EXPANDING WILDS', desc:'5x3 vault job with expanding Santa Wilds, Hacker Elves & Dynamite.', enabled:true }
    ].forEach(g => { if (!state.games.some(x => x.id === g.id)) state.games.push(g); });
    if (typeof renderGames === 'function') renderGames();
  }

  const getMode = () => (slot.name||'').toLowerCase().includes('bio') ? 'biohazard' : (slot.name||'').toLowerCase().includes('heist') ? 'heist' : 'snowball';

  const origLaunch = window.launchGame;
  window.launchGame = function(id) {
    if (typeof origLaunch === 'function') origLaunch(id);
    const m = getMode(), grid = document.getElementById('slot-grid'), msg = document.getElementById('slot-msg');
    slot.spots = {};
    grid.className = 'slot-grid cab-' + m;
    const cnt = m === 'biohazard' ? 30 : (m === 'heist' ? 15 : 20);
    const pool = m === 'biohazard' ? BIO_SYMS : (m === 'heist' ? HEIST_SYMS : SNOW_SYMS);
    grid.innerHTML = (m === 'biohazard' ? '<div id="bio-top-mult">x1</div>' : '') +
      Array.from({ length: cnt }, (_, i) => `<div class="cell" id="sc-${i}">${pool[i % pool.length].html}</div>`).join('');
    if (msg) msg.textContent = m === 'biohazard' ? '8+ ANYWHERE PAYS • PURPLE ORBS STACK METER' : m === 'heist' ? 'EXPANDING SANTA WILDS • ELF UPGRADES • DYNAMITE' : 'SPOT MULTIPLIERS STACK 2x -> 128x';
  };
  window.spinSlot = function(isBonus = false) {
    if (slot.busy) return;
    const m = getMode(), stake = isBonus ? 0 : (slot.ante ? slot.bet * 1.25 : slot.bet);
    if (state.bal < stake) return alert('Insufficient Active Roll — visit The Cage.');
    slot.busy = true; state.bal -= stake; state.net -= stake; state.xp += stake;
    state.rakeback += stake * 0.03 * getVip(state.xp).rate;

    const bias = state.rtp >= 97 ? 1.15 : (state.rtp <= 94.5 ? 0.85 : 1.0);
    const grid = document.getElementById('slot-grid');
    grid.className = 'slot-grid cab-' + m;
    let win = 0, total = 20, cells = [], winIdx = new Set(), badge = '';

    if (m === 'biohazard') {
      total = 30;
      const orbs = [2,3,5,8,10,15,25,50,100,250,500]; let orbSum = 0;
      for (let i = 0; i < 30; i++) {
        if (Math.random() < (isBonus ? .14 : .06) * bias) { const v = orbs[Math.floor(Math.random() * (isBonus ? 11 : 6))]; orbSum += v; cells.push({ ...BIO_SYMS[14], orb: v }); }
        else cells.push(BIO_SYMS[Math.floor(Math.random() * 12)]);
      }
      const cnts = {};
      cells.forEach((c, i) => { if (!c.orb) (cnts[c.id] = cnts[c.id] || []).push(i); });
      let base = 0;
      Object.keys(cnts).forEach(k => { if (cnts[k].length >= 8) { base += slot.bet * BIO_SYMS.find(s => s.id === k).mult * (cnts[k].length - 6) * .45 * bias; cnts[k].forEach(i => winIdx.add(i)); } });
      const mult = base > 0 && orbSum > 0 ? orbSum : 1;
      win = base * mult; badge = 'x' + mult;
    } else if (m === 'heist') {
      total = 15;
      for (let i = 0; i < 15; i++) {
        const r = Math.random();
        cells.push(r < (isBonus ? .12 : .05) * bias ? HEIST_SYMS[8] : r < .11 * bias ? HEIST_SYMS[7] : r < .16 * bias ? HEIST_SYMS[10] : HEIST_SYMS[Math.floor(Math.random() * 7)]);
      }
      for (let c = 0; c < 5; c++) if ([0,1,2].some(r => cells[r*5+c].id === 'WILD')) [0,1,2].forEach(r => cells[r*5+c] = { ...HEIST_SYMS[8], exp: 1 });
      if (cells.some(c => c.id === 'ELF')) cells = cells.map(c => (c.id === 'BLUE' || c.id === 'KEYS') ? HEIST_SYMS[6] : c);
      const bMult = 1 + cells.filter(c => c.id === 'BOMB').length * 2;
      HEIST_SYMS.slice(0, 7).forEach(sym => {
        let reels = 0, ways = 1, hit = [];
        for (let c = 0; c < 5; c++) { let cnt = 0; for (let r = 0; r < 3; r++) { const i = r*5+c; if (cells[i].id === sym.id || cells[i].id === 'WILD') { cnt++; hit.push(i); } } if (!cnt) break; reels++; ways *= cnt; }
        if (reels >= 3) { win += slot.bet * sym.mult * (reels - 2) * ways * .4 * bMult * bias; hit.forEach(i => winIdx.add(i)); }
      });
    } else {
      const mSym = SNOW_SYMS[Math.floor(Math.random() * 12)];
      for (let i = 0; i < 20; i++) { const r = Math.random(); cells.push(r < .06 ? SNOW_SYMS[12] : r < .13 ? mSym : SNOW_SYMS[Math.floor(Math.random() * 12)]); }
      cells.forEach((c, i) => { if (c.id === 'BALL') slot.spots[i] = Math.min(128, (slot.spots[i] || 1) * 2); });
      SNOW_SYMS.slice(0, 12).forEach(sym => {
        let reels = 0, ways = 1, sSum = 0, hit = [];
        for (let c = 0; c < 5; c++) { let cnt = 0; for (let r = 0; r < 4; r++) { const i = r*5+c; if (cells[i].id === sym.id) { cnt++; hit.push(i); sSum += (slot.spots[i] || 0); } } if (!cnt) break; reels++; ways *= cnt; }
        if (reels >= 3) { win += slot.bet * sym.mult * (reels - 2) * ways * .35 * (sSum || 1) * bias; hit.forEach(i => { winIdx.add(i); slot.spots[i] = Math.min(128, (slot.spots[i] || 1) * 2); }); }
      });
    }

    const cols = m === 'biohazard' ? 6 : 5, rows = total / cols;
    grid.innerHTML = (m === 'biohazard' ? `<div id="bio-top-mult">${badge || 'x1'}</div>` : '') + Array.from({ length: total }, (_, i) => `<div class="cell" id="sc-${i}"></div>`).join('');
    for (let col = 0; col < cols; col++) {
      setTimeout(() => {
        for (let row = 0; row < rows; row++) {
          const i = row * cols + col, el = document.getElementById('sc-' + i), c = cells[i];
          if (!el) continue;
          const tag = (m === 'snowball' && slot.spots[i]) ? `<span class="spot-tag">${slot.spots[i]}x</span>` : c.orb ? `<span class="spot-tag">${c.orb}x</span>` : c.exp ? `<span class="spot-tag">WILD</span>` : '';
          el.className = 'cell drop' + (winIdx.has(i) ? ' win' : '');
          el.innerHTML = tag + c.html;
        }
        if (col === cols - 1) {
          win = Math.round(win * 100) / 100;
          if (win > 0) {
            if (state.tab > 0) { const g = Math.min(state.tab, Math.round(win * .3 * 100) / 100); state.tab -= g; win -= g; document.getElementById('slot-msg').textContent = `HIT! (${fmt(g)} GARNISHED TO TAB)`; }
            else document.getElementById('slot-msg').textContent = `HIT ${fmt(win)}!`;
            state.bal += win; state.net += win;
            const mx = (win / slot.bet).toFixed(1);
            if (win >= slot.bet * 20) {
              const t = document.getElementById('ticker');
              if (t) t.innerHTML = `<div class="tick-item"><b>${state.user}</b> hit <span>${mx}x (${fmt(win)})</span> on ${slot.name}</div>`;
              if (win >= slot.bet * 100 && state.isHost) copilotSay(`${mx}x hit (${fmt(win)}) landed on ${slot.name}!`);
            }
          } else document.getElementById('slot-msg').textContent = 'READY ON THE FELT';
          document.getElementById('slot-win').textContent = fmt(win);
          slot.busy = false; saveState(); syncUI();
        }
      }, col * 85);
    }
  };
})();
