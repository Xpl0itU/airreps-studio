export const OFFLINE_EN = {
  // In index.html, before the app runs. `src/platform/build.ts` puts every language in.
  "boot.starting": "Studio is starting",
  "boot.slowTitle": "This takes longer than usual",
  "boot.slowBody": "Studio is still loading. Your internet connection may be slow.",
  "boot.failedTitle": "Studio could not start",
  "boot.failedBody":
    "A part of the page did not arrive. Check your internet connection, then try again. Nothing was sent to your earbuds.",
  "boot.oldTitle": "This browser is too old for Studio",
  "boot.oldBody": "Update your browser, or open this page in the current version of Chrome or Edge.",
  "boot.countdown": "Studio tries again by itself in {s} s.",
  "boot.retry": "Try again",
  "boot.copy": "Copy details",
  "boot.copied": "Copied",
  // Offline copy and updates
  "offline.title": "You are offline",
  "offline.savedTitle": "You are offline and using the saved copy, version {version}",
  "offline.noAnswerTitle": "Studio’s server did not answer. This is the saved copy, version {version}",
  "offline.body": "Settings and sounds keep working. Firmware downloads and problem reports need internet.",
  "offline.updateReady": "A new version of Studio is ready",
  "offline.updateReload": "Reload",
  "offline.install": "Install Studio",
  "offline.resetTitle": "Studio was reset",
  "offline.resetBody": "The saved copy of the page was removed. Your sounds and settings are still here.",
} as const;
