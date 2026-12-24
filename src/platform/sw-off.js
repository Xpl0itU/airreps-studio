/* Published instead of sw.js when the offline copy is switched off (offlineSwitch.ts). */
self.addEventListener("install", () => self.skipWaiting());
self.addEventListener("activate", (event) => event.waitUntil(leave()));

async function leave() {
  for (const name of await caches.keys()) if (name.startsWith("__PREFIX__")) await caches.delete(name);
  await self.registration.unregister();
}
