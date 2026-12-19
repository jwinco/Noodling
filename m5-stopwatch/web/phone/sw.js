// Keeps the phone remote on the phone, so it opens with no signal.
// With signal it fetches the newest page (and keeps a copy); without, or when
// the network takes too long, it answers from the copy.
const CACHE = 'totem-remote';
const FILES = ['./', './index.html', './manifest.webmanifest', './icon-192.png', './icon-512.png', './dj-shows.jpg'];

self.addEventListener('install', (e) => {
  e.waitUntil(caches.open(CACHE).then((c) => c.addAll(FILES)).then(() => self.skipWaiting()));
});

self.addEventListener('activate', (e) => e.waitUntil(self.clients.claim()));

self.addEventListener('fetch', (e) => {
  const url = new URL(e.request.url);
  if (e.request.method !== 'GET' || url.origin !== location.origin) return;  // flight look-ups go straight out
  e.respondWith((async () => {
    const cache = await caches.open(CACHE);
    const fromNetwork = fetch(e.request).then((r) => {
      if (r.ok) cache.put(e.request, r.clone());
      return r;
    });
    const slow = new Promise((resolve) => setTimeout(resolve, 3000));
    try {
      const r = await Promise.race([fromNetwork, slow]);
      if (r) return r;
    } catch (err) { /* no signal */ }
    const kept = await cache.match(e.request, { ignoreSearch: true });
    return kept || fromNetwork;
  })());
});
