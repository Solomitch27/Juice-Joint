(() => {
  const chatInp = document.getElementById('ui-chat-inp');
  if (!chatInp || document.getElementById('mjj-sync-card')) return;

  const style = document.createElement('style');
  style.textContent = `
    #mjj-sync-card { background:linear-gradient(180deg,#0f2424 0%,#08101c 100%); border:1px solid rgba(245,185,33,.45); border-radius:10px; padding:8px 10px; margin-bottom:8px; }
    .mjj-sync-top { display:flex; justify-content:space-between; align-items:center; margin-bottom:6px; font-size:10px; font-weight:800; letter-spacing:.8px; color:#f5b921; }
    #mjj-sync-status { color:#2ec4b6; font-weight:700; }
    .mjj-sync-row { display:flex; gap:6px; align-items:center; }
    #mjj-tag-inp { flex:1.4; min-width:0; background:#060c14; border:1px solid #264653; color:#fff; padding:7px 9px; border-radius:7px; font-size:12px; font-weight:700; }
    #mjj-pin-inp { flex:.7; min-width:0; text-align:center; letter-spacing:2px; background:#060c14; border:1px solid #264653; color:#f5b921; padding:7px 6px; border-radius:7px; font-size:12px; font-weight:800; }
    #mjj-tag-inp:focus, #mjj-pin-inp:focus { outline:none; border-color:#f5b921; }
    #mjj-sync-btn { background:#ff5e14; color:#fff; border:none; padding:7px 11px; border-radius:7px; font-size:11px; font-weight:900; letter-spacing:.5px; cursor:pointer; white-space:nowrap; }
  `;
  document.head.appendChild(style);

  const savedPin = localStorage.getItem('mjj_user_pin') || '';
  const card = document.createElement('div');
  card.id = 'mjj-sync-card';
  card.innerHTML = `
    <div class="mjj-sync-top">
      <span>PLAYER PASS • CROSS-DEVICE SYNC</span>
      <span id="mjj-sync-status">${savedPin ? '● PIN ACTIVE' : '○ GUEST'}</span>
    </div>
    <div class="mjj-sync-row">
      <input id="mjj-tag-inp" type="text" maxlength="16" placeholder="Gamer Tag" value="${(typeof state !== 'undefined' && state.user) ? state.user : ''}">
      <input id="mjj-pin-inp" type="password" inputmode="numeric" maxlength="4" placeholder="PIN" value="${savedPin}">
      <button id="mjj-sync-btn" type="button">SYNC</button>
    </div>
  `;
  chatInp.parentElement.parentElement.insertBefore(card, chatInp.parentElement);
  const getFbBase = () => (typeof state !== 'undefined' && state.firebaseUrl) ? state.firebaseUrl.replace(/\/+$/, '') : '';

  async function pushProfileToCloud() {
    const base = getFbBase(), pin = localStorage.getItem('mjj_user_pin');
    if (!base || !pin || typeof state === 'undefined' || !state.user) return;
    const key = state.user.toLowerCase();
    try {
      await fetch(`${base}/players/${key}.json`, {
        method: 'PUT',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
          user: state.user, pin, bal: state.bal, vault: state.vault || 0,
          tab: state.tab || 0, xp: state.xp || 0, net: state.net || 0, updated: Date.now()
        })
      });
    } catch (e) {}
  }

  // Hook into saveState() so every spin/win syncs automatically
  if (typeof window.saveState === 'function') {
    const origSave = window.saveState;
    window.saveState = function() {
      origSave();
      pushProfileToCloud();
    };
  }

  document.getElementById('mjj-sync-btn').onclick = async () => {
    const tag = document.getElementById('mjj-tag-inp').value.trim().replace(/[^a-zA-Z0-9_]/g, '');
    const pin = document.getElementById('mjj-pin-inp').value.trim();
    const status = document.getElementById('mjj-sync-status');

    if (tag.length < 2) return alert('Enter a Gamer Tag (at least 2 letters/numbers).');
    if (!/^\d{4}$/.test(pin)) return alert('Enter a 4-digit numeric PIN (e.g. 1234).');
    if (/pitboss|solomitch|host/i.test(tag) && (!state || !state.isHost)) {
      return alert('That handle is reserved for the Host.');
    }

    const base = getFbBase();
    status.textContent = 'SYNCING...';

    if (base) {
      try {
        const res = await fetch(`${base}/players/${tag.toLowerCase()}.json`);
        const cloud = await res.json();
        if (cloud && cloud.pin) {
          if (cloud.pin !== pin) {
            status.textContent = '✕ WRONG PIN';
            return alert('That Gamer Tag is locked with a different 4-digit PIN.');
          }
          // Load cloud bankroll onto this device
          state.user = cloud.user || tag;
          state.bal = Number(cloud.bal ?? state.bal);
          state.vault = Number(cloud.vault ?? 0);
          state.tab = Number(cloud.tab ?? 0);
          state.xp = Number(cloud.xp ?? 0);
          state.net = Number(cloud.net ?? 0);
          status.textContent = '● LOADED';
          if (typeof addChat === 'function') addChat('PITBOSS 27', `${state.user} synced their roll from another device.`, 'sys', 'HOST');
        } else {
          // Claim new Gamer Tag + PIN in cloud
          state.user = tag;
          localStorage.setItem('mjj_user_pin', pin);
          await pushProfileToCloud();
          status.textContent = '● CLOUD SAVED';
          if (typeof addChat === 'function') addChat('PITBOSS 27', `${state.user} registered a Player Pass on the floor.`, 'sys', 'HOST');
        }
      } catch (e) {
        state.user = tag;
        status.textContent = '● SAVED LOCAL';
      }
    } else {
      state.user = tag;
      status.textContent = '● LOCAL TAG SET';
      if (typeof addChat === 'function') addChat('PITBOSS 27', `${state.user} joined the lounge floor.`, 'sys', 'HOST');
    }

    localStorage.setItem('mjj_user_pin', pin);
    if (typeof saveState === 'function') saveState();
    if (typeof syncUI === 'function') syncUI();
  };
})();
