export const SOUNDS_EN = {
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
    "Both earbuds report the same side, so Studio can't tell them apart. Nothing was written.",
} as const;
