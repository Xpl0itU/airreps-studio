/** "Report a problem" (`src/report`). */
export const REPORT_EN = {
  "report.open": "Report a problem",
  "report.reportThis": "Report this problem",
  "report.title": "Report a problem",

  "report.categoryLabel": "What kind of problem is it?",
  "report.cat.connect": "Won’t connect",
  "report.cat.connectHint": "Can’t find or connect my earbuds",
  "report.cat.firmware": "Firmware update",
  "report.cat.firmwareHint": "Failed, got stuck, or an earbud went dead",
  "report.cat.settings": "A setting or control",
  "report.cat.settingsHint": "Doesn’t save or doesn’t do anything",
  "report.cat.sound": "Sound or EQ",
  "report.cat.soundHint": "Audio, noise cancelling or equalizer",
  "report.cat.app": "The app itself",
  "report.cat.appHint": "Looks broken, froze or crashed",
  "report.cat.other": "Something else",
  "report.cat.otherHint": "Anything that doesn’t fit above",

  "report.descLabel": "What happened?",
  "report.descHint": "A sentence or two is enough: what you did and what happened. Write in your own language, that is fine.",
  "report.descPlaceholder.connect":
    "Example: Chrome’s list stays empty, even with the case open. I bought them two weeks ago as AirPods Pro 3 V7 TB.",
  "report.descPlaceholder.firmware":
    "Example: The update stopped at 40% and now the right earbud won’t turn on.",
  "report.descPlaceholder.settings":
    "Example: I turn on the iPhone popup, but it is off again after I connect again.",
  "report.descPlaceholder.sound":
    "Example: After saving my EQ the left earbud sounds much quieter.",
  "report.descPlaceholder.app":
    "Example: The Firmware page is blank after I pick a file.",
  "report.descPlaceholder.other": "What did you do, and what happened instead?",

  "report.contactLabel": "How can we reach you?",
  "report.optional": "Optional",
  "report.contactPlaceholder": "GitHub, Discord or Reddit name",
  "report.contactHint": "Only if you want a personal message. Leave it empty to stay anonymous.",

  "report.includedTitle": "Sent with your report",
  "report.includedHint":
    "Studio’s version, your browser, the last steps and error messages. When earbuds are connected, also their model, firmware, battery and settings.",
  "report.row.app": "Studio",
  "report.row.browser": "Browser",
  "report.row.connection": "Connection",
  "report.row.device": "Earbuds",
  "report.row.firmware": "Firmware",
  "report.row.battery": "Battery",
  "report.row.settings": "Settings",
  "report.row.identityCheck": "iPhone identity check",
  "report.row.maxLayout": "Max memory check",
  "report.row.activity": "Recent activity",
  "report.value.notConnected": "Not connected",
  "report.value.notConnectedAfter": "Not connected (last tried: {family})",
  "report.value.demo": "Demo mode (simulated earbuds)",
  "report.value.partner": "other earbud {version}",
  "report.value.settingsIncluded": "Current values of {count} settings",
  "report.value.identityCheck":
    "Your last result: which details are stored and how long each is, the mode and the model number. No serial numbers.",
  "report.value.maxLayoutOk":
    "Your last check (passed): where the memory areas are and how big, firmware version and chip. No serial numbers or addresses.",
  "report.value.maxLayoutFailed":
    "Your last check (did not pass): where the memory areas are and how big, firmware version and chip. If the start-up area wasn’t recognized, also its first bytes, which list the memory areas. No serial numbers or addresses.",
  "report.value.activity": "Log lines: {lines}, errors: {errors}",
  "report.value.activityEmpty": "Nothing recorded yet",
  "report.value.lastError": "Last error: {message}",
  "report.maskedNote":
    "Bluetooth addresses and serial numbers are masked before anything leaves this browser.",
  "report.maskedCount": "{count} masked in this report.",
  "report.previewShow": "See exactly what will be sent",
  "report.previewHide": "Hide the details",
  "report.previewAria": "Full report as it will be sent",
  "report.previewCopy": "Copy",

  "report.screenshotLabel": "Screenshot or photo",
  "report.screenshotHint":
    "Location and camera details are removed before it is sent.",
  "report.screenshotChange": "Choose another",
  "report.screenshotRemove": "Remove image",
  "report.screenshotReady": "Image ready ({size})",
  "report.screenshotFailed": "That file couldn’t be read as an image. Try a PNG or JPG.",
  "report.dumpLabel": "Include the earbuds’ start-up data",
  "report.dumpHint":
    "Helps when an update went wrong. When you send, Studio reads the first {size} of the earbuds’ memory. That takes about 20 seconds, changes nothing, and holds no serial number or settings.",
  "report.dumpLocked": "Unavailable while a firmware update is running.",
  "report.dumpFailedNote": "The start-up data could not be read ({error}), so the report was sent without it.",

  "report.privacy":
    "Only the AirReps Studio maintainers can read your report. It is stored privately and deleted after {days} days.",

  "report.send": "Send report",
  "report.sending": "Sending…",
  "report.readingDump": "Reading start-up data… {percent}%",
  "report.needCategory": "Choose the kind of problem first.",
  "report.needDescription": "Describe what happened in a few words.",

  "report.sentTitle": "Report sent",
  "report.sentBody":
    "Thank you. Mention this ID in the AirReps Discord or on r/AirReps and we find your report straight away.",
  "report.idLabel": "Your report ID",
  "report.copyId": "Copy ID",
  "report.idCopied": "Copied",
  "report.sentNoReply":
    "A personal message needs a username. If you left one, we may write to you there.",
  "report.sentKept": "Kept privately for {days} days",
  "report.done": "Done",
  "report.another": "Report something else",

  "report.failedTitle": "Your report wasn’t sent",
  "report.failed.offline": "You appear to be offline.",
  "report.failed.network": "The report server couldn’t be reached.",
  "report.failed.rateLimited":
    "Too many reports came from your network at once. Wait a minute first.",
  "report.failed.tooLarge": "The report was too large. Remove the image and try again.",
  "report.failed.rejected": "The report server didn’t accept it.",
  "report.failed.server": "The report server had a problem.",
  "report.failedKept":
    "Nothing you typed is lost. Try again, or copy the report and post it in the AirReps Discord or on r/AirReps. The copy leaves out your contact details.",
  "report.retry": "Try again",
  "report.copyReport": "Copy report",
  "report.reportCopied": "Report copied",
  "report.downloadReport": "Download report file",
} as const;
