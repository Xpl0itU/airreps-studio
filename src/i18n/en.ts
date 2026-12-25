import { CONNECT2_EN } from "./parts/connect2.en";
import { CONTROLS2_EN } from "./parts/controls2.en";
import { DEVICE_EN } from "./parts/device.en";
import { FIRMWARE2_EN } from "./parts/firmware2.en";
import { FLASH_EN } from "./parts/flash.en";
import { HELP_EN } from "./parts/help.en";
import { HOME_EN } from "./parts/home.en";
import { OFFLINE_EN } from "./parts/offline.en";
import { REPORT_EN } from "./parts/report.en";
import { REPORTS2_EN } from "./parts/reports2.en";
import { SETUPS_EN } from "./parts/setups.en";
import { SHELL_EN } from "./parts/shell.en";
import { SOUND_EN } from "./parts/sound.en";
import { SOUNDS_EN } from "./parts/sounds.en";

/** English is the source of every text and the fallback for a missing translation. */
export const EN = {
  // Common / shared
  "common.left": "Left",
  "common.right": "Right",
  "common.case": "Case",
  "common.headphones": "Headphones",
  "common.primary": "Primary",
  "common.partner": "Partner",
  "common.headset": "Headset",
  "common.copy": "Copy",
  "common.copied": "Copied",
  "common.cancel": "Cancel",
  "common.close": "Close",
  "common.checking": "Checking…",
  "common.connecting": "Connecting…",
  "common.reading": "Reading…",
  "common.dismiss": "Dismiss",
  "common.write": "Write",
  "common.read": "Read",
  "common.all": "All",
  "common.off": "Off",
  "common.unknown": "unknown",
  "common.notReported": "Not reported",
  "common.notSupported": "Not supported",
  "common.clipboardBlocked": "Clipboard blocked",

  // Chipset display names
  "chipset.tigerbuilder": "TigerBuilder",
  "chipset.huilian": "Huilian",
  "chipset.hr": "HR",
  "chipset.tbFull": "TigerBuilder · YFY",
  "chipset.hlFull": "Huilian · StarFun",
  "chipset.hrFull": "HR · BullSuper",
  "chipset.bluetrum": "Bluetrum",
  "chipset.btFull": "Bluetrum · SPP",

  // Header & navigation
  "header.homeAria": "AirReps Studio home",
  "header.connected": "Connected",
  "header.compatibleModels": "Compatible models",
  "header.languageAria": "Language switcher",

  // Tabs
  "tabs.sectionsAria": "Sections",
  "tabs.controls": "Controls",
  "tabs.firmware": "Firmware",
  "tabs.lab": "Advanced Lab",
  "tabs.fotaLockHint": "Finish or cancel the firmware update first",
  "tabs.needsDeviceTitle": "{tab} needs your earbuds",
  "tabs.needsDeviceBody": "Connect them to use this page. Sound and Firmware also open without earbuds.",

  // Footer
  "footer.disclaimer":
    "AirReps Studio · built by the AirReps community. Not affiliated with Apple, Airoha, FlyCC, StarFun, BullSuper or Bluetrum.",
  "footer.sourceOnGithub": "Source on GitHub",
  "footer.version": "Version {version}",

  // Connect Panel (Home)
  "connect.supportedChipsetsAria": "Supported chipsets",
  "connect.supports": "Supports",
  "connect.headlineTop": "Your AirReps,",
  "connect.headlineAccent": "fully unlocked.",
  "connect.subtitle":
    "Bring back the iPhone popup, tune the sound, change what taps do and update your replica AirPods.",
  "connect.connectEarbuds": "Connect earbuds",
  "connect.browseFirmware": "Browse firmware",
  "connect.readyInBrowser": "Ready in this browser. Nothing to install.",
  "connect.readyInBleBrowser":
    "Ready for TigerBuilder earbuds. Huilian earbuds have not been tested this way yet. HR and Bluetrum earbuds need Chrome or Edge on a computer or an Android phone.",
  "connect.unsupportedBrowser":
    "Open Studio in Chrome or Edge on a computer or an Android phone to connect. Sound and Firmware open in any browser.",
  "connect.iosBluefyTitle": "No computer? Try Bluefy on iPhone / iPad",
  "connect.couldntConnect": "Couldn’t connect",
  "connect.connectBle": "Connect via BLE (Beta)",
  "connect.connectBridge": "Connect via macOS Bridge",
  "connect.bridgeTitle": "Start the AirReps macOS Bridge",
  "connect.copiedCmd": "Copied command",
  "connect.copyCmd": "Copy command",
  "connect.chooseBridgeTitle": "Which earbuds do you want to connect?",
  "connect.beforeYouConnect": "Before you connect",
  "connect.cantFindBuds": "Can’t find your earbuds?",
  "connect.helpBody":
    "Studio finds out by itself which chip your earbuds have. These are the ways to reach them from here.",
  "connect.helpMac":
    "On a Mac the Bridge also reaches earbuds the browser can’t open, such as Huilian and some TigerBuilder ones.",
  "connect.filterTbOnly": "Show TigerBuilder only",
  "connect.bleTipMac":
    "BLE tip (macOS): disconnect your earbuds in Bluetooth settings (or open the lid in pairing mode) so they show up in Chrome’s BLE picker.",
  "connect.step1Title": "Pair with your computer",
  "connect.step1Body": "Connect your earbuds in Bluetooth settings first.",
  "connect.step2Title": "Take both earbuds out",
  "connect.step2Body": "Keep them out while you connect. AirPods Max: switch them on.",
  "connect.step3Title": "Close the companion app",
  "connect.step3Body": "Quit FlyCC, StarFun or BullSuper on your phone.",

  // Connect guidance: platform- and transport-specific next steps chosen by
  // lib/connectGuidance.ts. Kept together in one block on purpose.
  "guide.pickerTitle": "Earbuds not in the list?",
  "guide.whatToTry": "What to try",
  "guide.otherOptions": "Other things to try",
  "guide.details": "Technical details",
  "guide.tryAgain": "Try again",
  "guide.stepBudsOut":
    "Take both earbuds out of the case so they stay awake and linked to each other. Switch AirPods Max on.",
  "guide.stepCloseApps":
    "Close FlyCC / StarFun / BullSuper on your phone, or switch the phone’s Bluetooth off for a moment. Only one app can talk to the earbuds at a time.",
  "guide.phoneCloseApps":
    "Close FlyCC, StarFun and BullSuper on this phone, but leave its Bluetooth on. Only one app can talk to the earbuds at a time.",
  "guide.genericSummary":
    "The connection attempt failed before Studio could talk to the earbuds. Nothing was changed on them.",
  "guide.handshakeSummary":
    "The connection opened, but the earbuds did not answer as TigerBuilder, Huilian, HR or Bluetrum, so nothing was changed on them.",
  "guide.handshakeWrongDevice":
    "Check that you picked your earbuds and not another Bluetooth device.",
  "guide.tryOtherEntry":
    "Are your earbuds in the list more than once? Pick the other one. Only one of them answers Studio.",
  // The standard serial entry (0x1101) was opened and stayed silent
  "guide.standardEntrySummary":
    "Your earbuds connected but did not answer. They may be in the list twice, and only one of the two answers. Nothing was changed on them.",
  "guide.standardEntryTb":
    "Press Show TigerBuilder only and pick your earbuds in that list. Not in it? Then close it, and Studio shows the next step.",
  "guide.unknownChip":
    "Still nothing? Then they are probably genuine AirPods, or use a chip Studio can’t talk to, which is common in very cheap copies.",
  "guide.tbListSummary":
    "This list only shows earbuds with a TigerBuilder chip. Nothing was changed on your earbuds.",
  "guide.tbListEmpty":
    "Connected, but not in that list? Then they most likely have another chip. Press Connect earbuds: that list shows all of them.",
  "guide.unsupportedSummary": "This browser cannot connect to earbuds.",
  "guide.useChromeEdge":
    "Open Studio in Chrome or Edge on a computer or an Android phone.",
  // The browser has the API but ended the request before a list could open
  "guide.noListTitle": "Your browser didn’t show the device list",
  "guide.noListSummary":
    "It ended the search right away, so there was nothing to choose from. Your earbuds are not the problem, and nothing was changed on them.",
  "guide.noListChromeAndroid":
    "Open Studio in Google Chrome. Some Android browsers, such as Yandex Browser, don’t show this list.",
  "guide.noListChrome":
    "Open Studio in Google Chrome or Microsoft Edge. Some other browsers don’t show this list.",
  "guide.noListSettings":
    "Already in Chrome or Edge? Open the site settings from the icon next to the address, make sure Bluetooth and serial ports aren’t blocked for this page, and reload it.",
  // macOS: every browser-side failure leads to the Bridge
  "guide.macPickerTitle": "Earbuds not in the list? Use the macOS Bridge",
  "guide.macPickerSummary":
    "On a Mac the browser’s list often leaves replicas out, and macOS keeps the browser away from the right Bluetooth channel on many of them. The Bridge, a small helper that runs on this Mac, gets around both.",
  "guide.macPortSummary":
    "macOS did not let the browser open the Bluetooth channel of your earbuds. That happens with many replicas on a Mac. The Bridge, a small helper that runs on this Mac, gets around it.",
  "guide.macHandshakeSummary":
    "The port opened but the earbuds never answered, so nothing was changed on them. On a Mac this usually means macOS gave the browser the wrong Bluetooth channel. The Bridge, a small helper that runs on this Mac, opens the right one.",
  "guide.macBleSummary":
    "Bluetooth LE did not find or reach the earbuds. On a Mac the Bridge is more reliable: it is a small helper that talks to earbuds already connected to macOS.",
  "guide.macGenericSummary":
    "On a Mac, the most reliable way to connect is the Bridge, a small helper that runs on this Mac.",
  "guide.macBtPermission":
    "If the list says Bluetooth is off or not allowed, open System Settings → Privacy & Security → Bluetooth, switch your browser on, then quit and reopen the browser.",
  "guide.macBleAlt":
    "No Terminal? Try Connect via BLE (Beta): first disconnect the earbuds in macOS Bluetooth settings (or open the lid in pairing mode) so they show up in the Bluetooth LE list. It works with TigerBuilder earbuds. Huilian earbuds have not been tested this way yet. HR and Bluetrum earbuds can’t connect this way.",
  "guide.bridgeWhy":
    "macOS stops browsers from opening the right Bluetooth channel on many of these earbuds. The Bridge is a small helper that runs only on this Mac and passes the Bluetooth data to this page.",
  "guide.bridgeReady":
    "The macOS Bridge (v{version}) is already running on this Mac. Connect through it.",
  "guide.bridgeUpdateTitle": "Update the macOS Bridge",
  "guide.bridgeOutdated":
    "The Bridge running on this Mac is an old version (v{version}). Older versions can open the wrong Bluetooth channel. v{latest} fixes that.",
  "guide.bridgeUpdateStep":
    "In the Terminal window where it is running, press Ctrl+C to stop it. Then paste this command:",
  "guide.bridgeStep1":
    "Connect the earbuds in macOS Bluetooth settings. Take both out of the case, or switch your AirPods Max on.",
  "guide.bridgeStep2":
    "Open Terminal (press ⌘ Space, type Terminal, press Return) and paste this command:",
  "guide.bridgeStep3":
    "Leave that Terminal window open. If macOS asks whether Terminal may use Bluetooth, choose Allow.",
  "guide.bridgeStep4":
    "Come back to this page and press Connect via macOS Bridge.",
  "guide.bridgeNoDevicesSummary":
    "The Bridge is running, but it found no earbuds connected to this Mac.",
  "guide.bridgeNoDevicesStep":
    "Open System Settings → Bluetooth and connect the earbuds there. They must show as Connected.",
  "guide.bridgeOtherChipStep":
    "Already shown as Connected, and still not found? Then they most likely use a chip Studio can’t talk to, which is common in very cheap copies.",
  "guide.bridgeFailedSummary":
    "The Bridge could not open a working connection to the earbuds. Nothing was changed on them.",
  "guide.bridgeRestartStep":
    "In the Terminal window press Ctrl+C to stop the Bridge, run the command again, then retry.",
  // Windows / Linux over Web Serial
  "guide.winPickerSummary":
    "This list only shows earbuds that Windows has paired and connected. Nothing was changed on your earbuds.",
  "guide.winPair":
    "Open Windows Settings → Bluetooth & devices and pair or connect the earbuds there. Wait until they show as Connected, with both earbuds out of the case.",
  "guide.winRepair":
    "In Windows Bluetooth settings choose Remove device, pair the earbuds again, then close and reopen the browser. This also helps when the list stays empty (“No compatible devices found”).",
  "guide.linuxPickerSummary":
    "This list only shows earbuds that are paired and connected in this computer’s Bluetooth settings. Nothing was changed on your earbuds.",
  "guide.linuxPair":
    "Pair or connect the earbuds in your system’s Bluetooth settings and wait until they show as Connected, with both earbuds out of the case.",
  "guide.linuxRepair":
    "Remove the earbuds in your Bluetooth settings, pair them again, then close and reopen the browser. This also helps when the list stays empty.",
  // Android Chrome over Web Serial: the list holds only what the phone is connected to
  "guide.androidPickerSummary":
    "This list only shows earbuds that are connected in this phone’s Bluetooth settings. Nothing was changed on your earbuds.",
  "guide.androidPair":
    "Open Android’s Bluetooth settings and pair or connect the earbuds there. Wait until they show as Connected, with both earbuds out of the case.",
  "guide.androidRepair":
    "Forget the earbuds in Android’s Bluetooth settings, pair them again, then close and reopen the browser. This also helps when the list stays empty.",
  "guide.androidOtherChip":
    "Connected in Android’s Bluetooth settings, and the list is still empty? Then they may be genuine AirPods, or use a chip Studio can’t talk to, which is common in very cheap copies.",
  "guide.androidBleConnectSummary":
    "The Bluetooth LE connection did not complete. Nothing was changed on your earbuds. On Android, Connect earbuds is the way that works best.",
  "guide.androidPortBusy":
    "Close anything else that may be using the earbuds: other Studio tabs or browsers, and FlyCC / StarFun / BullSuper on this phone.",
  "guide.androidSerialAlt":
    "Connect earbuds is faster and more reliable. Connect the earbuds in Android’s Bluetooth settings first.",
  "guide.pickEntry":
    "In the browser’s list, pick the entry with your earbuds’ Bluetooth name. Is it there twice? Try one, then the other. Only one of them answers. The long number tells them apart: with a TigerBuilder chip it is the one that ends in 0099-aabbccddeeff.",
  "guide.portOpenSummary":
    "The browser found the earbuds but could not open the connection to them. Nothing was changed on them.",
  "guide.portBusy":
    "Close anything else that may be using the earbuds: other Studio tabs or browsers on this computer, and FlyCC / StarFun / BullSuper on your phone.",
  // Bluetooth LE (Web Bluetooth)
  "guide.blePickerSummary":
    "The Bluetooth LE list shows every device nearby. Entries called “Unknown or unsupported device” are devices that do not broadcast a name, so there is no telling which is which.",
  "guide.bleStepName":
    "Look for your earbuds’ own Bluetooth name. The list keeps scanning while it is open, so give it a few seconds.",
  "guide.bleStepPairingMode":
    "Not there? Put the earbuds in pairing mode (both earbuds in the case, lid open) and open the list again. If they still do not appear, disconnect them in this device’s Bluetooth settings and try once more.",
  "guide.bleStepChipsets":
    "Connect via BLE works with TigerBuilder earbuds. Huilian earbuds have not been tested this way yet. HR (BullSuper) and Bluetrum earbuds can’t connect this way: use Connect earbuds in Chrome or Edge on a computer or an Android phone.",
  "guide.serialAlt":
    "Connect earbuds is faster and more reliable once the earbuds are paired with this computer.",
  "guide.androidPerms":
    "Turn on Bluetooth and Location, and allow the browser to find nearby devices when Android asks.",
  "guide.androidBuds":
    "Take both earbuds out of the case and close FlyCC / StarFun on this phone.",
  "guide.iosBluefy":
    "On iPhone and iPad only the Bluefy browser can use Bluetooth. Safari and Chrome cannot.",
  "guide.iosNoSystemLink":
    "This page can’t use the iPhone’s own connection to the earbuds. Bluefy has to reach them separately, over Bluetooth LE.",
  // From one owner's tests in #60: in the open case they are found at once, just taken out
  // usually, after three minutes of wearing not at all. Disconnecting them in iOS didn't help.
  "guide.iosCaseFirst":
    "Put both earbuds in the case and leave the lid open before you connect. Bluefy can usually find them there, and for a short time after you take them out.",
  "guide.iosTakeOutNext":
    "Still nothing? Take both earbuds out of the case and try again right away. After a few minutes they usually can’t be found anymore.",
  "guide.iosPickName":
    "In Bluefy’s list, pick the row with the earbuds’ name, not an “Unknown” row, a Sonos speaker, a phone or genuine AirPods.",
  "guide.iosHrComputer":
    "HR (BullSuper) earbuds need a computer with Chrome or Edge.",
  "guide.iosFirmwareComputer":
    "Firmware updates are blocked on iPhone and iPad because Bluetooth LE can stall mid-flash. Use Chrome or Edge on a computer to update firmware.",
  "guide.iosUseComputer":
    "Still no connection? iPhone support is experimental and doesn’t work for everyone. Chrome or Edge on a computer is the reliable way.",
  "guide.iosNoBtBrowsers":
    "Safari, Chrome and Firefox on iPhone and iPad have no Bluetooth at all. Only Bluefy does.",
  "guide.iosNothingFoundSummary":
    "Bluefy closed its list without finding earbuds it could use. Earbuds usually show up only while they’re in the open case, and for a short time after you take them out.",
  "connect.iosPrepTitle": "Before you connect on iPhone or iPad",
  "connect.findBuds": "Find my earbuds",
  "connect.filteredHint": "Lists only devices that look like earbuds.",
  "connect.showAllDevices": "Show all devices",
  "connect.filteredMissed":
    "That list only showed devices that look like earbuds. If yours weren’t in it, open the full list and pick the row that isn’t a speaker, a phone or genuine AirPods.",
  "connect.iosGetBluefy": "Get Bluefy (free)",
  "connect.iosBluefyBody":
    "Safari and Chrome on iPhone can’t use Bluetooth. Install Bluefy, then open this link in it to change settings and sound. TigerBuilder earbuds work there. Huilian earbuds have not been tested there yet. Firmware updates need Chrome or Edge on a computer or an Android phone.",
  "connect.iosCopyLink": "Copy link",
  "connect.iosTileBudsTitle": "Earbuds in the case",
  "connect.iosTileBudsBody": "Both in, lid open",
  "connect.iosTileGenuineTitle": "Real AirPods away",
  "connect.iosTileGenuineBody": "Genuine AirPods in their case",
  "connect.iosTileTakeOutTitle": "Still nothing?",
  "connect.iosTileTakeOutBody": "Take them out and try again right away",
  "connect.iosTilePickTitle": "Pick the right row",
  "connect.iosTilePickBody": "Not your Sonos, phone or real AirPods",
  "connect.iosWhy": "Why these steps?",
  "connect.step1AndroidTitle": "Turn on Bluetooth",
  "connect.step1AndroidBody": "Allow nearby devices and Location when Android asks.",
  "connect.step1AndroidPairTitle": "Pair with this phone",
  "connect.step1AndroidPairBody": "Connect your earbuds in Android’s Bluetooth settings first.",
  "connect.step3AndroidBody": "Quit FlyCC, StarFun or BullSuper on this phone.",
  "tabs.mobileNavAria": "Studio sections",
  "guide.bleUnavailableSummary":
    "The browser could not use Bluetooth, so no device list was shown.",
  "guide.btOn": "Make sure Bluetooth is switched on.",
  "guide.btPermission":
    "Allow the browser to use Bluetooth in this device’s settings (on Android: the Nearby devices permission), and check the browser’s site settings for this page.",
  "guide.bleConnectSummary":
    "The earbuds were selected, but the Bluetooth LE connection did not complete. Nothing was changed on them.",
  "guide.bleKeepClose":
    "Keep the earbuds awake and close to this device, then try again.",
  "guide.bleNoServiceSummary":
    "The device you picked does not offer the TigerBuilder or Huilian control service. It may be a different Bluetooth device, or HR (BullSuper) or Bluetrum earbuds, which cannot connect over Bluetooth LE.",
  // Brave: Web Bluetooth is disabled by default
  "guide.braveTitle": "Brave has Web Bluetooth switched off",
  "guide.braveSummary":
    "Brave ships with the Web Bluetooth API disabled, so the device list cannot open. Your earbuds are fine. To switch it on:",
  "guide.braveProactiveSummary":
    "Brave ships with the Web Bluetooth API disabled, and this page cannot use Bluetooth right now. Switch it on before you connect:",
  "guide.braveStep1":
    "Open a new tab and go to {flag} (Brave does not let pages link to it, so use Copy address).",
  "guide.braveStep2": "Set “Web Bluetooth API” to Enabled, then press Relaunch.",
  "guide.braveStep3": "Come back to this page and connect again.",
  "guide.braveAltSerial": "Or skip all this: Connect earbuds works in Brave as it is.",
  "guide.braveAltBridge":
    "Or use Connect via macOS Bridge, which does not need Web Bluetooth.",
  "guide.braveAltOther":
    "Or open Studio in Chrome or Edge, where Web Bluetooth is on by default.",
  "guide.braveCopy": "Copy address",
  "guide.braveCopied": "Address copied",
  "guide.bleOffTitle": "Web Bluetooth is switched off in this browser",
  "guide.bleOffSummary":
    "This browser has the Web Bluetooth API disabled, so the device list cannot open. Your earbuds are fine.",

  // Device Hero
  "hero.huilianUnknownModel": "Huilian earbuds ({code})",
  "hero.huilianUnknownModelNoCode": "Huilian earbuds",
  "hero.hrUnknownModel": "HR earbuds ({code})",
  "hero.hrUnknownModelNoCode": "HR earbuds",

  // Models Drawer
  "models.title": "Compatible models",
  "models.intro":
    "Studio recognises these models when you connect them. It never changes anything on earbuds it does not recognise.",
  "models.statusSupported": "Supported",
  "models.statusBeta": "Beta",
  "models.statusPlanned": "Coming soon",
  "models.capPopup": "iOS popup",
  "models.capSerial": "Serial number",
  "models.capEq": "10-band EQ",
  "models.capEqSome": "10-band EQ (some firmware)",
  "models.capMultipoint": "Two devices at once",
  "models.capAnc": "Noise control",
  "models.capStem": "Stem gestures",
  "models.capFota": "Firmware updates",
  "models.capFindMe": "Find My Buds",
  "models.groupTbBlurb":
    "YFY firmware over Airoha RACE · must answer the 0x2100 settings channel",
  "models.groupHlBlurb":
    "StarFun 0xC0 protocol over SPP 0x1101 · must pass the LFSR handshake",
  "models.groupHrBlurb":
    "BullSuper AT protocol over SPP 0x1101 · serial numbers, ANC & sensors",
  "models.groupBtBlurb":
    "Bluetrum debug protocol over SPP 0x1101 · live EQ, ANC trims, call mic & dual-bud OTA",
  "models.footerNote":
    "Is your model missing? Try to connect it, then choose “Report a problem” and tell us which one you have. The report includes what your earbuds told Studio.",

  // QC Card Modal
  "qc.copySpecs": "Copy as text",
  "qc.copyImage": "Copy picture",
  "qc.downloadPng": "Save picture",
  "qc.demoNotice": "This is demo data. The card says so, so nobody can take it for a real pair.",
  "qc.savedToast": "Picture saved",
  "qc.imageCopied": "Picture copied. Paste it into your chat.",
  "qc.useDownloadInstead": "Save the picture instead.",
  "qc.specsCopied": "Text copied. Paste it into your chat.",

  // Controls Tab
  "controls.ancOff": "Off",
  "controls.ancOn": "ANC",
  "controls.transparency": "Transparency",
  "controls.adaptive": "Adaptive",
  "controls.wind": "Wind",
  "controls.windHint": "Wind mode works without noise cancelling.",

  "controls.popupTitle": "iPhone popup",
  "controls.popupIgnoredToast": "The popup setting did not change",
  "controls.popupIgnoredToastBody": "Firmware 865.10 does not store this setting. A patched version in Firmware does.",
  "controls.popupRejectedTitle": "The earbuds kept the old setting.",
  "controls.popupUnpatchedTitle": "Firmware 865.10 does not store this setting.",
  "controls.popupUnpatchedBody": "Studio can send the change, but the earbuds forget it. Install a patched 865.10 version or go back to 865.8 to use the switch.",
  "controls.openFirmwareUpdater": "Open Firmware",

  "controls.noiseControl": "Noise control",
  "controls.noiseControlMode": "Noise mode",
  "controls.ancNotSwitched": "Your earbuds did not switch to {label}",
  "controls.ancNotSwitchedInEar": "Put at least one earbud in your ear, or turn off “Pause when removed” in Listening and wearing.",
  "controls.ancNotSwitchedKept": "They kept their current noise mode.",
  "controls.adaptiveAnc": "Adaptive ANC",
  "controls.adaptiveAncDesc": "Adjusts noise cancelling to your surroundings.",
  "controls.vividTransparency": "Vivid Transparency",
  "controls.vividTransparencyDesc": "Lets in more of the outside, so voices sound more natural.",
  "controls.windNoise": "Wind noise reduction",
  "controls.windNoiseDesc": "Reduces wind noise from the outer microphones.",
  "controls.conversationAwareness": "Conversation Awareness",
  // Both share one state, but the iPhone isn't told about a change made here (#74).
  "controls.conversationAwarenessDesc": "Turns the volume down when you start talking. Your iPhone has its own switch for this and may not show a change you make here.",
  "controls.conversationAwarenessHlDesc": "Turns the volume down and makes voices clearer when you start talking.",
  "controls.conversationAwarenessHrDesc": "Turns the volume down when you start talking.",
  "controls.conversationAwarenessFailed": "Conversation Awareness did not change",
  "controls.conversationAwarenessKept": "This firmware kept the old setting.",
  "controls.personalizedVolume": "Personalized Volume",
  "controls.personalizedVolumeDesc": "Adjusts the volume to your surroundings.",
  "controls.loudSoundReduction": "Loud Sound Reduction",
  "controls.loudSoundReductionDesc": "Softens sudden loud sounds around you.",
  "controls.windSensitivity": "Strength of wind noise reduction",
  "controls.windSensLow": "Low",
  "controls.windSensMedium": "Medium",
  "controls.windSensHigh": "High",
  "controls.ancScene": "Noise cancelling type",
  "controls.ancSceneNotChanged": "The noise cancelling type did not change",
  "controls.ancSceneNotChangedBody": "Wear both earbuds, switch to ANC and try again. Some firmware does not allow this change.",
  "controls.ancSceneHint": "How the noise cancelling is tuned. Try which one suits your surroundings.",
  "controls.ancSceneDefault": "Standard",
  "controls.ancSceneDeep": "Deep",
  "controls.ancSceneBalanced": "Balanced",
  "controls.ancSceneMild": "Mild",
  "controls.ancSceneIndoor": "Indoor",
  "controls.ancSceneOutdoor": "Outdoor",

  "controls.multipoint": "Two devices at once",
  "controls.multipointDesc": "The earbuds stay connected to two devices, for example your phone and your laptop. This is not the automatic switching Apple has.",
  "controls.empAlwaysOn": "Always on",
  "controls.empBuiltInNotice": "This firmware always allows two or three devices at once. To add one, pair the earbuds in the Bluetooth settings of that device.",
  "controls.switchingSetupDesc": "One press turns on two devices at once and lets the earbuds switch by themselves.",
  "controls.setUpSwitching": "Set up both",
  "controls.empUnknownNotice": "This firmware does not say whether it can stay connected to two devices. The Bluetooth settings of your devices show which ones are connected.",
  "controls.switchingMode": "Switching between devices",
  "controls.smartEmp": "By itself",
  "controls.normalEmp": "After a pause",
  "controls.smartEmpHint": "The earbuds try to follow the device that starts playing.",
  "controls.normalEmpHint": "The earbuds stay with one device until you pause it.",

  "controls.remapCaveat": "Some firmware follows the press settings on your iPhone instead. If nothing changes here, set it in iPhone Settings › Bluetooth › your earbuds.",
  "controls.doubleTap": "Press twice",
  "controls.pressHold": "Press and hold",
  "controls.tripleTap": "Press 3 times",
  "controls.fiveTaps": "Press 5 times",
  "controls.actVoiceControl": "Siri or voice assistant",
  "controls.actPlayPause": "Play or pause",
  "controls.actNextTrack": "Next track",
  "controls.actPrevTrack": "Previous track",
  "controls.actAncTrans": "Noise mode: ANC, Transparency",
  "controls.actAncOffTrans": "Noise mode: ANC, Off, Transparency",
  "controls.actOffTransAdaptive": "Noise mode: Off, Transparency, Adaptive",
  "controls.actCycleAll4": "Noise mode: all four",
  "controls.actToggleGameMode": "Game mode on or off",

  "controls.spatialAudio": "Spatial audio",
  "controls.htHeadTracked": "Follows your head",
  "controls.htFixed": "Fixed",
  "controls.htBothBudsHint": "Wear both earbuds first. They ignore changes to spatial audio while one is out of your ear.",
  "controls.htNotSwitched": "Spatial audio didn’t switch to {label}",
  "controls.htNotSwitchedBody": "It is still set to {kept}. Put both earbuds in your ears and try again.",
  "controls.headGestures": "Answer calls with your head",
  "controls.headGesturesDesc": "Nod or shake your head to answer or decline a call.",
  "controls.gameMode": "Game mode",
  "controls.gameModeDesc": "Less delay between picture and sound.",
  "controls.inEarDetection": "Pause when removed",
  "controls.inEarDetectionDesc": "The music stops when you take an earbud out.",
  "controls.heySiri": "Hey Siri",
  "controls.heySiriDesc": "The earbuds listen for “Hey Siri”.",
  "controls.voiceWake": "Hey Siri",
  "controls.voiceWakeDesc": "The earbuds listen for “Hey Siri”.",
  "controls.caseChime": "Case sounds",
  "controls.caseChimeDesc": "The case makes a sound when you open or charge it. After a change, put both earbuds in the case once so the case knows about it.",
  "controls.autoSwitchLr": "Either earbud can lead",
  "controls.autoSwitchLrDesc": "You can use the left or the right earbud on its own.",
  "controls.touchOnlyWhenWorn": "Presses only while worn",
  "controls.touchOnlyWhenWornDesc": "Ignores presses while the earbud is not in your ear.",
  "controls.answerCallsWith": "Answer with",
  "controls.nodAccepts": "A nod",
  "controls.shakeAccepts": "A shake",
  "controls.otherMotionDeclines": "The other movement declines the call.",

  "controls.pressSensTiming": "How hard to press",
  "controls.pressSensDesc": "Higher % = more sensitive, so a lighter press is enough. The standard is 75%.",
  "controls.pressNotApplied": "{side}: the press setting did not change",
  "controls.pressNotAppliedBody": "The earbuds still report {value}%. Make sure both earbuds are connected, then try again.",
  "controls.light": "Light",
  "controls.firm": "Firm",
  "controls.pressSpeed": "Speed of repeated presses",
  "controls.pressSpeedHint": "How quickly the second and third press must follow.",
  "controls.pressHoldDuration": "How long to hold",
  "controls.speedDefault": "Standard",
  "controls.speedSlow": "Slow",
  "controls.speedSlowest": "Slowest",
  "controls.holdDefault": "Standard",
  "controls.holdShorter": "Shorter",
  "controls.holdShortest": "Shortest",
  "controls.hrUpdateFailed": "The setting did not change",

  // Hearing help, AirPods Max, in-ear sensor and HR settings
  "extras.hearingDesc": "Makes voices and quiet sounds around you louder, for each ear if you like. Works in Transparency.",
  "extras.hearingSplitLr": "Set each ear separately",
  "extras.hearingPutBothIn": "Put both earbuds in your ears to hear the changes.",
  "extras.hearingSwitchTrans": "Switch to Transparency",
  "extras.hearingConvBoost": "Conversation boost",
  "extras.hearingConvBoostDesc": "Focuses on the person in front of you.",
  "extras.hearingTuningProfile": "Sound character",
  "extras.hearingStrength": "How strong",
  "extras.hearingBalanced": "Balanced",
  "extras.hearingVocalRange": "Voices",
  "extras.hearingBrightness": "Bright",
  "extras.hearingSoft": "Soft",
  "extras.hearingMid": "Mid",
  "extras.hearingStrong": "Strong",
  "extras.hearingAmplification": "How loud",
  "extras.hearingBalance": "Left and right balance",
  "extras.hearingTone": "Tone",
  "extras.hearingAmbientNr": "Less background noise",
  "extras.hearingSofter": "Softer",
  "extras.hearingLouder": "Louder",
  "extras.hearingDarker": "Darker",
  "extras.hearingBrighter": "Brighter",
  "extras.hearingMax": "Max",
  "extras.inEarSensTitle": "How easily wearing is detected",
  "extras.endCallGesture": "End a call",
  "extras.hrAncStrength": "ANC strength",
  "extras.hrTransLevel": "Transparency strength",
  "extras.endCallOnce": "Press once",
  "extras.endCallTwice": "Press twice",
  "extras.endCallOnceDesc": "Press the stem once to hang up.",
  "extras.endCallTwiceDesc": "Press the stem twice to hang up, so a touch by accident does not end the call.",
  "extras.inEarSensDesc": "Higher values detect the ear more easily. The standard is {value}%.",
  "extras.lessSensitive": "Low",
  "extras.moreSensitive": "High",
  "extras.crownEyebrow": "Digital Crown direction",
  "extras.crownBackToFront": "Back to front",
  "extras.crownFrontToBack": "Front to back",
  "extras.crownDesc": "Turning it this way makes the sound louder.",
  "extras.ancBtnEyebrow": "Noise control button",
  "extras.ancBtnDesc": "The modes one press switches between.",
  "extras.maxStyleEyebrow": "Headphone colour",
  "extras.maxStyleAria": "The colour your iPhone shows in its pictures of the headphones.",
  "extras.hrKeepOneMode": "Keep at least one mode",
  "extras.hrKeepOneModeBody": "A long press needs a mode to switch to.",
  "extras.hrGentle": "Gentle",
  "extras.hrMaximum": "Maximum",
  "extras.hrSubtle": "Subtle",
  "extras.hrFullPassThrough": "Full",
  "extras.hrCycleModes": "Modes for press and hold",
  "extras.hrCycleDesc": "Holding the stem goes through the modes you tick here.",
  "extras.hrTapSens": "How hard to tap",
  "extras.hrSensDesc": "Higher values need a lighter press. If a change does nothing, put the earbuds in the case and take them out again.",
  "extras.hearingNotSaved": "The hearing settings were not saved",
  "extras.hearingEarA": "Main earbud",
  "extras.hearingEarB": "Second earbud",

  // Expert settings (TigerBuilder)
  "dsp.gainTitle": "Fine level",
  "dsp.gainDesc": "Makes ANC and Transparency a little stronger or weaker. Turn Transparency down by 2 to 4 dB if you hear a hiss.",
  "dsp.transGain": "Transparency",
  "dsp.ancGain": "ANC",
  "dsp.gainFailed": "The fine level was not saved",
  "dsp.latencyTitle": "Sound delay",
  "dsp.latencyDesc": "How long the earbuds wait before they play. Less delay suits games and videos, but the sound can break up sooner when your phone is far away. Pause and play again to hear a change.",
  "dsp.presetStock": "Standard",
  "dsp.presetLowLatency": "Low",
  "dsp.presetUltraGaming": "Lowest",
  "dsp.normalLatency": "Normal",
  "dsp.gameLatency": "In game mode",
  "dsp.latencyFailed": "The delay was not saved",
  "dsp.chimeTitle": "Chime volume",
  "dsp.chimeDesc": "How loud the earbuds’ own sounds are, for example when they connect. Switch the noise mode to hear the new level.",
  "dsp.chimeQuiet": "Quiet",
  "dsp.chimeLoud": "Loud",
  "dsp.chimeFailed": "The chime volume was not saved",
  "dsp.fitTitle": "Ear tip fit test",
  "dsp.fitDesc": "Checks whether the ear tips close well. Wear both earbuds.",
  "dsp.testingSeal": "Testing the fit…",
  "dsp.runFitTest": "Start the fit test",
  "dsp.fitExperimental": "This test is experimental. On some firmware it ended the Bluetooth connection and it may change a setting. Only start it if you can pair the earbuds again.",
  "dsp.fitRunAnyway": "Start anyway",
  "dsp.readAmbientWind": "Measure now",
  "dsp.goodSeal": "Good fit",
  "dsp.adjustFit": "Try another ear tip size",
  "dsp.notDetected": "Not detected",
  "dsp.fitStopped": "The fit test stopped",
  "dsp.envUnavailableBody": "Nothing to measure yet. Wear both earbuds and switch to ANC or Transparency.",
  "dsp.envFailed": "The microphones could not be read",
  "dsp.envLevel": "Noise level {level}",
  "dsp.ambientDb": "Microphone gain {db} dB",
  "dsp.windDetected": "Wind detected",
  "dsp.calmNoWind": "No wind",

  // Identity Tab
  "identity.firmware": "Firmware",
  "identity.sdk": "SDK",
  "identity.built": "Built",
  "identity.btAddress": "Bluetooth address",
  "identity.battery": "Battery",
  "identity.storedName": "Name now",
  "identity.notSet": "No name of its own yet",
  "identity.anotherCopyReads": "Another copy says “{name}”",
  "identity.newName": "New name",
  "identity.rename": "Save name",
  "identity.reapply": "Save again",
  "identity.nameControlErr": "The name can’t contain line breaks or control characters.",
  "identity.nameTooLong":
    "Too long: {used} of {max} are used. Accents, emoji and Chinese characters count more than once.",
  "identity.forgetRepairHint":
    "Your phone still shows the old name? Remove the earbuds from its Bluetooth list and pair them again.",
  "identity.nameMismatchNotice":
    "The earbuds keep more than one copy of their name, and they are not the same. Your phone may show an older name. Save the name again to fix all copies.",
  "identity.nameHelpBytes":
    "Up to {max} letters. Accents, emoji and Chinese characters count more than once.",
  "identity.nameHelpChars": "Up to {max} characters.",
  "identity.renameFailed": "The name was not saved",
  "identity.renameRefused": "The earbuds did not accept the new name.",
  "identity.nameKept":
    "The earbuds said yes, but still have the old name. On some models the name is built into the firmware, and settings can’t change it.",
  "identity.nameHalf":
    "Only one earbud took the new name. Check that both are connected, then save it again.",
  "identity.nameNeedsBoth": "Both earbuds have to be connected, because each of them stores the name.",
  "identity.nameUnread": "The earbuds did not say which name they have now, so nothing was changed. Try again.",
  "identity.hrReadbackDiffTitle": "The earbuds kept a different name",
  "identity.hrReadbackDiffBody": "They are now called “{name}”.",
  "identity.driftNotice": "The last update changed the name or serial number",
  "identity.keepNew": "Keep it as it is",
  "identity.currentSerial": "Serial number now",
  "identity.newSerial": "New serial number",
  "identity.serialAsciiErr":
    "Only plain letters, digits and signs. No accents, emoji or Chinese characters.",
  "identity.serialTooLong": "Too long. The limit is {max} characters.",
  "identity.serialTooShort": "Too short. It needs at least {min} characters.",
  "identity.serialHelpYfy":
    "{min} to {max} characters: plain letters, digits and signs. On many models the iPhone shows only the first 10. Studio writes it to both earbuds and reads it back.",
  "identity.serialStoredTooLong":
    "This serial number has {count} characters, but the firmware takes no more than {max}. That is why the iPhone gets neither the model nor the serial number. Save one with 10 characters, put both earbuds into the closed case for 10 seconds, then connect them to the iPhone again.",
  "identity.serialHelpHr": "Up to {max} characters: plain letters, digits and signs.",
  "identity.serialSynced": "Saved on both earbuds: {serial}",
  "identity.serialNotSynced":
    "Saved on one earbud: {serial}. The other one did not confirm it. Take both out of the case and save again.",
  "identity.serialIosHint":
    "The iPhone still shows the old one? Remove the earbuds from its Bluetooth list and pair them again.",
  "identity.modelNumber": "Model number",
  "identity.serialBackupWarn": "Write down the original number before you change it: {serial}",
  "identity.caseSerialBackupWarn":
    "Write down the original case number before you change it: {serial}",
  "identity.serialWriteFailed": "The serial number was not saved",
  "identity.serialRestoreFailed": "The old serial number was not put back",
  "identity.hlSerialReadOnly":
    "These earbuds only let Studio read the serial number, not change it.",
  "identity.chip": "Chip",
  "identity.productModel": "Product model",
  "identity.productType": "Product type",
  "identity.manufacturer": "Manufacturer",
  "identity.earbudHw": "Earbud hardware",
  "identity.caseHw": "Case hardware",
  "identity.caseFw": "Case firmware",
  "identity.otaVersion": "OTA version",
  "identity.hrSerialVerified": "{label} saved: {val}",
  "identity.hrSerialMismatch":
    "{label}: the earbuds still say {actual} instead of {expected}. Take both out of the case and try again.",
  "identity.copiedToast": "{label} copied",

  // iPhone identity check (Pro 3 V7 TB / S865 and Pro 2 V5.3 TB / S705)
  "identity.check.intro":
    "iPhones hide some features and show “Unknown” when the earbuds do not introduce themselves properly. Studio reads from both earbuds what the iPhone needs and tells you what is missing. This only reads. Nothing is changed.",
  "identity.check.run": "Check now",
  "identity.check.rerun": "Check again",
  "identity.check.hint": "Takes a few seconds. Keep both earbuds out of the case.",
  "identity.check.failed": "The check could not finish",
  "identity.check.colRecord": "Record",
  "identity.check.colConnected": "Connected earbud",
  "identity.check.colPartner": "Other earbud",
  "identity.check.rec.mode": "Apple mode switch",
  "identity.check.rec.serial": "Serial number",
  "identity.check.rec.serialLeft": "Left earbud serial",
  "identity.check.rec.serialRight": "Right earbud serial",
  "identity.check.rec.model": "Model number",
  "identity.check.rec.maker": "Manufacturer name",
  "identity.check.rec.build": "Build number",
  "identity.check.rec.extra": "Extra value (purpose unknown)",
  "identity.check.cellBytes": "{n} bytes",
  "identity.check.cellOneByte": "1 byte",
  "identity.check.cellStored": "Stored",
  "identity.check.cellMissing": "Missing",
  "identity.check.cellUnread": "Not read",
  "identity.check.cellModeOn": "On",
  "identity.check.cellModeOff": "Off",
  "identity.check.cellNotReached": "Not reached",
  "identity.check.valuesHidden":
    "Studio only checks that the serial numbers and the build number are there and how long they are. It does not show them here, hides them in the packet console and never puts them into a problem report.",
  "identity.check.okTitle": "The earbuds tell the iPhone everything it needs",
  "identity.check.okBody":
    "All eight entries are stored on both earbuds and Apple mode is on, so the iPhone should show the model and the serial number.",
  "identity.check.okGapsTitle": "The iPhone should get the model and serial number",
  "identity.check.okGapsBody":
    "Everything this ULTRA version needs is stored, and Apple mode is on. For any other entry that is missing or too long, it sends a default instead.",
  "identity.check.neededBody":
    "This ULTRA version needs Apple mode, the main serial number and the model number. When one of them is missing or too long, the iPhone shows “Unknown” and may hide features.",
  "identity.check.okStill":
    "Still “Unknown” on the iPhone? Then the cause is something else. Please tell us:",
  "identity.check.okOneTitle": "The connected earbud is fine",
  "identity.check.okOneBody":
    "All eight entries are stored and Apple mode is on. The other earbud keeps its own copy and could not be reached, so it was not checked. Take both out of the case and check again.",
  "identity.check.missingTitle": "Something the iPhone needs is missing",
  "identity.check.missingBody":
    "When even one of the eight entries is missing, the earbuds tell the iPhone nothing. It then shows “Unknown” and may hide features.",
  "identity.check.modeOffTitle": "Apple mode is off",
  "identity.check.modeOffBody":
    "While it is off, the earbuds tell the iPhone nothing. It then shows “Unknown” and may hide features.",
  "identity.check.budMissing": "{bud}: missing {list}",
  "identity.check.budTooLong": "{bud}: too long: {list}",
  "identity.check.cellTooLong": "{n} bytes, max {max}",
  "identity.check.tooLongTitle": "One entry is too long",
  "identity.check.tooLongBody":
    "When one entry is longer than the firmware accepts, the earbuds drop all eight and tell the iPhone nothing. It then shows “Unknown” and may hide features.",
  "identity.check.tooLongFix":
    "To fix it, save a serial number with 10 characters under Device, Serial number. Put both earbuds into the closed case for about 10 seconds, then connect them to the iPhone again.",
  "identity.check.budModeOff": "{bud}: Apple mode is off",
  "identity.check.noRepair":
    "Studio can’t repair this yet. Please report it, so we can collect cases like yours. The report carries this result without any serial numbers.",
  "identity.check.enableAppleModeBtn": "Switch on Apple mode",
  "identity.check.enablingAppleMode": "Switching on…",
  "identity.check.enableAppleModeHint":
    "Everything else is fine on both earbuds. Only Apple mode is off or was never stored. Studio can switch it on for both and leaves your serial numbers and your name alone.",
  "identity.check.enableAppleModeDoneTitle": "Apple mode is on for both earbuds",
  "identity.check.enableAppleModeDoneBody":
    "Studio read it back from both. Now put both earbuds into the case, close the lid for about 10 seconds, then connect them to your iPhone. The model, the serial number and features such as Live Translation can take a while to appear: one owner had to wait about 20 minutes and connect once more. If nothing changes, use Forget This Device on the iPhone and pair again.",
  "identity.check.enableAppleModeNeedsUltra":
    "Studio can switch it on when {firmware} is installed on both earbuds. Install it first, then check again.",
  "identity.check.enableAppleModeNeedsPartner":
    "Studio has to see both earbuds before it can switch it on. Take both out of the case and check again.",
  "identity.check.enableAppleModeFailed": "Apple mode was not switched on",
  "identity.check.inconclusiveTitle": "Not everything could be read",
  "identity.check.inconclusiveBody":
    "{count} of the reads got no answer, so there is no result yet. That does not mean something is missing. Keep both earbuds out of the case and close to this device, then check again.",
  "identity.check.inconclusiveStill": "If the same thing happens again, please tell us:",
  "identity.check.partnerNotChecked":
    "The other earbud could not be reached, so only the connected one was checked.",

  // Advanced Lab Tab
  "lab.title": "Advanced Lab",
  "lab.subtitle":
    "For modders: read the firmware, look at raw settings and watch the packets. Writing here skips the usual checks, so only write what you understand.",
  "lab.dumperTitle": "Firmware dumper",
  "lab.dumperDesc":
    "Saves part of the firmware, or all of it, as a file. This only reads. Nothing on the earbuds changes.",
  "lab.dumperNeedsYfy": "This works with TigerBuilder earbuds only.",
  "lab.dumperConnectFirst": "Connect TigerBuilder earbuds to read their firmware.",
  "lab.dumpCustomStart": "Start address (hex)",
  "lab.dumpCustomLength": "Length in bytes (hex)",
  "lab.dumpCustomSummary": "{start} to {end} · {size} · {pages} pages",
  "lab.dumpSavePartial": "Save what was read ({size})",
  "lab.dumpPartialHint":
    "Studio read {read} of {total} pages before it stopped. You can still save them as a file.",
  "lab.dumpBtn": "Save {size} to a file",
  "lab.readingRegion": "Reading: {label}",
  "lab.etaSec": "{sec} s left",
  "lab.etaMin": "About {min} min left",
  "lab.cancelDump": "Stop reading",
  "lab.dumpComplete": "Firmware saved",
  "lab.dumpCancelled": "Reading stopped",
  "lab.dumpCancelledBody": "Nothing on the earbuds was changed.",
  "lab.savedInSec": "Saved {size} in {sec} s",
  "lab.downloadAgain": "Save again",
  "lab.dumpSidesTitle": "Which cup to read",
  "lab.dumpSidesDesc":
    "This headset has a chip in each cup. The second one is read through the first, so both cups have to be linked.",
  "lab.dumpSideLeft": "Left cup",
  "lab.dumpSideRight": "Right cup",
  "lab.dumpSideAgent": "Connected directly",
  "lab.dumpSideRelay": "Read through the other cup",
  "lab.dumpSideChecking": "Checking the side…",
  "lab.dumpSideUnknown": "Side not confirmed",
  "lab.dumpSideUnresolved":
    "Studio could not tell which cup is left and which is right. Connect the headset again, then check once more.",
  "lab.dumpRetrySide": "Check again",
  "lab.dumpSelectAtLeastOne": "Choose at least one cup.",
  "lab.dumpSideNotLinked": "{side}: not linked. Connect the headset again, or untick this cup.",
  "lab.dumpDoneBoth": "Both cups saved in {sec} s",
  "lab.nvkeyTitle": "NVKEY inspector",
  "lab.nvkeyAirohaOnly": "This works with TigerBuilder earbuds only. Yours are {chip}.",
  "lab.qkSerial": "Serial number",
  "lab.qkFwVersion": "Firmware version",
  "lab.qkAacCodec": "AAC codec",
  "lab.f204Notice":
    "0xF204 is the AAC codec switch. It is not the multipoint (two-device) setting. Turning it off drops the earbuds to the SBC codec, which sounds worse, until it is turned back on. Reading it is safe. Note the current value before you change it: every write here needs the two-step confirmation on the Write button.",
  "lab.qkBtName": "Bluetooth name",
  "lab.qkModel": "Model",
  "lab.emptyBytes": "Empty (0 bytes)",
  "lab.bytesCount": "Bytes: {n}",
  "lab.hexCopied": "Bytes copied",
  "lab.writeValue": "New value",
  "lab.hexInvalid": "Use pairs of hex digits, for example 01 ff.",
  "lab.relayPartner": "Also write to the other earbud",
  "lab.clickAgainWrite": "Press again to write {key}",
  "lab.wroteBytes": "{key} was written (bytes: {n})",
  "lab.relayedPartner": "The other earbud has the new value too.",
  "lab.primaryOnly": "Only the connected earbud was written.",
  "lab.relayNoPartner":
    "The other earbud was not connected. Only the connected one has the new value.",
  "lab.relayMismatch":
    "The other earbud still holds a different value, so it did not take the write. Only the connected one has the new value.",
  "lab.relayUnreadable":
    "The other earbud could not be read afterwards, so Studio can’t tell whether it took the write.",
  "lab.relayFailed":
    "The other earbud did not accept the write. Only the connected one has the new value.",
  "lab.identityKeyNotice":
    "0xFB00–0xFB24 are the iPhone identity records: serial numbers, model and the Apple mode switch. A wrong value here can stop the earbuds from pairing as AirPods and is hard to undo. Read the key first and keep a note of its value. “Also write to the other earbud” starts off for these keys, and a value of a different length needs the key typed out. Don’t write 0xFB00 by hand.",
  "lab.identityReadFirst":
    "Read {key} from these earbuds first. Identity keys can only be written after that.",
  "lab.identityLengthChange":
    "The new value has {to} bytes, but {key} held {from}. Type {key} to confirm the new length.",
  "lab.identityTypeKey": "Type {key} to confirm",
  "lab.nvkeyRejected": "The earbuds rejected the write to {key}",
  "lab.liveTransTitle": "New in 865.10 and not explained yet",
  "lab.liveTransBody":
    "Firmware 865.10 added setting {settingId} (now {hex}) and new keys around 0xFC08 and 0xFC0C. Nobody has confirmed what they do. Read the original bytes and keep a copy before you write, and share what you find together with a packet log.",
  "lab.consoleTitle": "Packet console",
  "lab.consoleEyebrow": "Packets: {count}",
  "lab.pause": "Pause",
  "lab.resume": "Resume",
  "lab.copyLog": "Copy log",
  "lab.clearLog": "Clear log",
  "lab.copiedFrames": "Copied packets: {n}",
  "lab.consoleEmpty": "Packets appear here as soon as Studio talks to the earbuds.",
  "lab.consolePaused": "Paused. New packets are still recorded.",

  // Copy of the firmware on Huilian earbuds, continued after a disconnect
  "huilianDump.partialTitle": "The copy stopped at {percent} %",
  "huilianDump.partialBody":
    "The {bytes} read so far stay on this page until you close it. Put the earbuds in the case for a moment to wake them, reconnect, then continue.",
  "huilianDump.resume": "Continue the copy",
  "huilianDump.startOver": "Start over",
  "huilianDump.resumedAt":
    "Continued at {percent} %. The last part before the break was read again and matched.",
  "huilianDump.discardedIdentity":
    "The unfinished copy was from other earbuds, so this one starts from the beginning.",
  "huilianDump.discardedLayout":
    "The memory of these earbuds is divided differently than before, so the copy starts from the beginning.",
  "huilianDump.discardedVerify":
    "The last part before the break read back differently, so the copy starts from the beginning.",
  "huilianDump.discardedNoIdentity":
    "These earbuds report no address or serial number, so an unfinished copy cannot be matched to them. This one starts from the beginning.",
  "huilianDump.noResumeHint":
    "These earbuds report no address or serial number, so a copy that was cut off cannot be continued.",

  // Firmware: Huilian earbuds
  "huilianFota.colPartition": "Partition",
  "huilianFota.colOffset": "Offset",
  "huilianFota.colLength": "Length",
  "huilianFota.versionMismatch":
    "The left and the right earbud run different versions. That is normal between the first and the second one: install the same version on the other earbud too.",
  "huilianFota.ackPrefix": "Discretion advised:",
  "huilianFota.ackBody":
    "I understand Huilian OTA flashing is experimental and riskier than TigerBuilder FOTA, that a wrong or interrupted .up flash can brick my earbuds, and that I must keep both buds out of the case and reconnect if a second bud pass is required.",

  // Firmware: HR earbuds
  "hrFota.swappedWarn": "The names of the two files look swapped.",
  "hrFota.swapLr": "Swap left and right",
  "hrFota.checkSides": "Left and right recognized",
  "hrFota.sidesBlocked":
    "Studio could not tell which earbud is which, so it does not install two different files. Take both out of the case and check again.",
  "hrFota.chooseBothBins": "Choose a file for the left and one for the right earbud.",
  // Firmware: is the file made for these HR earbuds?
  "hrFota.boardTwoBoards":
    "The two files are made for different boards. Choose two that belong together.",
  "hrFota.boardNotHr":
    "This file is made for other earbuds, not for HR ones. It cannot be installed here.",
  "hrFota.boardOtherFamily":
    "This file is made for another line of HR earbuds. It cannot be installed on these.",
  "hrFota.protocolUnconfirmed":
    "Studio cannot update this kind of HR earbuds yet. Reading and settings still work.",
  "hrFota.boardNeedsConfirm":
    "Not confirmed for this board. Read the warning below.",
  "hrFota.boardConfirmedByYou":
    "Not verified by Studio. You confirmed by typing {token}.",
  "hrFota.boardConfirmTitle": "Studio cannot confirm this file fits your earbuds",
  "hrFota.boardOtherBoard":
    "This is the catalog build for board {pkgBoard}, but your earbuds report {board}. These are different boards.",
  "hrFota.boardOtherBoardUnknown":
    "This is the catalog build for board {pkgBoard}, and your earbuds did not report which board they are.",
  "hrFota.boardUnlisted":
    "This file is not a catalog build for your board ({board}), and Studio cannot read which board an HR file was built for.",
  "hrFota.boardNothingKnown":
    "Your earbuds did not report a board and this file is not a catalog build, so nothing links the two.",
  "hrFota.boardConfirmRisk":
    "Firmware for another board can leave the earbuds unable to start. Continue only if you know this exact file is for this exact model, for example when recovering earbuds that a failed update left without a readable version.",
  "hrFota.boardConfirmPrompt": "To continue anyway, type {token}",
  "hrFota.boardConfirmInputLabel": "Board confirmation",
  "hrFota.ackBody":
    "I understand that flashing HR firmware is at my own risk. Studio will back up my name, serials & icon/EQ first, and I’ll keep both buds out of the case until reboot finishes.",

  // Firmware
  "firmware.officialNewerIosHint":
    "Can’t pair this Max with a newer iPhone? The manufacturer’s 152.6.230.5 adds support for newer iOS versions. You find it under “Check the maker’s server”.",
  "firmware.officialWipesSounds":
    "Studio doesn’t install updates on this model for now. An update erases the chimes and all other sounds on these earbuds, and Studio can’t put them back yet. Your earbuds keep working as they are.",
  "firmware.officialShownAs": "After the update, this version shows up here as {version}.",
  "firmware.unpatchedTitle": "Your version forgets the iPhone popup setting",
  "firmware.unpatchedBody":
    "The original 865.10 switches the popup off again. The recommended version keeps it on.",
  "firmware.recommended": "Recommended",
  "firmware.officialStockRevert": "From the maker",
  "firmware.testerBuilds": "Experimental · testers wanted",
  "firmware.otherCommunityMods": "Other community versions",
  "firmware.badgeBeta": "Experimental",
  // Catalog advisories (what to know before choosing a build)
  "firmware.advisoryIcloudBeta":
    "Not confirmed on real hardware. The version for AirPods Max V3 (H25) with the same iCloud part is withdrawn until it has been checked. One headset lost its button, ANC and head detection after it. A community report later traced that to the case state, which every Max update resets, and the case step fixes that. That version stays unavailable until it has been tested again on an H25 with the case step.",
  "firmware.advisoryEmulationOnly":
    "Verified in an emulator only. Not yet confirmed on real earbuds.",
  "firmware.advisoryArcadeChimes":
    "Built before the chime fixes and not rebuilt since: its chimes start without a lead-in and play about 7 dB louder than stock.",
  "firmware.advisoryPatchedFallback":
    "The fallback if ULTRA misbehaves: popup unlock and name fix only, without the iCloud Connect pairing module.",
  "firmware.advisoryChimesAndNameOnly":
    "Contains new chimes and the default-name fix, nothing else. It does not include iCloud Connect: “ULTRA” in the version only marks a community build.",
  "firmware.advisoryChimesOnly":
    "Contains new chimes, nothing else. It does not include iCloud Connect: “ULTRA” in the version only marks a community build.",
  "firmware.advisoryNameFixOnly":
    "Contains the default-name fix, nothing else. It does not include iCloud Connect or new chimes: “ULTRA” in the version only marks a community build.",
  "firmware.advisoryPreviousRelease":
    "Previous release, kept so you can go back. The recommended build above is newer. Flashing either one resets the earbuds’ name and settings to defaults; pairing stays.",
  "firmware.advisoryTester":
    "Experimental: nobody has run this build on real earbuds yet, it has only been checked offline. Help us test it.",
  "firmware.advisoryTesterOne":
    "Experimental: only one or two owners have reported on real earbuds so far. The notes say what they found. Help us confirm it.",
  "firmware.advisoryTesterMax":
    "Experimental: nobody has run this build on a real headset yet, it has only been checked offline. A Max can’t be recovered from a failed flash, so only test it if you can accept that.",
  "firmware.advisoryTesterMaxFew":
    "Experimental: only two real headsets run this build so far. Both pair with iOS 27 again, but neither switches automatically between an iPhone and a Mac. A Max can’t be recovered from a failed flash, so only test it if you can accept that.",
  "firmware.advisoryTesterRough":
    "Experimental: only three real pairs run this build so far. Both of their owners saw glitches right after the update, such as buds playing out of sync, mixed-up noise modes or no connection to Studio. A reset fixed it.",
  "firmware.advisoryBeforeFlash": "Good to know before you install it",
  "firmware.auditionChimes": "Listen to the chimes",
  "firmware.chooseFile": "Choose file",
  "firmware.useDemoPkg": "Use a demo file",
  "firmware.version": "Version",
  "firmware.targetChip": "Target chip",
  "firmware.board": "Board",
  "firmware.colSource": "Source",
  "firmware.colLength": "Length",
  "firmware.colDestination": "Destination",
  "firmware.budsInCase":
    "At least one earbud is still charging in the case. Take both out and leave them out until the update is finished. In the case they fall asleep and the update stops.",
  "firmware.projectMismatch":
    "This file is made for another model. It cannot be installed on your earbuds.",
  "firmware.ackText":
    "I understand that flashing firmware, and especially modded firmware, is at my own risk. I’ll keep the buds out of the case and this tab open until it finishes.",
  "firmware.testerAck":
    "I understand this is an experimental build that nobody has tried on real earbuds, and I want to test it.",
  "firmware.testerAckOne":
    "I understand this is an experimental build that only a few real pairs run so far, and I want to test it.",
  "firmware.testerAckMax":
    "I understand this is an experimental build that nobody has tried on a real headset, that a Max can’t be recovered from a failed flash, and I want to test it.",
  "firmware.testerAckMaxFew":
    "I understand this is an experimental build that only two real headsets run so far, that a Max can’t be recovered from a failed flash, and I want to test it.",
  "firmware.testerVersionChange":
    "Your headset runs {from}. Afterwards it shows {to} and uses that version’s default noise-cancelling tuning. There is no official {from} file to go back to, so save a copy of your own tuning first.",
  "firmware.testerVersionChangeLink": "How to save it",
  "firmware.testerAckRough":
    "I understand this is an experimental build that only three real pairs run so far, that it may need a reset or two after the update, and I want to test it.",
  "firmware.testerSendResult": "Send your result",
  "appleModeHint.title": "Your iPhone may be hiding features",
  "appleModeHint.body":
    "Apple mode is off on these earbuds. Your iPhone may then show the model and serial number as unknown and leave out features such as Live Translation. The iPhone identity check can switch it on.",
  "appleModeHint.open": "Open the check",
  "testerResult.title": "You installed a test build: {build}",
  "testerResult.body": "Tell us what works, what does not, and which phone you use.",

  // Firmware: why a file cannot be installed on TigerBuilder earbuds
  "firmware.projectUnknownDevice":
    "The earbuds did not report their model, so Studio cannot tell whether this file for {project} belongs on them. See below.",
  "firmware.recoveryActive":
    "You confirmed that these are {project}. The earbuds did not report a model.",
  "firmware.recoveryTitle": "The earbuds did not report their model",
  "firmware.recoveryBody":
    "Studio only flashes a package onto the model it was built for, and these earbuds did not say which model they are. That can happen after an interrupted or wrong update. This package is for {project}{model}. Models that share a chip accept each other’s packages, and the wrong one usually cannot be undone from this app.",
  "firmware.recoveryPrompt":
    "Only continue if you are recovering this exact model. Type {project} to confirm:",
  "firmware.recoveryInputLabel": "Model code of the earbuds you are recovering",
  "firmware.gateSideSpecificLeft":
    "This file is for the left earbud only. The right one would get the wrong version. Choose a version from the list, or download the maker’s left and right pair.",
  "firmware.gateSideSpecificRight":
    "This file is for the right earbud only. The left one would get the wrong version. Choose a version from the list, or download the maker’s left and right pair.",
  "firmware.gateDualCupNeedsPair":
    "The two ear cups of this headset need different files, and this is only one. Choose a version from the list, or download the maker’s left and right pair.",
  "firmware.gateDualCupNeedsPartner":
    "The second ear cup does not answer. Both have to be connected, so that each gets its own file.",
  "firmware.gatePairNeedsPartner":
    "There is a file for each side, but the other side does not answer. Both have to be connected, so that each gets its own file.",
  "firmware.checkTesterVersion": "Runs {version}, the version this test build is made for",
  "firmware.gateTesterVersion":
    "This test build only goes on earbuds that already run {version}. Install {name} first, connect again, then choose the test build once more.",
  "firmware.gateTesterVersionOnly": "This test build only goes on earbuds that already run {version}.",
  "firmware.gateTesterVersionMax":
    "This test build is only for {version}, and this headset runs {current}. Only use a test build made for your version. Don’t install another version just for this test.",
  "firmware.gateTesterUnread":
    "Studio could not read which version this device runs. Reconnect and try again.",
  "firmware.gateWithheldBuild":
    "This version is not confirmed on real earbuds yet, so Studio does not install it. Choose another version for your model.",
  "firmware.gateBleIos":
    "Firmware updates are not available from an iPhone or iPad. Over Bluetooth LE the update can stall part-way, and the earbuds may then refuse to connect to Studio until they are reset. Open Studio in Chrome or Edge on a computer to update. Settings, EQ and the other tabs still work here.",
  "firmware.checkTransport": "Connection that can carry an update",
  "firmware.transportBleIosDetail": "Not from an iPhone or iPad. Use a computer.",

  // After an update
  "postFlash.maxSmartCaseTitle": "AirPods Max: one more step",
  "postFlash.maxSmartCase":
    "Put the AirPods Max in its Smart Case for a few seconds, then take it out. Until you do, the button, ANC and head detection may not respond.",
  "postFlash.yfyCase":
    "If the two earbuds do not come back together, put both in the case and close the lid for 5 seconds.",
  "postFlash.repair":
    "If they still do not connect, show the old name or miss a feature, forget them in the Bluetooth settings of your phone or computer and pair them again. What you had switched on for them there goes back to its default, so switch it on again.",

  // Firmware: AirPods Max and messages
  "firmware.toastChimeFailed": "Couldn’t play that chime",
  "firmware.errOfficialMissingSide":
    "The official download is missing the left or the right file.",
  "firmware.maxOverrideTitle": "Tester build: official {project} {version}",
  "firmware.maxOverrideBadge": "Tester",
  "firmware.maxOverrideIntro":
    "The vendor didn't list your version ({current}) as an upgrade source for {version}, so the normal check offers nothing. {version} is the vendor's own, unmodified build, and its changelog says it adds support for the new iOS. Studio offers it here only to testers, and only after your headset's flash layout matches the package.",
  "firmware.maxOverrideStep1": "1. Check the flash layout (read-only)",
  "firmware.maxOverrideStep1Body":
    "Reads the boot configuration, the firmware header and the update partition. Nothing is written.",
  "firmware.maxOverrideRunCheck": "Check flash layout",
  "firmware.maxOverrideChecking": "Reading layout…",
  "firmware.maxOverridePassed": "Layout matches the package",
  "firmware.maxOverrideFailed": "Layout does not match: don't flash",
  "firmware.maxOverrideSendReport": "Send layout report",
  "firmware.maxOverrideReportHint":
    "Send the report first and give us its ID (AR-…) before you flash. The report includes this check, with no serial numbers or Bluetooth addresses.",
  "firmware.maxCandidatePassedHint":
    "Your headset fits this update. You don't need to send a report or wait for an answer. Go on with step 2.",
  "firmware.maxCandidateFailedHint":
    "Don't install this update. Send the report, so we can see what is different. It has no serial numbers or Bluetooth addresses.",
  "firmware.maxOverrideStep2": "2. Confirm",
  "firmware.maxOverrideOptIn":
    "The vendor didn't list my version ({current}) for this update. I understand this is a tester build, and that a Max can't be recovered from a failed flash.",
  "firmware.maxOverrideStep3": "3. Download the official package",
  "firmware.maxOverrideDownload": "Download official {version}",
  "firmware.maxOverrideCheckRunning":
    "Wait for the iPhone identity check to finish, then check the layout.",
  "firmware.maxCandidateTitle": "{project} {version} — iOS 27 pairing fix",
  "firmware.maxCandidateBadge": "iOS 27 fix · layout-guarded",
  "firmware.maxCandidateIntro":
    "Official {version} with the vendor's one-byte iOS 27 pairing fix (verified on 5 real H23 headsets). After flashing, choose Forget This Device on iPhone and Mac, then pair the iPhone first and the Mac second, so switching between them works. If the Mac can’t find the headset, turn off Bluetooth on the iPhone for a moment. The iPhone popup did not come back on every headset. Your headset is on {current}; Studio verifies your flash layout before anything can be flashed.",
  "firmware.maxCandidateStep3": "3. Download the iOS 27 fix",
  "firmware.maxCandidateOptIn":
    "My headset is on {current}. I understand flashing resets settings, requires Forget & Re-pair on iPhone/Mac afterwards, and an AirPods Max can't recover from a failed flash.",
  "firmware.maxCandidateDownload": "Download {version} (iOS 27 fix)",
  "firmware.checkMaxLayout": "Flash layout matches {version} (tester build)",
  "firmware.maxLayoutNeedsTester":
    "Your version is not on the maker’s list for this file. Install it through “Update for your headset” on the Firmware page.",
  "firmware.maxLayoutNeedsCheck":
    "Run the check under “Update for your headset” on the Firmware page first.",
  "firmware.maxLayoutCheckHeaderIdentity": "Firmware header names this headset and version",
  "firmware.maxLayoutCheckHeaderRecords": "Partition records match the package",
  "firmware.maxLayoutCheckExtTable": "Secondary partition table matches",
  "firmware.maxLayoutCheckBootConfig": "Boot configuration fits every package destination",
  "firmware.maxLayoutCheckFotaPartition": "Update partition fits the package",
  "firmware.maxLayoutNeedsOptIn":
    "Confirm the step under “Update for your headset” on the Firmware page first.",
  "firmware.maxLayoutReady":
    "Layout check passed. Studio checks it again before erasing anything.",
  "firmware.toastShaCopied": "SHA-256 copied",
  "firmware.errLoadHttp":
    "The version could not be downloaded (HTTP {status}). Check your internet connection and try again.",
  "firmware.identityCheckRunningTitle": "Identity check still running",
  "firmware.identityCheckRunningBody":
    "Wait a few seconds for the iPhone identity check to finish, then start the update again.",
  "firmware.continueHint":
    "What was already written is usually kept. Start the same update again and Studio continues from there if it can.",
  "firmware.statusCancelled": "The update was stopped. Nothing was installed.",
  "firmware.batteryLevel": "{label} {value}",

  // Pre-flash settings backup & restore
  // Restore settings after a firmware update (PostFlashRestore)
  "postFlashRestore.title": "Restore your settings",
  "postFlashRestore.resetList": "The firmware update reset: {items}.",
  "postFlashRestore.heySiriNote":
    "Hey Siri (Voice Control in FlyCC) is off again. Apps that record through the earbuds' microphone may need it on.",
  "postFlashRestore.unsupported":
    "This version does not have everything you had set. These will not come back: {items}.",
  "postFlashRestore.restoreBtn": "Restore your settings",
  "postFlashRestore.dismissBtn": "Keep the new defaults",
  "postFlashRestore.restoreDone": "Settings restored",
  "postFlashRestore.restorePartial": "Some settings could not be restored",
  "postFlashRestore.restoreFailed": "Settings restore failed",
  "postFlashRestore.offerChanged":
    "The saved settings changed, for example in another Studio tab. Nothing was written: check the offer again.",
  "postFlashRestore.listSep": ", ",
  "postFlashRestore.nameItem": "name (“{name}”)",
  "postFlashRestore.group.heySiri": "Hey Siri (Voice Control)",
  "postFlashRestore.group.inEarDetection": "in-ear detection",
  "postFlashRestore.group.popup": "iPhone popup",
  "postFlashRestore.group.gestures": "stem gestures",
  "postFlashRestore.group.noiseControl": "noise control",
  "postFlashRestore.group.eq": "EQ preset",
  "postFlashRestore.group.savedSounds": "saved sounds",
  "postFlashRestore.group.gameMode": "game mode",
  "postFlashRestore.group.windNoise": "wind noise reduction",
  "postFlashRestore.group.pressFeel": "press sensitivity and timing",
  "postFlashRestore.group.spatial": "spatial audio",
  "postFlashRestore.group.caseChime": "case chime",
  "postFlashRestore.group.endCall": "end-call gesture",
  "postFlashRestore.group.touchWhileWorn": "touch only when worn",
  "postFlashRestore.group.inEarSensitivity": "in-ear sensor sensitivity",
  "postFlashRestore.group.leftRightAdapt": "left/right auto-switch",
  "postFlashRestore.group.conversationAwareness": "conversation awareness",
  "postFlashRestore.group.headGestures": "head gestures",
  "postFlashRestore.group.multipoint": "multipoint",

  "backup.desc":
    "A file with your sound settings, taps, chime volume, noise tuning, custom equalizer slots and name. Save one before you install an update: some updates reset these.",
  "backup.exportBtn": "Save to a file",
  "backup.loadBtn": "Choose a file",
  "backup.exportSuccess": "Backup saved",
  "backup.exportFailed": "The backup was not saved",
  "backup.restoreFailed": "The settings were not loaded",
  "backup.loadedMeta": "Saved on {date} · {settings} settings · {eqSlots} equalizer slots",
  "backup.restoreNameOption": "Also bring back the name “{name}”",
  "backup.restoreBtn": "Write to the earbuds",
  "backup.fileTooLarge": "This file is too large for a backup. The limit is 256 KB.",

  // Report a problem (strings live in ./report/strings.ts)
  // Bluetrum (AirPods Pro 3 SE): hero, controls, identity
  "bt.capEq": "Parametric EQ",
  "bt.capDrc": "4-band DRC",
  "bt.capAnc": "ANC / Transparency",
  "bt.capAec": "Call mic (AEC)",
  "bt.capFot": "Dual-bud OTA",
  "bt.twsLinked": "Both buds linked",
  "bt.twsNotLinked": "Partner bud not linked",
  "bt.ancFailed": "The noise mode did not change",
  "bt.ancNoReadback": "These earbuds cannot tell Studio their mode. This is the last one set here.",
  "bt.ancUnsupported": "These earbuds did not answer when Studio asked about noise control, so there is nothing to set here.",
  "bt.trimFf": "Outer microphones",
  "bt.trimFb": "Inner microphones",
  "bt.trimDesc": "Makes noise cancelling a little weaker or stronger than the factory level.",
  "bt.trimNeedsMode": "Choose ANC or Transparency under Noise control first.",
  "bt.aecTitle": "Call microphone",
  "bt.aecDesc": "How your voice is picked up during a phone call. After Apply, Studio reads the values back.",
  "bt.aecAnalog": "Microphone volume, first stage",
  "bt.aecAnalogDesc": "0 to 31. Higher is louder.",
  "bt.aecDigital": "Microphone volume, second stage",
  "bt.aecDigitalDesc": "0 to 63. Higher is louder.",
  "bt.aecPost": "Volume after noise removal",
  "bt.aecPostDesc": "0 to 15. Higher is louder.",
  "bt.aecEcho": "Echo removal",
  "bt.aecEchoDesc": "0 to 31. Higher removes more echo.",
  "bt.aecFarOffset": "Echo timing",
  "bt.aecFarOffsetDesc": "0 to 255. Lines the echo removal up with the sound.",
  "bt.aecNoise": "Noise threshold",
  "bt.aecNoiseDesc": "0 to 65535. Sounds below it count as noise.",
  "bt.aecRevert": "Undo changes",
  "bt.aecApply": "Apply",
  "bt.aecWriteFailed": "The microphone settings were not saved",
  "bt.aecUnsupported": "These earbuds did not answer when Studio asked for the microphone settings.",
  "bt.idVersionCode": "Version code",
  "bt.idEqProtocol": "EQ protocol",
  "bt.idBands": "{n} bands",
  "bt.idAncEq": "ANC EQ",
  "bt.idDrc": "Dynamic range control",
  "bt.idDualBudOta": "Dual-bud OTA",
  "bt.idSingleBudOta": "Single bud only",
  "bt.idTwsLink": "TWS link",
  "bt.idDocsLink": "Bluetrum protocol notes",

  // Firmware: Bluetrum earbuds
  "btFota.recheckFailed": "The earbuds could not be checked again",
  "btFota.riskTitle": "Read this before the update",
  "btFota.riskNoRollback":
    "There is no public file with the original firmware yet. A bad file cannot simply be undone.",
  "btFota.riskWriteOnly":
    "Studio cannot read the firmware from this model, so it cannot save a copy of what you have now.",
  "btFota.riskKeepLinked": "Leave both earbuds out of the case and close to this device until they restart.",
  "btFota.tooLarge": "This file is larger than 8 MB. Files for these earbuds are smaller.",
  "btFota.ack":
    "I understand there is no public stock rollback and no firmware backup for Bluetrum, and that I flash this package at my own risk. I’ll keep both buds linked until they reboot.",
  "btFota.blockNoFot": "The earbuds did not answer the question about updates. Check again.",

  // Battery history
  "battHist.range24h": "24 h",
  "battHist.range7d": "7 days",
  "battHist.rangeAria": "History range",
  "battHist.charging": "Charging. You see how fast they drain once they run on battery again.",
  "battHist.noEstimate":
    "Not enough readings yet to say how fast they drain. Keep Studio connected while you listen.",
  "battHist.drainShort": "~{rate}%/h · ~{time} left",
  "battHist.estimateNote":
    "An estimate from the latest readings. The side that runs out first counts.",
  "battHist.durHM": "{h} h {m} min",
  "battHist.durH": "{h} h",
  "battHist.durM": "{m} min",
  "battHist.chartAria": "Battery level over time",
  "battHist.chargingLegend": "Charging",
  "battHist.now": "Now",
  "battHist.time": "Time",
  "battHist.clear": "Clear history",
  "battHist.passiveNote":
    "Only stored on this device. Studio notes what the earbuds report by themselves, so this costs no battery.",

  // First-run capabilities overview
  "setup.cap.noise": "Noise control",
  "setup.cap.noiseDesc": "Switch noise cancelling, transparency and the other modes.",
  "setup.cap.popup": "iPhone popup",
  "setup.cap.popupDesc": "Show or hide the picture on the iPhone when you open the case.",
  "setup.cap.gestures": "Taps and presses",
  "setup.cap.gesturesDesc": "Choose what taps and presses do on each side.",
  "setup.cap.inEar": "Pause when taken out",
  "setup.cap.inEarDesc": "The music stops when you take an earbud out.",
  "setup.cap.eq": "Equalizer",
  "setup.cap.eqDesc": "Change the sound with ready-made or your own settings.",
  "setup.cap.findMe": "Find my earbuds",
  "setup.cap.findMeDesc": "Play a loud tone to find a lost earbud.",
  "setup.cap.battery": "Battery",
  "setup.cap.batteryDesc": "See the level of each side and how fast it drains.",
  "setup.cap.firmware": "Firmware updates",
  "setup.cap.firmwareDesc": "See what is installed and what is new for this model.",
  "setup.cap.personalSound": "Sound made for your ears",
  "setup.cap.personalSoundDesc": "A short listening test that sets the equalizer for you.",

  // A section crashed or could not be loaded
  "crash.title": "This section stopped working",
  "crash.body": "This is a fault in the page, not in your earbuds. Try again, or open another section.",
  "crash.missingTitle": "This part of Studio could not be loaded",
  "crash.pageBody": "This is a fault in the page, not in your earbuds. Try again. If that does not help, reload the page.",
  "crash.missingBody": "Studio may have been updated while this page was open. Try again, or reload the page.",
  "crash.offlineBody": "You are offline. Studio loads it as soon as you have internet again.",
  "crash.updating":
    "The firmware update may still be running. Keep this page open and leave the earbuds out of the case, then try again.",
  "crash.retry": "Try again",
  "crash.reload": "Reload page",
  "crash.disconnectReload": "Disconnect and reload",
  ...REPORT_EN,
  ...SHELL_EN,
  ...HOME_EN,
  ...CONTROLS2_EN,
  ...SOUND_EN,
  ...SOUNDS_EN,
  ...FIRMWARE2_EN,
  ...CONNECT2_EN,
  ...FLASH_EN,
  ...HELP_EN,
  ...DEVICE_EN,
  ...SETUPS_EN,
  ...OFFLINE_EN,
  ...REPORTS2_EN,
} as const;

export type MessageKey = keyof typeof EN;
