(() => {
  const wireVipCard = () => {
    document.querySelectorAll('div').forEach(el => {
      if (el.dataset.vipWired) return;
      if (el.textContent.includes('RAKEBACK') && el.textContent.includes('XP') && el.children.length > 0 && el.offsetHeight < 140) {
        el.dataset.vipWired = '1';
        el.style.cursor = 'pointer';
        el.onclick = () => {
          if (typeof openModal === 'function') openModal('cage-modal', 'vip');
          setTimeout(() => {
            document.querySelectorAll('#cage-modal button').forEach(b => {
              if (b.textContent.includes('VIP')) b.click();
            });
          }, 50);
        };
      }
    });
  };
  wireVipCard();
  setInterval(wireVipCard, 1500);
})();
