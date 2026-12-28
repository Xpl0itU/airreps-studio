/** "Report a problem" (`src/report`). */
export const REPORT_EN = {
  "report.open": "Report a problem",
  "report.reportThis": "Report this problem",

  "report.categoryLabel": "What kind of problem is it?",
  "report.cat.connect": "Won’t connect",
  "report.cat.connectHint": "Can’t find or connect my earbuds",
  "report.cat.firmware": "Firmware update",
  "report.cat.firmwareHint": "It failed or got stuck, or an earbud went dead",
  "report.cat.settings": "A setting or control",
  "report.cat.settingsHint": "It doesn’t save, or it doesn’t do anything",
  "report.cat.sound": "Sound or EQ",
  "report.cat.soundHint": "Sound, noise cancelling or equalizer",
  "report.cat.app": "Studio itself",
  "report.cat.appHint": "It looks broken, froze or crashed",
  "report.cat.other": "Something else",
  "report.cat.otherHint": "Anything that doesn’t fit above",

  "report.descLabel": "What happened?",
  "report.descHint":
    "One or two sentences are enough: what you did and what happened. You can write in your own language.",
  "report.descPlaceholder.connect":
    "Example: Chrome’s list stays empty, even with the case open. I bought them two weeks ago as AirPods Pro 3 V7 TB.",
  "report.descPlaceholder.firmware":
    "Example: The update stopped at 40% and now the right earbud won’t turn on.",
  "report.descPlaceholder.settings":
    "Example: I turn on the iPhone popup, but it is off again after I connect again.",
  "report.descPlaceholder.sound":
    "Example: After I saved my EQ, the left earbud sounds much quieter.",
  "report.descPlaceholder.app": "Example: The Firmware page is empty after I choose a file.",
  "report.descPlaceholder.other": "What did you do, and what happened instead?",

  "report.contactLabel": "How can we reach you?",
  "report.optional": "Optional",
  "report.contactPlaceholder": "GitHub, Discord or Reddit name",
  "report.contactHint": "Only if you want a personal message. Leave it empty to stay anonymous.",

  "report.includedTitle": "Sent with your report",
  "report.includedHint":
    "The version of Studio, your browser, the last steps and error messages. If earbuds are connected, also their model, firmware, battery and settings.",
  "report.row.app": "Studio",
  "report.row.browser": "Browser",
  "report.row.connection": "Connection",
  "report.row.device": "Earbuds",
  "report.row.firmware": "Firmware",
  "report.row.battery": "Battery",
  "report.row.settings": "Settings",
  "report.row.identityCheck": "iPhone check",
  "report.row.maxLayout": "Memory check of the headset",
  "report.row.activity": "Last steps",
  "report.value.notConnected": "Not connected",
  "report.value.notConnectedAfter": "Not connected, last tried: {family}",
  "report.value.demo": "Demo with simulated earbuds",
  "report.value.partner": "other earbud: {version}",
  "report.value.settingsIncluded": "The current values. Settings: {count}",
  "report.value.identityCheck":
    "Your last result: which details are stored, how long each one is, the mode and the model number. No serial numbers.",
  "report.value.maxLayoutOk":
    "Your last check, passed: where the memory areas are, how big they are, the firmware version and the chip. No serial numbers or addresses.",
  "report.value.maxLayoutFailed":
    "Your last check, not passed: where the memory areas are, how big they are, the firmware version and the chip. If Studio did not recognize the start-up area, also its first bytes, which list the memory areas. No serial numbers or addresses.",
  "report.value.activity": "Log lines: {lines}, errors: {errors}",
  "report.value.activityEmpty": "Nothing recorded yet",
  "report.value.lastError": "Last error: {message}",
  "report.maskedNote":
    "Studio hides Bluetooth addresses and serial numbers before anything leaves this browser.",
  "report.maskedCount": "Hidden in this report: {count}",
  "report.previewShow": "See exactly what will be sent",
  "report.previewHide": "Hide the details",
  "report.previewAria": "The full report as it will be sent",

  "report.screenshotLabel": "Screenshot or photo",
  "report.screenshotHint":
    "Location and camera details are removed before it is sent.",
  "report.screenshotChange": "Choose another",
  "report.screenshotRemove": "Remove the image",
  "report.screenshotReady": "Image ready, {size}",
  "report.screenshotFailed": "Studio could not read this file as an image. Try a PNG or JPG.",
  "report.dumpLabel": "Include the start-up data of the earbuds",
  "report.dumpHint":
    "This helps when an update went wrong. When you send the report, Studio reads the first {size} of the memory of your earbuds. That takes about 20 seconds and changes nothing. It holds no serial number or settings.",
  "report.dumpLocked": "Not available while an update is running.",
  "report.dumpFailedNote": "The start-up data could not be read. The report was sent without it.",
  "report.codeLabel": "Include the firmware of this headset",
  "report.codeHint":
    "Your iPhone needs a fix for this version, and it can only be built from the firmware on a headset like yours. When you send the report, Studio reads the first {size} of the memory. That takes about 5 minutes and changes nothing. It holds no serial number or settings. Keep this page open and the headset next to the computer.",
  "report.codeStopped":
    "The firmware was not read to the end, so nothing was sent. If the headset dropped out, close this form and connect again. Then send once more: Studio goes on where it stopped.",
  "report.codeNoRoom": "The report arrived, but the server had no room for the firmware. Please try once more tomorrow.",

  "report.privacy":
    "Only the maintainers of AirReps Studio can read your report. It is stored privately and deleted after {days} days.",

  "report.send": "Send report",
  "report.sending": "Sending…",
  "report.readingDump": "Reading start-up data… {percent}%",
  "report.readingCode": "Reading the firmware… {percent}%",
  "report.needCategory": "Choose the kind of problem first.",
  "report.needDescription": "Describe in a few words what happened.",

  "report.sentTitle": "Report sent",
  "report.sentBody":
    "Thank you. If you mention this ID in the AirReps Discord or on r/AirReps, we find your report right away.",
  "report.idLabel": "Your report ID",
  "report.copyId": "Copy the ID",
  "report.sentNoReply":
    "We can only send you a personal message if you left a username. We may then write to you there.",
  "report.sentKept": "Stored privately for {days} days",
  "report.another": "Report something else",

  "report.failedTitle": "Your report was not sent",
  "report.failed.offline": "You seem to be offline.",
  "report.failed.network": "Studio could not reach the report server.",
  "report.failed.rateLimited":
    "Too many reports came from your network at once. Wait a minute first.",
  "report.failed.tooLarge": "The report is too large. Remove the image and try again.",
  "report.failed.rejected": "The report server did not accept it.",
  "report.failed.server": "The report server had a problem.",
  "report.failedKept":
    "Nothing you typed is lost. Try again, or copy the report and post it in the AirReps Discord or on r/AirReps. The copy leaves out your contact details.",
  "report.copyReport": "Copy the report",
  "report.reportCopied": "Report copied",
  "report.downloadReport": "Download the report",
} as const;
