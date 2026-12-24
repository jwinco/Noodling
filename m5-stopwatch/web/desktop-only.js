// Installing needs Web Serial: Chrome or Edge on a computer. On a phone, a
// tablet, Safari or Firefox the install buttons can't work, so this puts a
// big notice at the top instead of them (update 49, after the owner looked
// from their phone and saw no buttons).
//
// The page holds <div id="desktoponly" data-phone="..." data-guide="...">,
// the links to its own phone remote and guide.
(function () {
  if ('serial' in navigator) return;  // Chrome or Edge on a computer: install as usual
  const box = document.getElementById('desktoponly');
  if (!box) return;
  const phone = box.dataset.phone || '../phone/';
  const guide = box.dataset.guide || '../guide/Party-Puck-Guide.pdf';
  // Update 68: the Party Puck's pages say Puck; TAP's say watch.
  const puck = location.pathname.includes('/tap/') ? 'watch' : 'Puck';
  box.hidden = false;
  box.style.cssText = 'border:2px solid #ffb02e;border-radius:14px;padding:12px 16px;margin:14px 0;background:#1c1608';
  box.innerHTML =
    '<h2 style="color:#ffb02e;margin:0 0 6px">Install from a computer</h2>' +
    '<p>Phones and tablets can\'t install anything on the ' + puck + '. Open this page on a <b>computer</b> in ' +
    '<b>Chrome or Edge</b>, with the ' + puck + ' plugged in by USB-C.</p>' +
    '<p><button id="sendlink" style="font:inherit;font-weight:700;border:0;border-radius:12px;padding:12px 18px;' +
    'background:#ffb02e;color:#000">' + (navigator.share ? 'Send this link to yourself' : 'Copy this link') +
    '</button> <span id="sentnote" class="note"></span></p>' +
    '<p style="margin-bottom:4px">On your phone you can still use:</p>' +
    '<ul style="margin-top:0"><li><a href="' + phone + '">The phone remote</a> (once the ' + puck + ' is installed)</li>' +
    '<li><a href="' + guide + '">The guide (PDF)</a></li></ul>';
  document.getElementById('sendlink').addEventListener('click', async () => {
    const note = document.getElementById('sentnote');
    try {
      if (navigator.share) {
        await navigator.share({ title: document.title, url: location.href });
      } else {
        await navigator.clipboard.writeText(location.href);
        note.textContent = 'Copied.';
      }
    } catch (e) {
      note.textContent = location.href;  // shown, to copy by hand
    }
  });
  // The install buttons would only say "This browser can't do it": hide them.
  document.querySelectorAll('esp-web-install-button').forEach((b) => { b.style.display = 'none'; });
})();
