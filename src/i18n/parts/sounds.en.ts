/** The sounds the earbuds play themselves: the page "Chimes missing?", and the engine behind it. */
export const SOUNDS_EN = {
  "sounds.check.title": "Chimes missing?",
  "sounds.check.sub": "See if they are still there",
  "sounds.check.intro":
    "An update can erase the sounds these earbuds play themselves, like the chime when they connect. Studio can compare what is stored on both earbuds with the original sounds.",
  "sounds.check.takeOut": "Take both earbuds out of the case and keep them close together.",
  "sounds.check.readsOnly": "The check only reads. It changes nothing on your earbuds.",
  "sounds.check.start": "Check the sounds",
  "sounds.check.again": "Check again",
  "sounds.check.stop": "Stop",
  "sounds.check.download": "Getting the original sounds…",
  "sounds.check.reading": "Reading earbud {bud} of 2…",
  "sounds.check.wait": "This can take a while. Leave both earbuds out of the case.",
  "sounds.check.stopped": "You stopped the check. There is no result.",

  "sounds.check.left": "Left earbud",
  "sounds.check.right": "Right earbud",
  "sounds.check.has.present": "All sounds there",
  "sounds.check.has.missing": "Sounds are gone",
  "sounds.check.has.damaged": "Some are damaged",
  "sounds.check.has.other": "A different set",

  "sounds.check.present": "All sounds are there",
  "sounds.check.presentBody": "Both earbuds hold exactly the original sounds. There is nothing to repair.",
  "sounds.check.stillQuiet": "Still no chime? Open Controls and look at “{volume}”. It may be turned down.",
  "sounds.check.stillQuietSend": "Still no chime? Then send us the result, so we can look for another reason.",
  "sounds.check.caseSwitch": "The sounds of the case have a switch of their own in Controls: “{switch}”.",
  "sounds.check.missing": "The sounds are gone",
  "sounds.check.missingOne": "One earbud has lost its sounds",
  "sounds.check.missingBody": "An update has most likely erased them. Music and calls don’t need these sounds.",
  "sounds.check.damaged": "Some sounds are damaged",
  "sounds.check.damagedBody":
    "The earbuds have the original list of sounds, but not all of the sounds are stored correctly. A chime can be missing or sound wrong.",
  "sounds.check.other": "These are not the original sounds",
  "sounds.check.otherOne": "One earbud has different sounds",
  "sounds.check.otherBody":
    "There are sounds, but not the set that Studio knows. That does not have to be a fault: if you hear the chimes, there is nothing to do. If you don’t, send us the result.",
  "sounds.check.unsure": "Studio can’t tell",

  "sounds.check.outlook": "Can they come back?",
  "sounds.check.outlookBody":
    "Studio can probably put them back. This has not been tried on real earbuds yet, so it is not offered here.",
  "sounds.check.outlookSend":
    "Send us the result. When you can try it, Studio says so under “{reports}”. If you add your GitHub name, we can also write to you there. Reports are deleted after {days} days. If there is no news by then, check again and send a new result.",
  "sounds.check.why.model":
    "The earbuds did not report the model this check is made for, so Studio did not compare their sounds.",
  "sounds.check.why.layout":
    "The memory of these earbuds is arranged differently than Studio expects, so a result would not be reliable.",
  "sounds.check.why.sides":
    "Both earbuds say they are on the same side. One may have answered for the other, so the result is not reliable. Take both out of the case and check again. If you see this again, send us the result.",
  "sounds.check.why.update":
    "The earbuds also have a note about an update that is not finished, or Studio could not read that note. Until we know why, Studio leaves them as they are.",
  "sounds.check.why.updateOnly":
    "There is one other thing: the earbuds have a note about an update that is not finished, or Studio could not read that note.",
  "sounds.check.why.other":
    "One earbud has a different set of sounds than the one Studio knows. Until we know why, Studio leaves both as they are.",
  "sounds.check.sendWhy": "Send us the result, so we can find out what is going on.",
  "sounds.check.send": "Send the result",
  "sounds.check.sendAgain": "Send again",
  "sounds.check.sent": "You sent this result",
  "sounds.check.sentBody":
    "Your report ID is {id}. If there is news, Studio shows it under “{reports}”. Reports are deleted after {days} days. If there is no news by then, check again and send a new result.",
  "sounds.check.sentUnlisted":
    "Your report ID is {id}. Mention it in the AirReps Discord or on r/AirReps and we find your report straight away.",

  "sounds.check.failed": "The check did not finish",
  "sounds.check.err.linkDropped":
    "The connection to the earbuds ended before there was a result. Start the check again.",
  "sounds.check.err.silent":
    "The connected earbud stopped answering. Take both earbuds out of the case and check again.",
  "sounds.check.err.otherSilent":
    "The other earbud stopped answering. Take both earbuds out of the case, keep them close together and check again.",
  "sounds.check.err.refused":
    "The earbuds did not let Studio read their memory. Disconnect, connect again and check once more.",

  "sounds.check.report": "Result of the sound check: {result}.",
  "sounds.check.reportRow": "Sound check",
  "sounds.check.reportValue":
    "The result for each earbud, with firmware version, chip and where the memory areas are. No serial numbers or addresses.",
  "sounds.check.offer": "Are the chimes gone already? Studio can check if the sounds are still on your earbuds.",
  "sounds.check.open": "Open the check",
  "sounds.check.see": "See the result",
  "sounds.check.help": "The earbuds play no chimes",
  "sounds.check.helpAnswer":
    "On your model an update can erase the sounds the earbuds play themselves. Studio can check if they are still there, without changing anything.",

  "sounds.checking": "Checking the sounds on both earbuds…",
  "sounds.saving": "Saving a copy of what is there now: {percent}%",
  "sounds.writing": "Writing the sounds to earbud {bud} of 2…",
  "sounds.comparing": "Comparing the sounds on both earbuds with the original…",
  "sounds.done": "Both earbuds have all their sounds again.",
  "sounds.err.stopped":
    "Stopped. An earbud that was not finished makes no sounds until you start again. Studio then continues with what is missing.",
  "sounds.err.linkDropped":
    "The Bluetooth connection was lost. Connect again and start again. Studio continues with what is missing.",
  "sounds.err.silent":
    "The connected earbud stopped answering. Take both earbuds out of the case, connect again and start again. Studio continues with what is missing.",
  "sounds.err.otherSilent":
    "The other earbud stopped answering. Take both earbuds out of the case, keep them close together and start again. Studio continues with what is missing.",
  "sounds.err.needBoth":
    "Studio needs both earbuds for this. Take both out of the case and wait until both batteries show.",
  "sounds.err.refused":
    "The earbuds refused a step, so Studio stopped. Connect again and start again. If it happens twice, send a report.",
  "sounds.err.mismatch":
    "Some of the sounds could not be stored correctly. The earbuds work, but may stay silent. Connect again and start again. If it happens twice, send a report.",
  "sounds.err.inCase": "An earbud is charging in the case. Take both out. Nothing was written.",
  "sounds.err.batteryUnknown":
    "Studio could not read both batteries. Take both earbuds out of the case and try again. Nothing was written.",
  "sounds.err.batteryLow":
    "The battery is too low: {lowest}%. Charge both earbuds to at least {needed}%. Nothing was written.",
  "sounds.err.file":
    "The sound file is not the one Studio expects, so it was not used. Reload the page and try again.",
  "sounds.err.download":
    "The sound file could not be downloaded. Check your internet connection and try again.",
  "sounds.refuse.model":
    "Studio can only put sounds back on the S52 version of these earbuds, and these did not report that. Nothing was written.",
  "sounds.refuse.layout":
    "The memory of these earbuds is not laid out the way Studio expects, so it will not write to it. Nothing was written.",
  "sounds.refuse.update":
    "These earbuds report an update that is not finished, or Studio could not read whether there is one. Nothing was written.",
  "sounds.refuse.other":
    "These earbuds already have a set of sounds, but not one that Studio knows. It leaves them alone. Nothing was written.",
  "sounds.refuse.sides":
    "Both earbuds report the same side, so Studio can’t tell them apart. Nothing was written.",
} as const;
