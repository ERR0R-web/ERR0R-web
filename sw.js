// Réseau d'abord, cache en secours pour le mode hors ligne.
const CACHE = "camo-cw-v1";
const FILES = ["./", "index.html", "style.css", "data.js", "app.js", "manifest.webmanifest", "icon.svg"];

self.addEventListener("install", e => e.waitUntil(caches.open(CACHE).then(c => c.addAll(FILES))));
self.addEventListener("fetch", e => {
  if (e.request.method !== "GET") return;
  e.respondWith(
    fetch(e.request).then(res => {
      if (res.ok) { const copy = res.clone(); caches.open(CACHE).then(c => c.put(e.request, copy)); }
      return res;
    }).catch(() => caches.match(e.request))
  );
});
