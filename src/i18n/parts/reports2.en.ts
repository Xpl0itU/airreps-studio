/** "Report a problem": answers to known problems, and "Your reports" (`src/report`). */
export const REPORTS2_EN = {
  "reports2.known.label": "There is an answer for this",
  "reports2.known.notHelped": "Didn’t help? Press “Send anyway” and tell us what happens.",
  "reports2.known.solved": "That solved it",
  "reports2.known.sendAnyway": "Send anyway",
  "reports2.known.solvedToast": "No report was sent",
  "reports2.known.issue": "Read more on GitHub",
  "reports2.goTo.connect": "Open Home",
  "reports2.goTo.device": "Open Device",

  // Steps that belong to several answers
  "reports2.known.useComputer":
    "Open Studio in Chrome or Edge on a computer, or in Chrome on an Android phone.",
  "reports2.known.pairFirst":
    "Open the Bluetooth settings of this device and connect the earbuds there. They must show as “Connected”.",
  "reports2.known.otherChip":
    "Still nothing? Then they are probably real AirPods, or they have a chip Studio can’t talk to. That is common in very cheap replicas. Earbuds with a BES or Realtek chip have apps of their own: HBluetooth on the iPhone for BES, KKX on Android for Realtek.",

  "reports2.known.iphoneBrowser.title": "This browser can’t connect on an iPhone or iPad",
  "reports2.known.iphoneBrowser.body":
    "Safari, Chrome and Firefox can’t use Bluetooth there. It has nothing to do with the earbuds.",
  "reports2.known.iphoneBrowser.bluefy":
    "You only have an iPhone? Try the free Bluefy browser from the App Store. It works for some owners and not for others.",

  "reports2.known.bluetoothOff.title": "Your browser can’t use Bluetooth",
  "reports2.known.bluetoothOff.body":
    "Bluetooth is off on this device, or the browser is not allowed to use it. It has nothing to do with the earbuds.",
  "reports2.known.bluetoothOff.allow":
    "Open the privacy settings of this device and allow the browser to use Bluetooth. On Android the permission is called “Nearby devices”.",

  "reports2.known.browserOff.title": "Bluetooth is turned off in this browser",
  "reports2.known.browserOff.body":
    "The browser blocks it for every website. Brave does that until you change it.",
  "reports2.known.browserOff.turnOn":
    "In Brave, press the button below. Studio shows you how to turn it on.",
  "reports2.known.browserOff.other": "If this is another browser, open Studio in Chrome or Edge.",

  "reports2.known.iphoneConnection.title": "Connecting from an iPhone or iPad often fails",
  "reports2.known.iphoneConnection.body":
    "Many owners see this in Bluefy. We are still looking for the cause.",
  "reports2.known.iphoneConnection.caseFirst":
    "Put both earbuds in the case, leave the lid open and connect right away. That helped one owner.",

  "reports2.known.browser.title": "This browser can’t connect to earbuds",
  "reports2.known.browser.body":
    "Safari, most versions of Firefox and some other browsers have no Bluetooth connection that Studio can use.",

  "reports2.known.noList.title": "Your browser never showed a list",
  "reports2.known.noList.body":
    "It ended the search by itself, so you had nothing to choose from. Yandex Browser on Android does this, for example.",
  "reports2.known.noList.chrome": "Open Studio in Chrome or Edge and connect there.",
  "reports2.known.noList.permission":
    "Already in Chrome or Edge? Press the icon next to the address and open the site settings. Check that Bluetooth and serial ports are not blocked. Then reload the page.",

  "reports2.known.oldBridge.title": "The Bridge on this Mac is an old version",
  "reports2.known.oldBridge.body":
    "Old versions can open the wrong Bluetooth channel, or find no earbuds and don’t say why.",
  "reports2.known.oldBridge.step":
    "Press the button below. Studio shows you how to replace the Bridge.",

  "reports2.known.bridgeEmpty.title": "The Bridge finds no earbuds on this Mac",
  "reports2.known.bridgeEmpty.body": "It only sees earbuds that are connected to this Mac.",

  "reports2.known.bridgeSilent.body":
    "The Bridge reached your earbuds, but Studio did not understand the answer or got none.",
  "reports2.known.bridgeSilent.takeOut": "Take both earbuds out of the case and connect again.",

  "reports2.known.mac.title": "On a Mac, connect with the Bridge",
  "reports2.known.mac.body":
    "With many of these earbuds, macOS does not let the browser open the right Bluetooth channel. They are then missing from the list or never answer. The Bridge is a small helper program on your Mac that gets around that.",
  "reports2.known.mac.step": "Press the button below. Studio shows you how to start the Bridge.",

  "reports2.known.silent.title": "The connection opened, but nothing answered",
  "reports2.known.silent.body":
    "You chose an entry that many Bluetooth earbuds have, also ones Studio can’t talk to.",
  "reports2.known.silent.otherEntry":
    "Is the name in the list twice? Then connect again and choose the other entry.",

  "reports2.known.le.title": "Connect without Bluetooth LE",
  "reports2.known.le.body":
    "On Windows, Linux and Android, Bluetooth LE did not work in any report we have. The normal connection did.",
  "reports2.known.le.connect":
    "Press the button below, then “Connect earbuds”, and choose them in the list.",

  "reports2.known.notInList.title": "Are your earbuds missing from the list?",
  "reports2.known.notInList.body":
    "The list only shows earbuds that are connected to this device in its Bluetooth settings.",
  "reports2.known.notInList.otherPhone":
    "Are they connected to another phone or computer? Disconnect them there first.",

  "reports2.known.oneEarbud.title": "Only one earbud answers",
  "reports2.known.oneEarbud.body":
    "Updates and many settings need both. Studio can’t reach the other one right now.",
  "reports2.known.oneEarbud.takeOut":
    "Take both earbuds out of the case and wait a moment. Studio then shows a battery level for each.",
  "reports2.known.oneEarbud.case":
    "Still only one? Put both in the case and close the lid for 10 seconds. Then take them out again.",
  "reports2.known.oneEarbud.lost":
    "Is the other one lost or broken? Then Studio can’t update this one.",

  "reports2.known.refused.title": "Is it your iPhone that won’t connect?",
  "reports2.known.refused.body":
    "Studio itself is connected right now. iPhones with a recent iOS version refuse some firmware versions of these replicas. Pairing again or a reset doesn’t change that.",
  "reports2.known.refused.lookUp":
    "Studio can tell you what there is for your exact version: a fix, a test build, an update from the maker, or nothing yet.",

  "reports2.known.appleMode.title": "Apple mode is off on your earbuds",
  "reports2.known.appleMode.body":
    "An iPhone may then show the model and serial number as “Unknown” and leave out features such as Live Translation.",
  "reports2.known.appleMode.check":
    "Open “Device” and run the iPhone check. It tells you whether Studio can turn on Apple mode for your version.",

  "reports2.known.iphoneUpdate.title": "Updates need a computer or an Android phone",
  "reports2.known.iphoneUpdate.body":
    "Studio doesn’t update earbuds from an iPhone or iPad. The connection there can stop in the middle of an update.",

  "reports2.model.label": "Which earbuds are they?",
  "reports2.model.choose": "Choose your earbuds",
  "reports2.model.unsure": "I’m not sure",
  "reports2.model.unlisted": "Not in this list",
  "reports2.model.need": "Choose your earbuds, or “I’m not sure”.",
  "reports2.model.shopName": "What did the shop call them?",
  "reports2.model.otherBrand":
    "Studio only connects to AirPods replicas with certain chips. For earbuds of another brand, use the app of their maker.",

  "reports2.shot.add": "Add a screenshot or photo",
  "reports2.shot.drop": "Drop the image here",
  "reports2.shot.paste": "You can also paste an image or drop it here.",

  "reports2.failed.inboxFull":
    "Our inbox is full for today. That is not your fault. Try again tomorrow.",
  "reports2.failed.dailyLimit":
    "Your network has sent as many reports as we accept in one day. You can send more tomorrow.",
  "reports2.failed.keepCopy":
    "Copy or download the report now. It is gone when you close this page. You can post the copy in the AirReps Discord or on r/AirReps. It leaves out your contact details.",
  "reports2.stopped.nothing": "Stopped. Nothing was sent.",
  "reports2.stopped.maybe":
    "Stopped. The report may already have reached us. If you send it again, we may get it twice.",

  "reports2.sent.remembered":
    "This browser remembers the report. To see what became of it, open “Report a problem” again and choose “Your reports”. Studio asks our server now and then for news. It sends only the ID of the report and its key.",
  "reports2.sent.noScreenshot":
    "The report arrived, but the server had no room for the image. Keep the image in case we ask for it.",
  "reports2.sent.noDump": "The report arrived, but the server had no room for the start-up data.",
  "reports2.sent.noMeasurement":
    "The report arrived, but the server had no room for the measurement. Save it as a file in case we ask for it.",
  "reports2.measurement.label": "Include the measurement of the two devices test",
  "reports2.measurement.hint":
    "A text file of {size}: what the earbuds sent and what you noted. Lines: {n}. It holds no name, address or serial number.",
  "reports2.measurement.show": "Read the measurement",
  "reports2.measurement.aria": "The measurement as it will be sent",

  "reports2.mine.title": "Your reports",
  "reports2.mine.open": "See what became of them",
  "reports2.mine.news": "There is news",
  "reports2.mine.new": "News",
  "reports2.mine.newsButton": "Report a problem. There is news about a report you sent.",
  "reports2.mine.intro": "Sent from this browser in the last {days} days.",
  "reports2.mine.checking": "Checking for news…",
  "reports2.mine.checkFailed":
    "Studio could not reach the report server. This is the last known state.",
  "reports2.mine.empty": "There are no reports in this list.",
  "reports2.mine.sentOn": "Sent {date}",
  "reports2.mine.remove": "Remove {id} from this list",
  "reports2.mine.removed": "Removed from this list: {id}",
  "reports2.mine.moreDetails": "Send more details",

  // What we ask, and the form for the answer
  "reports2.ask.model": "Which earbuds are they? The product name from the shop helps most.",
  "reports2.ask.phone": "Which phone or computer do you use, and which browser?",
  "reports2.ask.steps": "What did you do, step by step, and what happened then?",
  "reports2.ask.newest": "Reload this page to get the newest Studio. Does it still happen?",
  "reports2.ask.screenshot": "Can you add a screenshot, or a photo of what you see?",
  "reports2.ask.firmware":
    "A fix for your version can only be built from its firmware. Can you send it to us? Close this window and connect the headset if it isn’t connected. Then send more details with “Include the firmware of this headset” ticked.",
  "reports2.more.about": "About your report {id}",
  "reports2.more.label": "Your answer",
  "reports2.more.hint": "A few words are enough. You can write in your own language.",
  "reports2.more.need": "Write your answer first. A few words are enough.",

  "reports2.state.received": "Received",
  "reports2.state.receivedBody": "We have your report.",
  "reports2.state.looking": "We are looking at it",
  "reports2.state.lookingBody": "We are looking for the cause.",
  "reports2.state.needsAnswer": "Needs more details",
  "reports2.state.needsAnswerBody": "We need more details from you to go on.",
  "reports2.state.answered": "You sent more details",
  "reports2.state.answeredBody": "The details are a separate report in this list.",
  "reports2.state.fixed": "Fixed",
  "reports2.state.fixedHereBody":
    "Fixed in Studio {version}. You have that version or a newer one. If it still happens, send a new report.",
  "reports2.state.fixedLaterBody":
    "Fixed in Studio {version}. Once that version is out, reload this page to get it.",
  "reports2.state.closed": "Closed",
  "reports2.state.closedBody":
    "We are done with this report. If the problem is still there, send a new one.",
  "reports2.state.gone": "Deleted",
  "reports2.state.goneBody": "The server no longer has this report.",
} as const;
