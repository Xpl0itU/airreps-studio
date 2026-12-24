/** "Report a problem" (`src/report`). */
export const REPORT_EN = {
  "report.open": "Report a problem",
  "report.openShort": "Report",
  "report.reportThis": "Report this problem",
  "report.title": "Report a problem",
  "report.intro":
    "Tell us what went wrong. Your report goes straight to the people who build Studio.",

  "report.categoryLabel": "What kind of problem is it?",
  "report.cat.connect": "Won’t connect",
  "report.cat.connectHint": "Can’t find or connect my earbuds",
  "report.cat.firmware": "Firmware update",
  "report.cat.firmwareHint": "Failed, got stuck, or a bud went dead",
  "report.cat.settings": "A setting or control",
  "report.cat.settingsHint": "Doesn’t save or doesn’t do anything",
  "report.cat.sound": "Sound or EQ",
  "report.cat.soundHint": "Audio, noise cancelling or equalizer",
  "report.cat.app": "The app itself",
  "report.cat.appHint": "Looks broken, froze or crashed",
  "report.cat.other": "Something else",
  "report.cat.otherHint": "Anything that doesn’t fit above",

  "report.descLabel": "What happened?",
  "report.descHint": "A sentence or two is enough: what you did, and what you expected.",
  "report.descPlaceholder.connect":
    "Which earbuds are they (model and version from the listing), and what happens? Example: AirPods Pro 3 V7 TB. Chrome’s list stays empty, even with the case open.",
  "report.descPlaceholder.firmware":
    "Example: The update stopped at 40% and now the right bud won’t turn on.",
  "report.descPlaceholder.settings":
    "Example: I turn on the iOS popup, but it is off again after I reconnect.",
  "report.descPlaceholder.sound":
    "Example: After saving my EQ the left bud sounds much quieter.",
  "report.descPlaceholder.app":
    "Example: The Firmware tab is blank after I pick a file.",
  "report.descPlaceholder.other": "Example: What you did, and what happened instead.",

  "report.contactLabel": "How can we reach you?",
  "report.optional": "Optional",
  "report.contactPlaceholder": "Discord or Reddit username",
  "report.contactHint": "Only if you’d like a reply. Leave it empty to stay anonymous.",

  "report.includedTitle": "Sent with your report",
  "report.includedHint":
    "Collected automatically so we can find the cause without asking you for it.",
  "report.row.app": "Studio",
  "report.row.browser": "Browser",
  "report.row.connection": "Connection",
  "report.row.device": "Earbuds",
  "report.row.firmware": "Firmware",
  "report.row.battery": "Battery",
  "report.row.settings": "Settings",
  "report.row.identityCheck": "iPhone identity check",
  "report.row.maxLayout": "Max flash layout",
  "report.row.activity": "Recent activity",
  "report.value.notConnected": "Not connected",
  "report.value.notConnectedAfter": "Not connected (last tried: {family})",
  "report.value.demo": "Demo mode (simulated earbuds)",
  "report.value.partner": "partner {version}",
  "report.value.settingsIncluded": "Current values of {count} settings",
  "report.value.identityCheck":
    "Your last result: which records are stored and how long each is, the mode and the model number. No serial numbers.",
  "report.value.maxLayoutOk":
    "Your last layout check (passed): partition offsets and sizes, firmware version and chip. No serial numbers or addresses.",
  "report.value.maxLayoutFailed":
    "Your last layout check (did not pass): partition offsets and sizes, firmware version and chip. If the boot area wasn't recognised, also its first bytes (a partition list, not user data). No serial numbers or addresses.",
  "report.value.activity": "Log lines: {lines}, errors: {errors}",
  "report.value.activityEmpty": "Nothing recorded yet",
  "report.value.lastError": "Last error: {message}",
  "report.maskedNote":
    "Bluetooth addresses and serial numbers are masked in your browser before anything is sent.",
  "report.maskedCount": "{count} masked in this report.",
  "report.previewShow": "See exactly what will be sent",
  "report.previewHide": "Hide the details",
  "report.previewAria": "Full report as it will be sent",
  "report.previewCopy": "Copy",

  "report.extrasTitle": "Add more, if it helps",
  "report.screenshotLabel": "Attach a screenshot or photo",
  "report.screenshotHint":
    "An image that shows the problem. Location and camera details are removed before it is sent.",
  "report.screenshotChoose": "Choose image",
  "report.screenshotChange": "Choose another",
  "report.screenshotRemove": "Remove image",
  "report.screenshotReady": "Image ready ({size})",
  "report.screenshotFailed": "That file couldn’t be read as an image. Try a PNG or JPG.",
  "report.dumpLabel": "Include a read-only boot-region read",
  "report.dumpHint":
    "Reads the first {size} of the earbuds’ memory (bootloader and partition table) when you send. Takes about 20 seconds, changes nothing, and holds no serial number or settings.",
  "report.dumpLocked": "Unavailable while a firmware update is running.",
  "report.dumpFailedNote": "The boot-region read failed ({error}), so the report was sent without it.",

  "report.privacy":
    "Only the AirReps Studio maintainers can read your report. It is stored privately and deleted after {days} days.",

  "report.send": "Send report",
  "report.sending": "Sending…",
  "report.readingDump": "Reading boot region… {percent}%",
  "report.needCategory": "Choose the kind of problem first.",
  "report.needDescription": "Describe what happened in a few words.",

  "report.sentTitle": "Report sent",
  "report.sentBody":
    "Thank you. Keep this ID: mention it in the AirReps Discord or on r/AirReps and we can find your report straight away.",
  "report.idLabel": "Your report ID",
  "report.copyId": "Copy ID",
  "report.idCopied": "Copied",
  "report.sentNoReply":
    "We can’t reply inside Studio. If you left a username, we may message you there.",
  "report.sentKept": "Kept privately for {days} days",
  "report.done": "Done",
  "report.another": "Report something else",

  "report.failedTitle": "Your report wasn’t sent",
  "report.failed.offline": "You appear to be offline.",
  "report.failed.network": "The report server couldn’t be reached.",
  "report.failed.rateLimited":
    "Too many reports came from your connection today. Try again later.",
  "report.failed.tooLarge": "The report was too large. Remove the image and try again.",
  "report.failed.rejected": "The report server didn’t accept it.",
  "report.failed.server": "The report server had a problem.",
  "report.failedKept":
    "Nothing you typed is lost. Try again, or copy the report and post it in the AirReps Discord or on r/AirReps.",
  "report.retry": "Try again",
  "report.copyReport": "Copy report",
  "report.reportCopied": "Report copied",
  "report.downloadReport": "Download report file",
} as const;
