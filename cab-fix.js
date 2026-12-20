(() => {
  const BUBBLE_ID = '6c8f14189280f0bfb1f1328714061819';
  const HEIST_URL = 'https://' + BUBBLE_ID + '.cdn.bubble.io/f1797228038817x163413420356053000/Neon%20Christmas%20Heist%20Slot%20Icons.png';

  const fixHeistArt = () => {
    document.querySelectorAll('#slot-grid.cab-heist .sym-sprite').forEach(el => {
      el.style.backgroundImage = `url('${HEIST_URL}')`;
    });
  };

  const getCustomCab = () => {
    const n = (typeof slot !== 'undefined' && slot.name ? slot.name : '').toLowerCase();
    if (n.includes('bio')) return 'biohazard';
    if (n.includes('heist')) return 'heist';
    if (n.includes('snow')) return 'snowball';
    return null;
  };

  const prevLaunch = window.launchGame;
  window.launchGame = function(id) {
    if (typeof prevLaunch === 'function') prevLaunch(id);
    const cab = getCustomCab(), grid = document.getElementById('slot-grid'), msg = document.getElementById('slot-msg');
    if (!cab && grid) {
      grid.className = 'slot-grid';
      if (typeof SYMS !== 'undefined') {
        grid.innerHTML = Array.from({ length: 20 }, (_, i) => `<div class="cell"><span>${SYMS[i % 6].label}</span></div>`).join('');
      }
      if (msg) msg.textContent = 'READY ON THE FELT';
    } else if (cab === 'heist') {
      fixHeistArt();
    }
  };

  const prevSpin = window.spinSlot;
  window.spinSlot = function(isBonus = false) {
    const cab = getCustomCab();
    if (!cab) {
      if (slot.busy) return;
      const stake = isBonus ? 0 : (slot.ante ? slot.bet * 1.25 : slot.bet);
      if (state.bal < stake) return alert('Insufficient Active Roll — visit The Cage.');
      slot.busy = true; state.bal -= stake; state.net -= stake; state.xp += stake;
      const win = Math.random() < 0.38 ? Math.round(slot.bet * (1 + Math.random() * 6) * 100) / 100 : 0;
      const grid = document.getElementById('slot-grid');
      if (grid && typeof SYMS !== 'undefined') {
        grid.className = 'slot-grid';
        grid.innerHTML = Array.from({ length: 20 }, (_, i) => `<div class="cell ${win > 0 && i < 6 ? 'win' : ''}"><span>${SYMS[Math.floor(Math.random() * 6)].label}</span></div>`).join('');
      }
      state.bal += win; state.net += win;
      document.getElementById('slot-win').textContent = fmt(win);
      document.getElementById('slot-msg').textContent = win > 0 ? `HIT ${fmt(win)}!` : 'READY ON THE FELT';
      slot.busy = false; saveState(); syncUI();
      return;
    }
    if (typeof prevSpin === 'function') prevSpin(isBonus);
    if (cab === 'heist') {
      [0, 90, 180, 270, 360].forEach(ms => setTimeout(fixHeistArt, ms));
    }
  };
})();
</script>
<script src="control-panel.js"></script>
<script src="slot-skins.js?v=3"></script>
<script src="cab-fix.js"></script>
<script src="gamer-sync.js"></script>
<script>
  syncUI();
  addChat('PITBOSS 27', "Welcome to Myitchell's Juice Joint. Fresh $10,000.00 roll loaded. Host PIN active.", 'sys', 'HOST');
</script>
</body>
</html>
