/** Connecting: the start page, the step-by-step help, getting back after a drop, and its errors. */
export const CONNECT2_EN = {
  // Start page
  "connect2.otherEarbuds": "Use other earbuds",
  "connect2.allTips": "All tips",
  "connect2.otherWays": "Other ways to connect",
  "connect2.browserList": "Use the browser’s list",
  "connect2.bleRare":
    "Bluetooth LE rarely works with these earbuds on this device. Try it only when nothing else works.",
  "connect2.iosWhatWorks":
    "On an iPhone or iPad you can change settings and sound. Firmware updates need a computer or an Android phone.",
  "connect2.firefoxNew":
    "Studio has not been tested with Firefox yet. Firefox first asks you to add a site permission, and its list may leave your earbuds out. Chrome or Edge is the safe choice, above all for firmware.",
  "connect2.firefoxTooOld":
    "This Firefox can’t list Bluetooth earbuds for Studio. To connect, open Studio in Chrome or Edge. Sound and Firmware open in any browser.",
  "connect2.barOffline": "Not connected.",
  "connect2.bridgeRunning": "Ready. The Bridge is running on this Mac.",
  "connect2.headsetOnTitle": "Turn your headset on",
  "connect2.headsetOnBody": "Keep it on and close by while you connect.",
  "connect2.bridgeWillAsk":
    "Your browser may ask whether this page can use other apps on this device. Press “Allow”, so Studio can reach the Bridge on this Mac.",

  // Which earbuds, on a Mac
  "connect2.macAskTitle": "Which ones look like yours?",
  "connect2.macAskBody": "On a Mac they connect in different ways.",
  "connect2.macPro": "AirPods Pro",
  "connect2.macMax": "AirPods Max",
  "connect2.macOther": "Other AirPods",
  "connect2.macUnsure": "Not sure",

  // While connecting
  "connect2.stageChoosing": "Pick your earbuds in the list your browser shows.",
  "connect2.stageOpening": "Opening the connection",
  "connect2.stageReading": "Reading your earbuds",
  "connect2.stageAllow": "Press “Allow” when your browser asks about other apps on this device.",
  "connect2.stageWaking": "Waking the earbuds. This can take half a minute.",
  "connect2.stageIosSlow": "Still trying. Keep both earbuds in the case with the lid open.",

  // Connected, lost, back again
  "connect2.toastConnected": "Connected to {name}",
  "connect2.toastBack": "{name}: connected again",
  "connect2.toastDemo": "Demo earbuds connected",
  "connect2.lostTitle": "The connection was lost",
  "connect2.lostFrom": "The connection to {name} was lost",
  "connect2.siriDropTitle": "The earbuds are reconnecting",
  "connect2.siriDropBody":
    "Switching “Hey Siri” does that. The change is saved, and Studio connects again by itself.",
  "connect2.lostEarbuds": "Take both earbuds out of the case, then connect again.",
  "connect2.lostHeadset":
    "Check that the headset is turned on and close to you, then connect again.",
  "connect2.lostIos": "Put both earbuds in the case, leave the lid open and connect again.",
  "connect2.lostDemo": "The demo ended.",
  "connect2.iosWorkedTitle": "Connected, after a few tries",
  "connect2.iosWorkedBody": "What did you do differently this time? Your answer helps other iPhone owners.",
  "connect2.iosWorkedTell": "Tell us",
  "connect2.reconnecting": "Reconnecting",
  "connect2.reconnectingTo": "The connection was lost. Studio is trying to get back to {name}.",
  "connect2.reconnectingHead": "Reconnecting to {name}",
  "connect2.gaveUp":
    "Studio could not get back to {name}. Take both earbuds out of the case, then press “Connect again”.",
  "connect2.gaveUpHeadset":
    "Studio could not get back to {name}. Check that the headset is turned on and close to you, then press “Connect again”.",
  "connect2.stopReconnecting": "Stop reconnecting",
  "connect2.disconnectLocked":
    "Disconnecting now would stop the update partway. Cancel the update first.",

  // Step-by-step help
  "connect2.doneAgain": "Done, connect again",
  "connect2.next": "I already did that",
  "connect2.previous": "Previous step",
  "connect2.noPickTitle": "No earbuds were picked",
  "connect2.nothingChanged": "Nothing was changed on your earbuds.",
  "connect2.listAgain": "Open the list again",
  "connect2.askListTitle": "Were your earbuds in the list?",
  "connect2.askListBody": "Look for their Bluetooth name. Your answer decides what to try next.",
  "connect2.askListHuilian": "Huilian earbuds are called “StarFun BLE” in the list.",
  "connect2.askListNo": "No, they were missing",
  "connect2.askListYes": "Yes, they were there",
  "connect2.tryChannel": "Try the other channel",
  "connect2.reload": "Reload this page",
  "connect2.unlikelyTitle": "These earbuds most likely do not work with Studio",
  "connect2.unlikelyBody":
    "Studio can talk to earbuds with a TigerBuilder, Huilian, HR or Bluetrum chip. Yours have shown no sign of one:",
  "connect2.unlikelyCheck":
    "Look at the shop’s page to be sure. It may name the chip, for example TB or Huilian. Real AirPods do not work with Studio either.",
  "connect2.signSilent": "The connection opened, but nothing answered.",
  "connect2.signNoTbEntry": "The list of TigerBuilder earbuds was closed without a choice.",
  "connect2.signOtherAiroha": "In one attempt an Airoha chip answered, but not the way TigerBuilder earbuds do.",
  "connect2.signNotListed":
    "They were not in the browser’s list, not even after you paired them again.",
  "connect2.signBridgeSilent": "The Bridge reached them, but nothing answered.",
  "connect2.signBridgeEmpty":
    "They are connected to this Mac, but the Bridge finds nothing to talk to.",
  "connect2.signNoService": "The device you picked does not offer a connection Studio knows.",
  "connect2.seeModels": "See supported earbuds",
  "connect2.sendDetails": "Send the details",
  "connect2.keepTrying": "Keep trying",
  "connect2.endTitle": "Those were all the steps for this device",
  "connect2.endBody":
    "Send a report so we can look into it. It already contains what you tried and how it failed.",
  "connect2.startOver": "Go through the steps again",
  "connect2.handoffTitle": "Use another device",
  "connect2.handoffBody":
    "Chrome or Edge on a computer, or Chrome on an Android phone, is the reliable way. Send the link there.",

  // What each step is called
  "connect2.tPair": "Connect them in the Bluetooth settings",
  "connect2.tRepair": "Forget them and pair again",
  "connect2.tOldDevices": "Remove devices you no longer use",
  "connect2.tRestart": "Force-stop your browser",
  "connect2.tPick": "Pick the right entry",
  "connect2.tApps": "Close the maker’s app on your phone",
  "connect2.tBusy": "Close what else may be using them",
  "connect2.tOut": "Take both earbuds out",
  "connect2.tOther": "Try the other entry",
  "connect2.tFullList": "Use the list with all earbuds",
  "connect2.tWrong": "Check what you picked",
  "connect2.tPairingMode": "Put both in the case, lid open",
  "connect2.tSerial": "Use “Connect earbuds” instead",
  "connect2.tPerms": "Allow nearby devices",
  "connect2.tHr": "Are they HR earbuds?",
  "connect2.tCase": "Put both in the case, lid open",
  "connect2.tTakeOut": "Take them out and try right away",
  "connect2.tClose": "Keep them awake and close by",
  "connect2.tWiden": "Open the full list",
  "connect2.tMacBrowser": "Allow Bluetooth for your browser",
  "connect2.tMacBle": "Try Bluetooth LE",
  "connect2.tMacConnect": "Connect them to this Mac",
  "connect2.tBridgeRestart": "Restart the Bridge",
  "connect2.tTerminal": "Allow Bluetooth for Terminal",
  "connect2.tOtherDevices": "Turn off Bluetooth on your other devices",
  "connect2.tCharge": "Charge them first",
  "connect2.tBluefy": "Allow Bluetooth for Bluefy",
  "connect2.tRestartBluefy": "Close Bluefy and open it again",

  // The link dropped while connecting
  "connect2.droppedTitle": "The connection was lost",
  "connect2.droppedSummary":
    "The connection opened, but it was lost before Studio had read your earbuds.",
  "connect2.droppedAwake": "Keep the earbuds out of the case and close to this device while Studio connects.",
  "connect2.droppedOtherDevice":
    "Another phone or computer may be using them. Turn its Bluetooth off for a moment, then try again.",
  "connect2.droppedCharge":
    "An almost empty battery can end the connection. Charge the earbuds for ten minutes, then try again.",

  // Known earbuds that are somewhere else right now
  "connect2.awayTitle": "Your earbuds are not connected to this device",
  "connect2.awaySummary":
    "They may be in the case, or connected to another phone or computer.",

  // iPhone and iPad
  "connect2.iosNoListTitle": "Bluefy did not open its list",
  "connect2.iosNoListSummary":
    "It ended the search at once, so there was nothing to choose from. Your earbuds are not the problem.",
  "connect2.iosRefusedTitle": "Bluefy refused the connection",
  "connect2.iosRefusedSummary":
    "An earlier try on this page ended before the earbuds answered. Bluefy has refused new ones since. It may help to load the page again.",
  "connect2.iosNoServiceSummary":
    "Bluefy reached a device, but did not find the connection Studio needs. It may be something else from the list. It also happens with the right earbuds, and one owner got in after several tries.",
  "connect2.iosSilentSummary":
    "The connection opened, but the earbuds didn’t answer in a way Studio knows. So far that has happened with HR earbuds on an iPhone.",
  "connect2.iosReload": "Load this page again and try once more.",
  "connect2.iosAllowBluefy":
    "Check that Bluetooth is on. Then open Settings → Apps → Bluefy on your iPhone or iPad and allow Bluetooth. Before iOS 18, Bluefy is directly in Settings.",
  "connect2.iosRestartBluefy": "Close Bluefy completely, open it again and come back to this page.",

  // The Bridge on a Mac
  "connect2.bridgeMissingTitle": "The Bridge is not running yet",
  "connect2.bridgeFoundTitle": "The Bridge is running now",
  "connect2.bridgeFoundSummary":
    "Check that your earbuds are connected to this Mac, then connect through the Bridge.",
  "connect2.bridgeBlockedTitle": "Your browser blocks the way to the Bridge",
  "connect2.bridgeBlockedSummary":
    "This page may not use other apps on this Mac, so Studio can’t tell whether the Bridge is running.",
  "connect2.bridgeBlockedStep1": "Press the icon to the left of the address and open the site settings.",
  "connect2.bridgeBlockedStep2":
    "Allow access to apps on this device. Some versions call it “local network access”.",
  "connect2.bridgeBlockedStep3": "Come back here and reload this page.",
  "connect2.bridgeNoBtTitle": "The Bridge can’t use Bluetooth",
  "connect2.bridgeNoBtSummary":
    "The Bridge is running, but Bluetooth is turned off or macOS does not let Terminal use it.",
  "connect2.macBtTerminal":
    "Open System Settings → Privacy & Security → Bluetooth and turn Terminal on.",
  "connect2.macRepair":
    "Open System Settings → Bluetooth, forget the earbuds and pair them again. Then the Mac asks them again what they can do.",
  "connect2.bridgeOtherChannel":
    "Your earbuds have more than one Bluetooth channel. This one did not work, so let Studio try the next one.",

  // Shown under Technical details
  "connect2.errNotSecure": "Studio can only connect on a secure page. Open it with https in the address.",
  "connect2.errNoSerial": "This browser cannot open a serial connection (Web Serial).",
  "connect2.errNoBluetooth":
    "This browser has no Web Bluetooth. In Brave you have to turn it on first: {flag}",
  "connect2.errPortOpen": "The browser could not open the Bluetooth port: {error} (service: {service})",
  "connect2.errHandshake": "None of the four chip families answered.\n{details}",
  "connect2.errLinkLost": "The Bluetooth connection was lost.",
  "connect2.errBridgeNotRunning": "Nothing answers where the Bridge listens on this Mac (127.0.0.1:47321).",
  "connect2.errBridgeBlocked": "The browser blocked the connection to the Bridge on this Mac (127.0.0.1:47321).",
  "connect2.errBridgeSilent": "The Bridge did not answer in time.",
  "connect2.errBridgeNoDevices": "The macOS Bridge is running, but no connected AirPods replicas were found.",
  "connect2.bridgeNoEntry":
    "A Bluetooth audio device is connected to this Mac, but the Bridge can’t talk to it.",
  "connect2.errBridgeOther": "The macOS Bridge found other earbuds, but not the ones that were connected before.",
  "connect2.errCancelled": "The connection was cancelled.",
  "connect2.errBleDropped": "The Bluetooth LE connection was lost while it was being set up.",
  "connect2.errBleTimeout": "The earbuds did not answer within {seconds} seconds.",
  "connect2.errBleListClosed": "The device list closed without a usable device (Bluefy code {code}).",
  "connect2.errNoGatt": "The device you picked does not offer a Bluetooth LE connection.",
  "connect2.errBleInUse": "This Bluetooth LE device is already in use.",
  "connect2.errBleConnect": "The Bluetooth LE connection failed: {error}",
  "connect2.errBleNoService":
    "The device you picked does not offer a connection Studio knows: {error}",
  "connect2.errBleWrite":
    "Bluetooth LE did not accept the data (code {code}). Close other apps that use the earbuds, then connect again.",
  "connect2.errBattery": "Studio could not read the battery",
  "connect2.errOtherFamily": "This setting needs {family} earbuds.",
} as const;
