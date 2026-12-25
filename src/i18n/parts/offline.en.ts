export const OFFLINE_EN = {
  // In index.html, for when the app does not run. `src/platform/build.ts` puts every language in.
  "boot.starting": "Studio is starting",
  "boot.slowTitle": "This takes longer than usual",
  "boot.slowBody": "Studio is still loading. Your internet connection may be slow.",
  "boot.failedTitle": "Studio could not start",
  "boot.failedBody":
    "A part of the page did not arrive. Check your internet connection, then try again. Nothing was sent to your earbuds.",
  "boot.crashedTitle": "Studio stopped working",
  "boot.crashedBody":
    "This is a fault in the page, not in your earbuds. Try again. If your earbuds do not connect after that, close the browser completely and open it again.",
  "boot.oldTitle": "This browser is too old for Studio",
  "boot.oldBody": "Update your browser, or open this page in the current version of Chrome or Edge.",
  "boot.noAnswer": "There is no answer from Studio’s server yet.",
  "boot.countdown": "Studio tries again by itself in {s} s.",
  "boot.retry": "Try again",
  "boot.copy": "Copy details",
  "boot.copied": "Copied",
  // When a part of the page fails (more of these in ../en.ts)
  "crash.slowBody":
    "There is no answer from Studio’s server yet. This part opens by itself as soon as it arrives. You can also try again.",
  "crash.dialogBody": "This is a fault in the page, not in your earbuds. Try again. The rest of Studio keeps working.",
  // While the code of a dialog or a section is on its way
  "offline.dialogLoading": "Loading",
  "offline.sectionLoading": "Loading this section",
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
  "offline.resetFailedTitle": "Studio was not reset",
  "offline.resetFailedBody":
    "The saved copy of the page is still here. Check your internet connection, then open the link again.",
} as const;
