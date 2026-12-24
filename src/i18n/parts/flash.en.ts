/**
 * What the firmware engines say while they work, and why they stopped. Used by the files in
 * `src/lib/` that flash, back up and read firmware, never directly by a component.
 */
export const FLASH_EN = {
  // Progress. One line per earbud: a sentence is never put together from parts.
  "flash.checkingFile": "Checking the firmware file…",
  "flash.prepare.left": "Getting the left earbud ready…",
  "flash.prepare.right": "Getting the right earbud ready…",
  "flash.prepare.first": "Getting the first earbud ready…",
  "flash.prepare.second": "Getting the second earbud ready…",
  "flash.prepare.both": "Getting the earbuds ready…",
  "flash.prepare.headset": "Getting the headset ready…",
  "flash.scan.left": "Checking what is already on the left earbud ({percent}%)…",
  "flash.scan.right": "Checking what is already on the right earbud ({percent}%)…",
  "flash.scan.first": "Checking what is already on the first earbud ({percent}%)…",
  "flash.scan.second": "Checking what is already on the second earbud ({percent}%)…",
  "flash.resume.left":
    "{percent}% of this update is already on the left earbud. Continuing from there…",
  "flash.resume.right":
    "{percent}% of this update is already on the right earbud. Continuing from there…",
  "flash.resume.first":
    "{percent}% of this update is already on the first earbud. Continuing from there…",
  "flash.resume.second":
    "{percent}% of this update is already on the second earbud. Continuing from there…",
  "flash.resume.both":
    "{percent}% of this update is already on the earbuds. Continuing from there…",
  "flash.resume.headset":
    "{percent}% of this update is already on the headset. Continuing from there…",
  "flash.again.left":
    "The part that was already on the left earbud could not be used. Writing everything again…",
  "flash.again.right":
    "The part that was already on the right earbud could not be used. Writing everything again…",
  "flash.again.first":
    "The part that was already on the first earbud could not be used. Writing everything again…",
  "flash.again.second":
    "The part that was already on the second earbud could not be used. Writing everything again…",
  "flash.again.both":
    "The part that was already on the earbuds could not be used. Writing everything again…",
  "flash.again.headset":
    "The part that was already on the headset could not be used. Writing everything again…",
  "flash.clear.left": "Making room on the left earbud ({done} of {total})…",
  "flash.clear.right": "Making room on the right earbud ({done} of {total})…",
  "flash.clear.first": "Making room on the first earbud ({done} of {total})…",
  "flash.clear.second": "Making room on the second earbud ({done} of {total})…",
  "flash.clear.both": "Making room on both earbuds ({done} of {total})…",
  "flash.clear.headset": "Making room on the headset ({done} of {total})…",
  "flash.write.left": "Writing the update to the left earbud ({done} of {total})…",
  "flash.write.right": "Writing the update to the right earbud ({done} of {total})…",
  "flash.write.first": "Writing the update to the first earbud ({done} of {total})…",
  "flash.write.second": "Writing the update to the second earbud ({done} of {total})…",
  "flash.write.headset": "Writing the update to the headset ({done} of {total})…",
  "flash.busy.left": "The left earbud is busy. Trying again ({attempt} of {attempts})…",
  "flash.busy.right": "The right earbud is busy. Trying again ({attempt} of {attempts})…",
  "flash.busy.first": "The first earbud is busy. Trying again ({attempt} of {attempts})…",
  "flash.busy.second": "The second earbud is busy. Trying again ({attempt} of {attempts})…",
  "flash.busy.both": "The earbuds are busy. Trying again ({attempt} of {attempts})…",
  "flash.busy.headset": "The headset is busy. Trying again ({attempt} of {attempts})…",
  "flash.readBack.left": "Comparing the left earbud with the firmware file…",
  "flash.readBack.right": "Comparing the right earbud with the firmware file…",
  "flash.readBack.first": "Comparing the first earbud with the firmware file…",
  "flash.readBack.second": "Comparing the second earbud with the firmware file…",
  "flash.verify.left": "The left earbud is checking its copy of the update…",
  "flash.verify.right": "The right earbud is checking its copy of the update…",
  "flash.verify.first": "The first earbud is checking its copy of the update…",
  "flash.verify.second": "The second earbud is checking its copy of the update…",
  "flash.verify.both": "Both earbuds are checking their copy of the update…",
  "flash.verify.headset": "The headset is checking its copy of the update…",
  "flash.away.left":
    "The left earbud lost its connection. Take both earbuds out of the case and keep them close together. Waiting for it to come back…",
  "flash.away.right":
    "The right earbud lost its connection. Take both earbuds out of the case and keep them close together. Waiting for it to come back…",
  "flash.away.second":
    "The second earbud lost its connection. Take both earbuds out of the case and keep them close together. Waiting for it to come back…",
  "flash.ready.both": "The update is on both earbuds and passed its check. Ready to install.",
  "flash.ready.headset": "The update is on the headset and passed its check. Ready to install.",
  "flash.installing.both":
    "Installing. The earbuds restart on their own. Keep them out of the case.",
  "flash.installing.headset": "Installing. The headset restarts on its own.",
  "flash.installingFor":
    "Installing for {seconds} s. The earbuds finish and restart on their own. Keep them out of the case.",
  "flash.done.both": "The earbuds accepted the update and restarted.",
  "flash.done.headset": "The headset accepted the update and restarted.",
  "flash.doneUnconfirmed.both":
    "The update was sent and the earbuds disconnected to restart. Reconnect to check the version.",
  "flash.doneUnconfirmed.headset":
    "The update was sent and the headset disconnected to restart. Reconnect to check the version.",

  // Stopped before the install: nothing changed for the owner
  "flash.cancelled": "The update was cancelled. Nothing was installed.",
  "flash.linkDropped":
    "The Bluetooth link dropped mid-update. Nothing was installed. Reconnect and start the same update again.",
  "flash.noAnswer.left":
    "The left earbud stopped answering. Nothing was installed. Take both earbuds out of the case, reconnect and start the same update again.",
  "flash.noAnswer.right":
    "The right earbud stopped answering. Nothing was installed. Take both earbuds out of the case, reconnect and start the same update again.",
  "flash.noAnswer.first":
    "The first earbud stopped answering. Nothing was installed. Take both earbuds out of the case, reconnect and start the same update again.",
  "flash.noAnswer.second":
    "The second earbud stopped answering. Nothing was installed. Take both earbuds out of the case, reconnect and start the same update again.",
  "flash.noAnswer.both":
    "The earbuds stopped answering. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start the same update again.",
  "flash.noAnswer.headset":
    "The headset stopped answering. Nothing was installed. Reconnect and start the same update again.",
  "flash.refused.left":
    "The left earbud refused a step of the update. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.refused.right":
    "The right earbud refused a step of the update. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.refused.first":
    "The first earbud refused a step of the update. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.refused.second":
    "The second earbud refused a step of the update. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.refused.both":
    "The earbuds refused a step of the update. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.refused.headset":
    "The headset refused a step of the update. Nothing was installed. Reconnect and start again.",
  "flash.checkFailed.left":
    "The copy on the left earbud did not pass its check. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.checkFailed.right":
    "The copy on the right earbud did not pass its check. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.checkFailed.first":
    "The copy on the first earbud did not pass its check. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.checkFailed.second":
    "The copy on the second earbud did not pass its check. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.checkFailed.headset":
    "The copy on the headset did not pass its check. Nothing was installed. Reconnect and start again.",
  "flash.gone.left":
    "The left earbud lost its connection and did not come back. Nothing was installed. Take both earbuds out of the case, wait until Studio shows both batteries and start the same update again.",
  "flash.gone.right":
    "The right earbud lost its connection and did not come back. Nothing was installed. Take both earbuds out of the case, wait until Studio shows both batteries and start the same update again.",
  "flash.gone.second":
    "The second earbud lost its connection and did not come back. Nothing was installed. Take both earbuds out of the case, wait until Studio shows both batteries and start the same update again.",
  "flash.buildRefused":
    "The earbuds do not accept this firmware, although the copy on them is complete. Nothing was installed. Choose another version.",
  "flash.notReady":
    "The earbuds did not get ready to install. Nothing was installed. Put both earbuds in the case for 5 seconds, take them out, reconnect and start again.",
  "flash.swapped":
    "The earbuds switched roles during the update, so Studio stopped. Nothing was installed. Take both earbuds out of the case, reconnect and start the update again.",
  "flash.unsure":
    "Studio could not confirm that the same earbud is still connected, so it stopped. Nothing was installed. Take both earbuds out of the case, reconnect and start the update again.",

  // Never started
  "flash.needBoth":
    "Both earbuds must be connected. Take both out of the case and wait until Studio shows both batteries. Nothing was written.",
  "flash.sideUnknown":
    "Studio could not read which earbud is connected, so it cannot tell which file goes where. Nothing was written. Take both earbuds out of the case, reconnect and try again.",
  "flash.sideChanged":
    "The connected earbud is not the one that was checked before. Nothing was written. Reconnect and start the update again.",
  "flash.badReply.both":
    "Studio does not understand what the earbuds answered, so the update did not start. Nothing was written. Reconnect and try again.",
  "flash.badReply.headset":
    "Studio does not understand what the headset answered, so the update did not start. Nothing was written. Reconnect and try again.",
  "flash.batteryUnknown.both":
    "The battery level could not be read. Nothing was written. Take both earbuds out of the case, refresh the battery reading and try again.",
  "flash.batteryUnknown.headset":
    "The battery level could not be read. Nothing was written. Wake the headset, refresh the battery reading and try again.",
  "flash.batteryLow.both":
    "The battery is too low ({lowest}%). Nothing was written. Charge both earbuds above {needed}% and start again.",
  "flash.batteryLow.headset":
    "The battery is too low ({lowest}%). Nothing was written. Charge the headset above {needed}% and start again.",
  "flash.file.tooSmall": "This file is too small to be firmware for these earbuds.",
  "flash.file.withdrawn":
    "This iCloud Connect beta was withdrawn after reports of device problems. Choose a current version from the firmware list.",
  "flash.file.damaged":
    "The firmware file is damaged or incomplete. Nothing was written. Download it again.",
  "flash.file.wrongChip":
    "This firmware is for earbuds with a different chip. Nothing was written. Choose a version for your model.",
  "flash.file.tooBig.both":
    "This firmware is too big for these earbuds. Nothing was written. Choose a version for your model.",
  "flash.file.tooBig.headset":
    "This firmware is too big for this headset. Nothing was written. Choose a version for your model.",
  "flash.file.needsPair":
    "This headset needs a left file and a right file. Nothing was written.",
  "flash.file.notAPair":
    "These two files are not a left and a right file of the same version. Nothing was written.",
  "flash.model.bothUnknown":
    "Neither the earbuds nor this file say which model they are, so Studio cannot check that they belong together. Nothing was written.",
  "flash.model.deviceUnknown":
    "The earbuds did not report their model, so Studio cannot confirm that this file for {file} is for them. Nothing was written.",
  "flash.model.fileUnknown":
    "This file does not say which model it is for, so Studio cannot confirm that it fits your earbuds ({device}). Nothing was written.",
  "flash.model.wrong":
    "This firmware is for another model ({file}). Your earbuds are {device}. Installing it could leave them unusable.",
  "flash.maxLayout.checking": "Checking that the update fits this headset. Nothing is written yet…",
  "flash.maxLayout.failed":
    "This headset did not pass the check for {version}. Nothing was written.",
  "flash.maxLayout.wrongRoute":
    "The check this update needs cannot run on this headset. Nothing was written.",

  // The install itself
  "flash.commit.notSent":
    "The connection dropped before the install started. Nothing was installed and your current firmware still runs. Reconnect and start the same update again.",
  "flash.commit.unknown":
    "The connection dropped while the install was being started. Studio cannot tell whether it began. Reconnect and check the installed version before you do anything else.",
  "flash.commit.oneOnly":
    "The connection dropped after only one earbud was told to install. The two earbuds may now run different firmware. Take both out of the case, reconnect and run the update again.",
  "flash.commit.oneUnknown":
    "The connection dropped while the first of the two earbuds was being told to install. Studio cannot tell whether it began, and the other earbud was not told. The two may now run different firmware. Take both out of the case, reconnect and run the update again.",
  "flash.commit.notPassedOn":
    "The connected earbud could not reach the other one to start the install. Nothing was installed and your current firmware still runs. Take both earbuds out of the case, reconnect and run the update again.",
  "flash.commit.refused.both":
    "The earbuds refused to install the update. Your previous firmware is untouched. Reconnect and start the same update again.",
  "flash.commit.refused.headset":
    "The headset refused to install the update. Your previous firmware is untouched. Reconnect and start the same update again.",
  "flash.commit.refusedLater":
    "The earbuds refused to install the update. They waited too long or lost contact with each other. Your previous firmware is untouched. Start the same update again.",
  "flash.commit.refusedOne":
    "One of the earbuds refused to install the update. The two may now run different firmware. Take both out of the case, reconnect and run the update again.",
  "flash.commit.batteryLow.both":
    "The earbuds refused to install the update because the battery is too low. Charge both earbuds and start the same update again.",
  "flash.commit.batteryLow.headset":
    "The headset refused to install the update because the battery is too low. Charge it and start the same update again.",
  "flash.commit.noRestart.both":
    "The earbuds accepted the update but did not restart within 10 minutes. Reconnect with both earbuds out of the case and check the installed version before you do anything else.",
  "flash.commit.noRestart.headset":
    "The headset accepted the update but did not restart within 10 minutes. Reconnect and check the installed version before you do anything else.",
  "flash.commit.noRestartUnconfirmed.both":
    "The install was started, but the earbuds did not restart within 10 minutes and nothing confirmed it. Reconnect with both earbuds out of the case and check the installed version before you do anything else.",
  "flash.commit.noRestartUnconfirmed.headset":
    "The install was started, but the headset did not restart within 10 minutes and nothing confirmed it. Reconnect and check the installed version before you do anything else.",
  "flash.commit.stuck":
    "The install did not start within 10 minutes. Studio cannot tell whether it began. Reconnect with both earbuds out of the case and check the installed version before you do anything else.",

  // HR earbuds: does this file belong on this board?
  "flash.hr.notSupported":
    "Studio cannot update this HR board yet, because it does not know how the board takes updates. Nothing was written. Settings still work.",
  "flash.hr.notFirmware":
    "Studio does not recognize this file as firmware for these earbuds. Nothing was written.",
  "flash.hr.notHr":
    "This file is {build}, which is not made for HR earbuds. It cannot be installed on them.",
  "flash.hr.tigerBuilder":
    "This is TigerBuilder firmware ({file}). It is not made for HR earbuds and would leave them unusable.",
  "flash.hr.otherChip":
    "This firmware is made for the {fileChip} chip, but your earbuds have {earbudChip}. Choose a version for your model.",
  "flash.hr.otherFamily":
    "This file is {build}, made for the board {fileBoard}. Your earbuds have a different kind of board ({earbudBoard}), so it cannot be installed on them.",
  "flash.hr.twoBoards":
    "The two files are for different boards ({first} and {second}). Choose two files for the same board.",
  "flash.hr.otherBoard":
    "This file is for the board {fileBoard}, but your earbuds report {earbudBoard}.",
  "flash.hr.boardNotReported":
    "This file is for the board {fileBoard}, and your earbuds did not report which board they have.",
  "flash.hr.unlisted":
    "Studio does not know this file, so it cannot confirm that it is for your board ({earbudBoard}).",
  "flash.hr.nothingKnown":
    "Your earbuds did not report which board they have, and Studio does not know this file. Nothing shows that the two belong together.",
  "flash.hr.needsConfirmation":
    "Studio cannot confirm that this file is for your earbuds, and the wrong one can leave them unusable. Nothing was written. Type the board confirmation first.",
} as const;
