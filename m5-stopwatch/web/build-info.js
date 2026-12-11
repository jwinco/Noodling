// Fills a page's build box (update 45): when this firmware was built, which
// update it is, a link to the latest guide, and the last few updates. The
// website's build (.github/workflows/m5-stopwatch.yml) writes
// build-info.json next to this file each time it publishes.
(function () {
  const box = document.getElementById('buildinfo');
  if (!box) return;
  const root = box.dataset.root || '../';
  // data-plain (the TAP page, update 48): just this version and its own
  // guide, no Party Puck change list. data-guide names the guide's PDF in
  // guide/ (update 49: TAP-Guide.pdf on the TAP page).
  const plain = 'plain' in box.dataset;
  const pdf = box.dataset.guide || 'Party-Puck-Guide.pdf';
  const guide = `<a href="${root}guide/${pdf}">the guide (PDF)</a>`;
  const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));
  fetch(`${root}build-info.json`, { cache: 'no-store' })
    .then((r) => (r.ok ? r.json() : Promise.reject()))
    .then((info) => {
      const when = new Date(info.built);
      const local = when.toLocaleString(undefined, { dateStyle: 'medium', timeStyle: 'short' });
      const items = (info.history || [])
        .map((h) => `<li><b>Update ${esc(h.update)}</b> (${esc(h.date)}): ${esc(h.title)}</li>`)
        .join('');
      const line = `<p><b>Update ${esc(info.update)}</b>, built ${esc(local)} (your time), version ${esc(info.commit)}.</p>`;
      if (plain) {
        box.innerHTML = line + `<p>Everything is explained in ${guide}, always the latest.</p>`;
        return;
      }
      box.innerHTML =
        line +
        `<p>Everything is explained in ${guide}, always the latest. ` +
        `<a href="https://github.com/jwinco/Noodling/blob/main/m5-stopwatch/CHANGELOG.md">Full change history</a> · ` +
        `<a href="https://github.com/jwinco/Noodling/tree/main/m5-stopwatch/guide-history">older guides</a></p>` +
        (items ? `<p>Recent updates:</p><ul>${items}</ul>` : '');
    })
    .catch(() => {
      if (plain) {
        box.innerHTML = `<p>Everything is explained in ${guide}. Build details show here once the site is published.</p>`;
        return;
      }
      box.innerHTML = `<p>Everything is explained in ${guide}. Build details show here once the site is published.</p>`;
    });
})();
