import { CONNECT2_EN } from "./parts/connect2.en";
import { CONTROLS2_EN } from "./parts/controls2.en";
import { DEVICE_EN } from "./parts/device.en";
import { FIRMWARE2_EN } from "./parts/firmware2.en";
import { HELP_EN } from "./parts/help.en";
import { HOME_EN } from "./parts/home.en";
import { OFFLINE_EN } from "./parts/offline.en";
import { REPORT_EN } from "./parts/report.en";
import { REPORTS2_EN } from "./parts/reports2.en";
import { SETUPS_EN } from "./parts/setups.en";
import { SHELL_EN } from "./parts/shell.en";
import { SOUND_EN } from "./parts/sound.en";

/** English is the source of every text and the fallback for a missing translation. */
export const EN = {
  // Common / shared
  "common.left": "Left",
  "common.right": "Right",
  "common.case": "Case",
  "common.headphones": "Headphones",
  "common.center": "Center",
  "common.primary": "Primary",
  "common.partner": "Partner",
  "common.headset": "Headset",
  "common.copy": "Copy",
  "common.copied": "Copied",
  "common.cancel": "Cancel",
  "common.close": "Close",
  "common.refresh": "Refresh",
  "common.recheck": "Re-check",
  "common.checking": "Checking…",
  "common.connecting": "Connecting…",
  "common.saving": "saving…",
  "common.reading": "Reading…",
  "common.reset": "Reset",
  "common.save": "Save",
  "common.restore": "Restore",
  "common.dismiss": "Dismiss",
  "common.write": "Write",
  "common.read": "Read",
  "common.clear": "Clear",
  "common.all": "All",
  "common.on": "ON",
  "common.off": "Off",
  "common.active": "Active",
  "common.unknown": "unknown",
  "common.notReported": "Not reported",
  "common.supported": "Supported",
  "common.notSupported": "Not supported",
  "common.startOver": "Start over",
  "common.clipboardBlocked": "Clipboard blocked",
  "common.paste": "Paste",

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
  "header.studioTools": "Studio tools",
  "header.demoMode": "Demo mode",
  "header.connected": "Connected",
  "header.compatibleModels": "Compatible models",
  "header.modelsShort": "Models",
  "header.languageAria": "Language switcher",

  // Tabs
  "tabs.sectionsAria": "Sections",
  "tabs.controls": "Controls",
  "tabs.eq": "Equalizer",
  "tabs.identity": "Identity",
  "tabs.firmware": "Firmware",
  "tabs.lab": "Advanced Lab",
  "tabs.labShort": "Advanced",
  "tabs.eqShort": "EQ",
  "tabs.labTitle": "Advanced Lab: firmware dumper, NVKEY inspector, packet console",
  "tabs.fotaLockHint": "Finish or cancel the firmware update first",
  "tabs.needsDeviceTitle": "{tab} needs your earbuds",
  "tabs.needsDeviceBody":
    "Connect your earbuds above to unlock live controls. Equalizer and Firmware work without a connection.",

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
    "Flash custom firmware, dial in 10-band parametric EQ, tune ANC and gestures, and restore the iOS popup — straight from your browser.",
  "connect.connectEarbuds": "Connect earbuds",
  "connect.browseFirmware": "Browse firmware",
  "connect.readyInBrowser":
    "Ready in this browser · Zero installs, connects directly over Bluetooth",
  "connect.readyInBleBrowser":
    "Ready over Web Bluetooth (BLE) · Works directly on Android Chrome/Edge and iOS Bluefy (TigerBuilder; Huilian over BLE is untested)",
  "connect.unsupportedBrowser":
    "Open Studio in Chrome or Edge on a computer or Android phone (or Bluefy on iOS) to connect earbuds. Equalizer and Firmware work in any browser.",
  "connect.iosBluefyTitle": "No computer? Try Bluefy on iPhone / iPad",
  "connect.couldntConnect": "Couldn’t connect",
  "connect.connectingBle": "Connecting via BLE…",
  "connect.tryBle": "Try Connect via BLE (Beta)",
  "connect.connectBle": "Connect via BLE (Beta)",
  "connect.connectingBridge": "Connecting via Bridge…",
  "connect.connectBridge": "Connect via macOS Bridge",
  "connect.bridgeDetectedReady":
    "macOS Bridge v{version} running · Ready to connect",
  "connect.bridgeTitle": "Start the AirReps macOS Bridge",
  "connect.copiedCmd": "Copied command",
  "connect.copyCmd": "Copy command",
  "connect.retryBridge": "Retry macOS Bridge",
  "connect.chooseBridgeAria": "Select earbuds from macOS Bridge",
  "connect.chooseBridgeTitle": "Choose earbuds from macOS Bridge",
  "connect.pillarsAria": "Key capabilities",
  "connect.pillar1Title": "Firmware & iOS Popup",
  "connect.pillar1Body":
    "Flash community builds like Ultra, restore the native iOS popup, and keep both buds in sync.",
  "connect.pillar2Title": "10-Band Parametric EQ",
  "connect.pillar2Body":
    "Sculpt sound live with a real-time curve, curated presets, shareable codes, and Huilian profiles.",
  "connect.pillar3Title": "ANC, Spatial & Gestures",
  "connect.pillar3Body":
    "Tune noise control, wind filters, hearing assistance, head tracking, press timing, and call nods.",
  "connect.pillar4Title": "Identity & Live Battery",
  "connect.pillar4Body":
    "Verify chipset and firmware, repair Bluetooth names on both buds, track charge, and export QC cards.",
  "connect.beforeYouConnect": "Before you connect",
  "connect.cantFindBuds": "Can’t find your earbuds?",
  "connect.helpBody":
    "Choose your paired earbuds in the browser prompt. Studio automatically detects TigerBuilder, Huilian, HR and Bluetrum. If you have a TigerBuilder pair, you can narrow down the device list.",
  "connect.helpMac":
    "On macOS, if an older AB1562AE unit fails to open RFCOMM channel 1, try BLE GATT (Beta) or the macOS Bridge.",
  "connect.filterTbOnly": "Show TigerBuilder only",
  "connect.bleTipMac":
    "BLE tip (macOS): disconnect your buds in Bluetooth settings (or open the lid in pairing mode) so they show up in Chrome’s BLE picker.",
  "connect.step1Title": "Pair with your computer",
  "connect.step1Body": "Connect your earbuds in Bluetooth settings first.",
  "connect.step2Title": "Take both earbuds out",
  "connect.step2Body": "Keep both buds awake and linked together.",
  "connect.step3Title": "Close the companion app",
  "connect.step3Body": "Quit FlyCC, StarFun or BullSuper on your phone.",

  // Connect guidance: platform- and transport-specific next steps chosen by
  // lib/connectGuidance.ts, plus the Huilian custom-EQ capability gate (eq.hlCustom*).
  // Kept together in one block on purpose.
  "guide.pickerTitle": "Earbuds not in the list?",
  "guide.whatToTry": "What to try",
  "guide.otherOptions": "Other things to try",
  "guide.details": "Technical details",
  "guide.tryAgain": "Try again",
  "guide.connectSerial": "Connect earbuds (serial)",
  "guide.stepBudsOut":
    "Take both earbuds out of the case so they stay awake and linked to each other.",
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
    "Are your earbuds listed more than once? Try the other entry. Only one of them is the control channel.",
  // The standard serial entry (0x1101) was opened and stayed silent
  "guide.standardEntrySummary":
    "You opened the standard serial entry, and nothing answered there. Huilian, HR and Bluetrum earbuds use that entry, TigerBuilder earbuds have their own. Nothing was changed on your earbuds.",
  "guide.standardEntryTb":
    "TigerBuilder earbuds? Press Show TigerBuilder only and pick your earbuds in that list.",
  "guide.unknownChip":
    "Still nothing? Then they are probably genuine AirPods, or use a chip Studio can’t talk to, which is common in very cheap copies.",
  "guide.tbListSummary":
    "This list only shows earbuds with a TigerBuilder control channel. Nothing was changed on your earbuds.",
  "guide.tbListEmpty":
    "Connected, but not in the list? Then they are most likely not TigerBuilder earbuds. Huilian, HR and Bluetrum earbuds only show up under Connect earbuds.",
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
    "On a Mac, Chrome’s list often leaves out paired replicas, and macOS stops the browser from opening the right Bluetooth channel on Huilian and older TigerBuilder (AB1562AE) earbuds. The Bridge is a small helper that runs on this Mac and gets around both.",
  "guide.macPortSummary":
    "macOS would not let the browser open the earbuds’ Bluetooth channel. This is a known macOS limit with Huilian and older TigerBuilder (AB1562AE) earbuds. The Bridge, a small helper that runs on this Mac, gets around it.",
  "guide.macHandshakeSummary":
    "The port opened but the earbuds never answered, so nothing was changed on them. On a Mac this usually means macOS gave the browser the wrong Bluetooth channel. The Bridge, a small helper that runs on this Mac, opens the right one.",
  "guide.macBleSummary":
    "Bluetooth LE did not find or reach the earbuds. On a Mac the Bridge is more reliable: it is a small helper that talks to earbuds already connected to macOS.",
  "guide.macGenericSummary":
    "On a Mac, the most reliable way to connect is the Bridge, a small helper that runs on this Mac.",
  "guide.macBtPermission":
    "If the list says Bluetooth is off or not allowed, open System Settings → Privacy & Security → Bluetooth, switch your browser on, then quit and reopen the browser.",
  "guide.macBleAlt":
    "No Terminal? Try Connect via BLE (Beta): first disconnect the earbuds in macOS Bluetooth settings (or open the lid in pairing mode) so they show up in the Bluetooth LE list. It works with TigerBuilder; Huilian over BLE is untested; HR and Bluetrum are not supported.",
  "guide.bridgeWhy":
    "macOS stops browsers from opening the right Bluetooth channel on Huilian and older TigerBuilder (AB1562AE) earbuds. The Bridge is a small helper that runs only on this Mac (127.0.0.1) and passes the Bluetooth data to this page.",
  "guide.bridgeReady":
    "The macOS Bridge (v{version}) is already running on this Mac. Connect through it.",
  "guide.bridgeUpdateTitle": "Update the macOS Bridge",
  "guide.bridgeOutdated":
    "The Bridge running on this Mac is an old version (v{version}). Older versions can open the wrong Bluetooth channel. v{latest} fixes that.",
  "guide.bridgeUpdateStep":
    "In the Terminal window where it is running, press Ctrl+C to stop it. Then paste this command:",
  "guide.bridgeStep1":
    "Connect the earbuds in macOS Bluetooth settings and take both buds out of the case.",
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
    "Open Windows Settings → Bluetooth & devices and pair the earbuds there. Wait until they show as Connected, with both buds out of the case.",
  "guide.winRepair":
    "Still empty (“No compatible devices found”)? In Windows Bluetooth settings choose Remove device, pair the earbuds again, then close and reopen the browser.",
  "guide.linuxPickerSummary":
    "This list only shows earbuds that are paired and connected in this computer’s Bluetooth settings. Nothing was changed on your earbuds.",
  "guide.linuxPair":
    "Pair the earbuds in your system’s Bluetooth settings and wait until they show as Connected, with both buds out of the case.",
  "guide.linuxRepair":
    "Still empty? Remove the earbuds in your Bluetooth settings, pair them again, then close and reopen the browser.",
  // Android Chrome over Web Serial: the list holds only what the phone is connected to
  "guide.androidPickerSummary":
    "This list only shows earbuds that are connected in this phone’s Bluetooth settings. Nothing was changed on your earbuds.",
  "guide.androidPair":
    "Open Android’s Bluetooth settings and pair the earbuds there. Wait until they show as Connected, with both buds out of the case.",
  "guide.androidRepair":
    "Still empty? Forget the earbuds in Android’s Bluetooth settings, pair them again, then close and reopen the browser.",
  "guide.androidOtherChip":
    "Connected in Android’s Bluetooth settings, and the list is still empty? Then they may be genuine AirPods, or use a chip Studio can’t talk to, which is common in very cheap copies.",
  "guide.androidBleConnectSummary":
    "The Bluetooth LE connection did not complete. Nothing was changed on your earbuds. On Android, Connect earbuds is the way that works best.",
  "guide.androidPortBusy":
    "Close anything else that may be using the earbuds: other Studio tabs or browsers, and FlyCC / StarFun / BullSuper on this phone.",
  "guide.androidSerialAlt":
    "Connect earbuds (serial) is faster and more reliable. Connect the earbuds in Android’s Bluetooth settings first.",
  "guide.pickEntry":
    "Back here, press Connect earbuds and pick the entry with your earbuds’ Bluetooth name. If the same name is listed twice, the entries are two different channels: TigerBuilder earbuds use the one ending in 0099-aabbccddeeff, Huilian and HR earbuds use the other one.",
  "guide.bleAlt":
    "Or use Connect via BLE (Beta). It works with TigerBuilder earbuds (Huilian over BLE is untested) and does not need the serial port. HR and Bluetrum earbuds cannot use it.",
  "guide.portOpenSummary":
    "The browser found the earbuds but could not open their Bluetooth serial port. Nothing was changed on them.",
  "guide.portBusy":
    "Close anything else that may be using the earbuds: other Studio tabs or browsers on this computer, and FlyCC / StarFun / BullSuper on your phone.",
  // Bluetooth LE (Web Bluetooth)
  "guide.blePickerSummary":
    "The Bluetooth LE list shows every device nearby. Entries called “Unknown or unsupported device” are devices that do not broadcast a name, so there is no telling which is which.",
  "guide.bleStepName":
    "Look for your earbuds’ own Bluetooth name. The list keeps scanning while it is open, so give it a few seconds.",
  "guide.bleStepPairingMode":
    "Not there? Put the earbuds in pairing mode (both buds in the case, lid open) and open the list again. If they still do not appear, disconnect them in this device’s Bluetooth settings and try once more.",
  "guide.bleStepChipsets":
    "BLE (Beta) works with TigerBuilder earbuds. Huilian over BLE hasn’t been tested on hardware yet. HR (BullSuper) and Bluetrum earbuds cannot connect over BLE: use Connect earbuds (serial) in Chrome or Edge on a computer or an Android phone.",
  "guide.serialAlt":
    "Connect earbuds (serial) is faster and more reliable once the earbuds are paired with this computer.",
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
    "Put both earbuds in the case and leave the lid open before you tap Connect. Bluefy can usually find them there, and for a short time after you take them out.",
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
    "Safari and Chrome on iPhone can’t use Bluetooth. Install Bluefy, then open this link in it for controls and EQ (TigerBuilder works over BLE; Huilian over BLE hasn’t been tested on hardware yet). Firmware updates require Chrome or Edge on a computer.",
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
  "guide.braveAltSerial":
    "Or skip all this: Connect earbuds (serial) works in Brave as it is.",
  "guide.braveAltBridge":
    "Or use Connect via macOS Bridge, which does not need Web Bluetooth.",
  "guide.braveAltOther":
    "Or open Studio in Chrome or Edge, where Web Bluetooth is on by default.",
  "guide.braveCopy": "Copy address",
  "guide.braveCopied": "Address copied",
  "guide.bleOffTitle": "Web Bluetooth is switched off in this browser",
  "guide.bleOffSummary":
    "This browser has the Web Bluetooth API disabled, so the device list cannot open. Your earbuds are fine.",
  // Huilian custom-EQ capability gate (Equalizer tab)
  "eq.presetsOnly": "Presets only",
  "eq.eyebrowHlPresetsOnly": "10-band curve editor · not sent to these earbuds",
  "eq.hlCustomChecking": "Checking whether these earbuds support custom EQ…",
  "eq.hlCustomUnsupportedTitle": "The firmware on these earbuds has no custom EQ",
  "eq.hlCustomUnsupportedBody":
    "Some Huilian firmware has a 10-band EQ and some only has presets, even on the same model. Yours reports no custom EQ, so Studio does not send the curve. Use the built-in presets below. The curve editor still works for share codes and Sound Check.",
  "eq.hlCustomNoAnswerTitle": "The earbuds did not accept the custom EQ",
  "eq.hlCustomNoAnswerBody":
    "They stopped answering the custom EQ command, so live preview is paused instead of failing on every change. This model may only support the built-in presets below.",
  "eq.hlCustomRecheck": "Check again",
  "eq.hlCustomCapsLost":
    "The earbuds did not answer when Studio asked which custom EQ settings they accept. Save to Flash needs that list.",

  // Device Hero
  "hero.demoSimulated": "Demo · simulated earbuds",
  "hero.bluetoothSpp": "Bluetooth SPP",
  "hero.unpatched86510": "865.10 unpatched",
  "hero.fw": "FW",
  "hero.chip": "Chip",
  "hero.sdk": "SDK",
  "hero.model": "Model",
  "hero.huilianUnknownModel": "Huilian earbuds ({code})",
  "hero.huilianUnknownModelNoCode": "Huilian earbuds",
  "hero.huilianUnknownNote":
    "Studio doesn’t recognise this model code yet, so it shows no specific model and offers no catalog firmware for it. Please send a problem report so it can be added.",
  "hero.hrUnknownModel": "HR earbuds ({code})",
  "hero.hrUnknownModelNoCode": "HR earbuds",
  "hero.hrUnknownNote":
    "Studio doesn’t recognise this HR board profile yet, so it shows no specific model and offers no catalog firmware for it. Please send a problem report so it can be added.",
  "hero.built": "Built",
  "hero.mac": "MAC",
  "hero.showCompat": "Show compatibility",
  "hero.readingBattery": "Reading battery…",
  "hero.batteryNotReported": "Battery not reported",
  "hero.updated": "Updated {age} · {detail}",
  "hero.mayBeStale": "may be out of date",
  "hero.sourceCheck": "device check",
  "hero.sourceEvent": "live update",
  "hero.sourceRace": "per-bud query",
  "hero.sourceUnavailable": "not reported",
  "hero.lowBattery": "Low · {items}",
  "hero.lrGap": "L/R differ by {gap} pts",
  "hero.bothLinked": "Both buds linked. Changes reach left and right.",
  "hero.singleUnitConnected": "Single-unit headset connected.",
  "hero.partnerNotLinked":
    "Partner bud not linked. Settings reach the primary bud only; take both buds out.",
  "hero.stopChime": "Stop chime",
  "hero.findMyBuds": "Find My Buds",
  "hero.findMyBudsHint":
    "Plays a chime on the buds. Some models (for example S705 builds) accept the command but stay silent.",
  "hero.shareQcCard": "Share QC Card",
  "hero.refreshBattery": "Refresh battery",
  "hero.disconnectFotaWarn": "Cancel the firmware update before disconnecting",
  "hero.exitDemo": "Exit demo",
  "hero.disconnect": "Disconnect",

  // Models Drawer
  "models.title": "Compatible models",
  "models.intro":
    "AirReps Studio auto-detects the chipset when you connect. Earbuds that don’t pass their chipset’s handshake are never written to.",
  "models.statusSupported": "Supported",
  "models.statusBeta": "Beta",
  "models.statusPlanned": "Coming soon",
  "models.capPopup": "iOS popup",
  "models.capSerial": "Serial",
  "models.capEq": "10-band EQ",
  "models.capEqSome": "10-band EQ (some firmware)",
  "models.capMultipoint": "Multipoint",
  "models.capAnc": "Noise control",
  "models.capStem": "Stem remap",
  "models.capFota": "Firmware (FOTA)",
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
    "Have a different model? Model support is plain data in models.ts. Open a pull request on the GitHub repo with your firmware version and a packet log from the Lab tab.",

  // QC Card Modal
  "qc.title": "Share QC Card",
  "qc.copySpecs": "Copy Specs",
  "qc.copyImage": "Copy Image",
  "qc.downloadPng": "Download PNG",
  "qc.desc":
    "A snapshot of what your earbuds reported over Bluetooth just now, ready for the AirReps Discord or a QC thread.",
  "qc.demoNotice":
    "Demo data is clearly marked as simulated on the card, so it can’t pass as a real QC result.",
  "qc.savedToast": "QC card saved",
  "qc.imageCopied": "Image copied",
  "qc.imageCopiedBody": "Paste it straight into Discord.",
  "qc.useDownloadInstead": "Use Download PNG instead.",
  "qc.specsCopied": "Specs copied",
  "qc.specsCopiedBody": "Formatted for Discord.",

  // Controls Tab
  "controls.ancOff": "Off",
  "controls.ancOn": "ANC",
  "controls.ancFull": "Active Noise Cancellation",
  "controls.transparency": "Transparency",
  "controls.adaptive": "Adaptive",
  "controls.wind": "Wind",
  "controls.windHint": "Wind-noise mode (no active cancellation)",

  "controls.popupTitle": "iOS Connect Popup",
  "controls.popupEyebrowYfy": "Stored in firmware · setting 3",
  "controls.popupEyebrowHl": "StarFun 0xC0 · command 0x60",
  "controls.popupNearbyLabel": "What nearby iPhones see",
  "controls.popupOnHeadline": "Popup is on.",
  "controls.popupOffHeadline": "Popup is off.",
  "controls.popupOnDesc":
    "Open the case near an iPhone and the “AirPods Pro” connect card slides up, just like genuine AirPods.",
  "controls.popupOffDesc":
    "The earbuds stay quiet. No connect card appears on nearby iPhones when you open the case.",
  "controls.popupShow": "Show popup",
  "controls.popupShowDesc": "Connect card appears",
  "controls.popupHide": "Hide popup",
  "controls.popupHideDesc": "Nothing appears on iPhone",
  "controls.popupBullet1": "Stored inside the earbuds",
  "controls.popupBullet2": "Survives reboots & re-pairing",
  "controls.popupBullet3": "Confirmed after every change",
  "controls.popupTurnedOn": "Popup turned on",
  "controls.popupTurnedOff": "Popup turned off",
  "controls.popupIgnoredToast": "The earbuds ignored the popup write",
  "controls.popupIgnoredToastBody":
    "Firmware 865.10 doesn’t store the popup flag. Flash a patched build from the Firmware tab.",
  "controls.popupRejectedTitle": "The earbuds ignored that write.",
  "controls.popupUnpatchedTitle": "Firmware 865.10 ignores popup writes.",
  "controls.popupUnpatchedBody":
    "The stock V310.1.865.10 build accepts the command but never stores the flag. Flash a community-patched 865.10 build, or roll back to 865.8, to make it stick.",
  "controls.openFirmwareUpdater": "Open Firmware updater",

  "controls.noiseControl": "Noise Control",
  "controls.noiseControlMode": "Noise control mode",
  "controls.ancNotSwitched": "Earbuds didn’t switch to {label}",
  "controls.ancNotSwitchedInEar":
    "Put at least one earbud in your ear (or turn off In-Ear Detection below) to switch Noise Control.",
  "controls.ancNotSwitchedKept": "The earbuds kept their current noise control mode.",
  "controls.adaptiveAnc": "Adaptive ANC",
  "controls.adaptiveAncDesc": "Adjusts cancellation to your surroundings.",
  "controls.vividTransparency": "Vivid Transparency",
  "controls.vividTransparencyDesc": "Brighter, more natural pass-through.",
  "controls.windNoise": "Wind Noise Reduction",
  "controls.windNoiseDesc": "Cuts wind rumble on the outer mics.",
  "controls.conversationAwareness": "Conversation Awareness",
  // Both share one state, but the iPhone isn't told about a change made here (#74).
  "controls.conversationAwarenessDesc":
    "Lowers media when you start talking. The iPhone has its own switch for this and may not show a change you make here.",
  "controls.conversationAwarenessHlDesc":
    "Lowers media and boosts voices when you start talking.",
  "controls.conversationAwarenessHrDesc": "Lower media when you speak.",
  "controls.conversationAwarenessFailed":
    "Earbuds didn’t apply Conversation Awareness",
  "controls.conversationAwarenessKept":
    "This firmware kept Conversation Awareness unchanged.",
  "controls.personalizedVolume": "Personalized Volume",
  "controls.personalizedVolumeDesc":
    "Fine-tunes media volume to your environment.",
  "controls.loudSoundReduction": "Loud Sound Reduction",
  "controls.loudSoundReductionDesc": "Softens sudden loud noise around you.",
  "controls.windSensitivity": "Wind sensitivity · setting 22",
  "controls.windSensLow": "Low",
  "controls.windSensMedium": "Medium",
  "controls.windSensHigh": "High",
  "controls.ancScene": "ANC scene · setting 8",
  "controls.ancSceneNotChanged": "Earbuds didn’t change ANC scene",
  "controls.ancSceneNotChangedBody":
    "Switch to ANC mode with buds worn, or this firmware locks the scene.",
  "controls.ancSceneHint":
    "Matches FlyCC’s ANC profile tuning for different environments.",
  "controls.ancSceneDefault": "Default",
  "controls.ancSceneDeep": "Deep",
  "controls.ancSceneBalanced": "Balanced",
  "controls.ancSceneMild": "Mild",
  "controls.ancSceneIndoor": "Indoor",
  "controls.ancSceneOutdoor": "Outdoor",

  "controls.multipoint": "Multipoint",
  "controls.multipointDesc":
    "Lets the earbuds hold two connections at once, say your phone and laptop. How audio hands over depends on the firmware and your devices; it isn’t Apple’s automatic switching.",
  "controls.empCaptionOn": "Multipoint on · up to two devices",
  "controls.empCaptionOff": "Multipoint off · one device at a time",
  "controls.empCaptionUnknown": "Second-device support not reported",
  "controls.empCaptionBuiltIn": "Multipoint built in · always on (2–3 devices)",
  "controls.empAlwaysOn": "Always on",
  "controls.empOnBadge": "On",
  "controls.empOffBadge": "Off",
  "controls.empBuiltInNotice":
    "Multipoint is built in and always on with this firmware (865.10 / S865 / ULTRA builds). Setting 36 has no off-switch here, so the earbuds report 0xFF and keep 2–3 device multipoint and iCloud Connect active automatically. There’s nothing to toggle: just pair your second device from its Bluetooth settings.",
  "controls.switchingSetup": "Switching setup",
  "controls.switchingSetupDesc":
    "One click {steps}. Settings this firmware doesn’t expose are skipped.",
  "controls.switchingStepMultipoint": "turns multipoint on",
  "controls.switchingStepSmartEmp": "selects Smart EMP",
  "controls.setUpSwitching": "Set up switching",
  "controls.switchingConfirmed":
    "Set. The earbuds report multipoint on and Smart EMP selected.",
  "controls.switchingUnconfirmed":
    "Smart EMP selected. This firmware doesn’t report multipoint, so two connections can’t be confirmed from here.",
  "controls.empUnknownNotice":
    "This firmware answers 0xFF for setting 36, so it doesn’t say whether multipoint is available or on, and there’s nothing to toggle. Smart EMP alone can’t confirm two connections; your devices’ Bluetooth settings show what’s connected.",
  "controls.switchingMode": "Switching mode",
  "controls.smartEmp": "Smart EMP",
  "controls.normalEmp": "Normal EMP",
  "controls.smartEmpHint":
    "Smart EMP: the earbuds try to follow whichever connected device starts playing.",
  "controls.normalEmpHint":
    "Normal EMP: the earbuds stay with the current device until it pauses.",
  "controls.empUnknownSuffix": " Only applies if this firmware has multipoint.",
  "controls.empSmartSuffix":
    " The mode on its own can’t confirm that two devices are connected.",
  "controls.empNoMode": "This firmware doesn’t expose a switching mode (setting 21).",
  "controls.icloudConnect": "iCloud Connect",

  "controls.stemRemapperTitle": "Stem Controls & Remapper",
  "controls.stemRemapperDesc":
    "Pick what each stem does. Changes save to the earbuds instantly and stick after reboots.",
  "controls.remapCaveat":
    "Some builds ignore these remaps and follow the press settings in iOS/macOS Bluetooth settings instead. If a change has no effect, set it there.",
  "controls.gesture": "Gesture",
  "controls.leftBud": "Left bud",
  "controls.rightBud": "Right bud",
  "controls.doubleTap": "Double-tap",
  "controls.doubleTapDesc": "Tap the stem twice",
  "controls.pressHold": "Press & hold",
  "controls.pressHoldDesc": "Squeeze and hold the stem",
  "controls.tripleTap": "Triple-tap",
  "controls.tripleTapDesc": "Three quick taps",
  "controls.fiveTaps": "Five taps",
  "controls.fiveTapsDesc": "Quick shortcut",
  "controls.badgeHold": "Hold",
  "controls.actVoiceControl": "Voice Control",
  "controls.actPlayPause": "Play / Pause",
  "controls.actNextTrack": "Next Track",
  "controls.actPrevTrack": "Previous Track",
  "controls.actAncTrans": "ANC ↔ Transparency",
  "controls.actAncOffTrans": "ANC → Off → Transparency",
  "controls.actOffTransAdaptive": "Off → Transparency → Adaptive",
  "controls.actCycleAll4": "Cycle all 4 modes",
  "controls.actToggleGameMode": "Toggle Game Mode",

  "controls.spatialAndFeatures": "Spatial & Features",
  "controls.sensorsAndFeatures": "Sensors & Features",
  "controls.spatialHeadTracking": "Spatial Audio · Head Tracking",
  "controls.spatialAudio": "Spatial Audio",
  "controls.htHeadTracked": "Head Tracked",
  "controls.htFixed": "Fixed",
  "controls.htBothBudsHint":
    "Wear both earbuds first. The firmware ignores spatial audio changes while a bud is out of your ear.",
  "controls.htNotSwitched": "Spatial audio didn’t switch to {label}",
  "controls.htNotSwitchedBody":
    "The earbuds stayed on {kept}. Put both earbuds in your ears and try again; the firmware ignores spatial audio changes while a bud is out of your ear.",
  "controls.headGestures": "Head Gestures",
  "controls.headGesturesDesc": "Nod to accept, shake to decline.",
  "controls.headGesturesHrDesc": "Nod or shake your head to answer calls.",
  "controls.gameMode": "Game Mode",
  "controls.gameModeDesc": "Low-latency audio.",
  "controls.inEarDetection": "In-Ear Detection",
  "controls.inEarDetectionDesc": "Pause when you take a bud out.",
  "controls.heySiri": "Hey Siri (Voice Control)",
  "controls.heySiriDesc": "Voice wake on the earbuds (called Voice Control in FlyCC).",
  "controls.voiceWake": "Voice Wake",
  "controls.voiceWakeDesc": "“Hey Siri” wake word on the earbuds.",
  "controls.caseChime": "Case Chime",
  "controls.caseChimeDesc":
    "Sound when the case opens or charges. Dock both buds in the case once after changing to sync it to the case speaker.",
  "controls.autoSwitchLr": "Auto-Switch L/R",
  "controls.autoSwitchLrDesc": "Either bud can act as primary.",
  "controls.touchOnlyWhenWorn": "Touch Only When Worn",
  "controls.touchOnlyWhenWornDesc":
    "Ignore stem presses while the bud is out of your ear.",
  "controls.answerCallsWith": "Answer calls with",
  "controls.nodAccepts": "Nod accepts",
  "controls.shakeAccepts": "Shake accepts",
  "controls.otherMotionDeclines": "The other motion declines.",
  "controls.headTrackingGyros": "Head-tracking gyros",
  "controls.calibrate": "Calibrate",
  "controls.syncBothBuds": "Sync both buds",
  "controls.gyroHint":
    "Lay both buds flat and still, then calibrate. Fixes drifting spatial audio.",
  "controls.gyroCalibrated": "Gyro calibrated",
  "controls.gyroCalibratedBody": "Spatial audio re-centred.",
  "controls.gyrosSynced": "Gyros synced",
  "controls.gyrosSyncedBody": "Both buds share the same centre.",

  "controls.pressSensTiming": "Press Sensitivity & Timing",
  "controls.pressSensDesc":
    "How hard you need to squeeze the stems. Higher % = more sensitive, so a lighter press registers; lower % needs a firmer press. Default is 75%. Saves automatically when you let go of the slider, no Apply button needed.",
  "controls.pressSaved": "{side} press sensitivity saved · {value}%",
  "controls.pressResetDone": "{side} press sensitivity reset to {value}%",
  "controls.pressNotApplied": "{side} press sensitivity didn’t change",
  "controls.pressNotAppliedBody":
    "The earbuds still report {value}%. Make sure both buds are connected, then try again.",
  "controls.pressResetBtn": "Reset ({value}%)",
  "controls.pressResetTitle": "Reset {side} to the {value}% default",
  "controls.pressDefaultMark": "Default ({value}%)",
  "controls.leftStem": "Left stem",
  "controls.rightStem": "Right stem",
  "controls.light": "Light",
  "controls.firm": "Firm",
  "controls.sensitive": "Sensitive",
  "controls.pressSpeed": "Press speed · setting 19",
  "controls.pressSpeedHint":
    "How quickly double and triple presses must follow each other.",
  "controls.pressHoldDuration": "Press-and-hold duration",
  "controls.speedDefault": "Default",
  "controls.speedSlow": "Slow",
  "controls.speedSlowest": "Slowest",
  "controls.holdDefault": "Default",
  "controls.holdShorter": "Shorter",
  "controls.holdShortest": "Shortest",
  "controls.huilianHandshakeNote":
    "Huilian writes are sent only after the StarFun LFSR handshake verifies the earbuds. Each change is acknowledged by the earbuds before it shows here.",
  "controls.hrUpdateFailed": "HR setting update failed",

  // Extras (Hearing Assistance, YfyExtras, HrExtras)
  "extras.hearingTitle": "Hearing Assistance",
  "extras.hearingDesc":
    "Custom transparency: amplify voices and quiet sounds around you, tuned per ear. Works in Transparency mode.",
  "extras.hearingSplitLr": "Split L/R",
  "extras.hearingReading": "Reading hearing settings…",
  "extras.hearingPutBothIn":
    "Put both buds in your ears to hear changes as you make them.",
  "extras.hearingSwitchTrans": "Switch to Transparency",
  "extras.hearingCustomTrans": "Custom Transparency",
  "extras.hearingCustomTransDesc": "Turn on hearing assistance.",
  "extras.hearingConvBoost": "Conversation Boost",
  "extras.hearingConvBoostDesc":
    "Focus on the person talking in front of you.",
  "extras.hearingTuningProfile": "Tuning profile",
  "extras.hearingStrength": "Strength",
  "extras.hearingBalanced": "Balanced",
  "extras.hearingVocalRange": "Vocal Range",
  "extras.hearingBrightness": "Brightness",
  "extras.hearingSoft": "Soft",
  "extras.hearingMid": "Mid",
  "extras.hearingStrong": "Strong",
  "extras.hearingAmplification": "Amplification",
  "extras.hearingBalance": "Balance",
  "extras.hearingTone": "Tone",
  "extras.hearingAmbientNr": "Ambient noise reduction",
  "extras.hearingSofter": "Softer",
  "extras.hearingLouder": "Louder",
  "extras.hearingDarker": "Darker",
  "extras.hearingBrighter": "Brighter",
  "extras.hearingMax": "Max",
  "extras.callAndInEarTitle": "Call Control & In-Ear Sensitivity",
  "extras.inEarSensTitle": "In-Ear Detection Sensitivity",
  "extras.callControlTitle": "Call Control",
  "extras.earAdaptTitle": "Ear Adaptation",
  "extras.endCallGesture": "End call gesture · setting 26",
  "extras.inEarSensorSens": "In-ear sensor sensitivity · settings 31 & 32",
  "extras.maxControlsTitle": "AirPods Max Controls",
  "extras.hrNoiseStrengthTitle": "Noise Control Strength",
  "extras.hrAncStrength": "ANC Strength",
  "extras.hrTransLevel": "Transparency Level",
  "extras.hrAudioExtrasTitle": "Audio & Extra Features",
  "extras.hrStemPressTitle": "Stem Controls & Press Sensitivity",
  "extras.endCallOnce": "Press once",
  "extras.endCallTwice": "Press twice",
  "extras.endCallOnceHint": "Single press ends an active call",
  "extras.endCallTwiceHint": "Double press ends an active call",
  "extras.endCallOnceDesc": "Press the stem once to hang up during a phone call.",
  "extras.endCallTwiceDesc": "Press the stem twice to hang up, preventing accidental disconnects.",
  "extras.endCallAria": "End call gesture",
  "extras.lrAdaptTitle": "Left / Right Ear Adapt",
  "extras.lrAdaptDesc": "Automatically adapts audio channels if buds are swapped.",
  "extras.headDetection": "Head detection",
  "extras.leftBud": "Left bud",
  "extras.rightBud": "Right bud",
  "extras.inEarSensDesc": "Adjusts the proximity sensor threshold for wear detection. Higher % = more sensitive. Default is {value}%.",
  "extras.inEarSliderAria": "{side} in-ear sensitivity",
  "extras.lessSensitive": "Less sensitive (0%)",
  "extras.moreSensitive": "More sensitive (100%)",
  "extras.inEarSaved": "{side} in-ear sensitivity saved · {value}%",
  "extras.inEarResetDone": "{side} in-ear sensitivity reset to {value}%",
  "extras.crownEyebrow": "Digital Crown · setting 24",
  "extras.crownAria": "Digital Crown volume direction",
  "extras.crownBackToFront": "Back to front",
  "extras.crownFrontToBack": "Front to back",
  "extras.crownDesc": "Rotation direction to increase volume.",
  "extras.ancBtnEyebrow": "ANC Button Cycle · setting 25",
  "extras.ancBtnAria": "Noise control button cycle",
  "extras.ancBtnDesc": "Modes cycled when pressing the noise control button.",
  "extras.maxStyleEyebrow": "Headset Style · setting 27",
  "extras.maxStyleAria": "AirPods Max headset style",
  "extras.hrKeepOneMode": "Keep at least one mode selected",
  "extras.hrKeepOneModeBody": "BullSuper requires at least one Noise Control mode in the stem cycle.",
  "extras.hrStrengthDesc": "Fine-tune cancellation depth and transparency pass-through level. Each slider applies when its mode is active.",
  "extras.hrGentle": "Gentle",
  "extras.hrMaximum": "Maximum",
  "extras.hrSubtle": "Subtle",
  "extras.hrFullPassThrough": "Full pass-through",
  "extras.hrGestureOff": "Turn on Head Gestures above to choose nod vs shake.",
  "extras.hrDoubleTapAction": "Double-tap action",
  "extras.hrHoldAction": "Press & hold action",
  "extras.hrStemActionAria": "{side} stem action",
  "extras.hrCycleModes": "Modes included in stem cycle",
  "extras.hrCycleDesc": "Holding the stem cycles through the checked modes. At least one must stay enabled.",
  "extras.hrTapSens": "Tap sensitivity",
  "extras.hrPressSens": "Press sensitivity",
  "extras.hrSensAria": "{side} sensitivity",
  "extras.hrSensDesc": "Higher values are more sensitive (a lighter press registers). Put the buds back in the case and take them out if a sensitivity change doesn’t apply right away.",
  "extras.hrEqSet": "EQ set to {name}",
  "extras.infoProduct": "Product",
  "extras.infoMaker": "Maker",
  "extras.infoEarbudHw": "Earbud HW",
  "extras.infoCaseHw": "Case HW",
  "extras.infoCaseFw": "Case FW",
  "extras.infoForm": "Form",
  "extras.infoDeviceId": "Device ID",
  "extras.infoMade": "Made",
  "extras.infoFwUpdates": "Firmware updates",
  "extras.infoRecovery": "Recovery",
  "extras.infoRecoveryVal": "Incomplete firmware update — open Firmware tab",
  "extras.infoWarning": "Warning",
  "extras.infoVersionMismatch": "Left and right firmware differ",
  "extras.infoSingleBud": "Only one bud connected — take both out",
  "extras.infoCharging": "Charging {sides}",
  "extras.hlNeedsConnection": "Needs a Huilian connection.",
  "extras.hearingNotSaved": "Hearing settings not saved",
  "extras.hearingSwitchedTrans": "Switched to Transparency mode",
  "extras.hearingEarA": "Ear A (Primary)",
  "extras.hearingEarB": "Ear B (Partner)",
  "extras.hearingVoiceBoost": "Voice Boost",
  "extras.hearingVoiceBoostAria": "{ear} voice boost",

  // Pro DSP Controls
  "dsp.eyebrow": "Pro DSP · Live Tuning",
  "dsp.title": "Transparency, Latency & Acoustic Tools",
  "dsp.gainTitle": "ANC & Transparency Gain Trim",
  "dsp.gainDesc":
    "Additive runtime trim — factory per-unit calibration stays untouched. Lower Transparency (−2 to −4 dB) to cut hiss, or boost (+2 to +4 dB) for louder ambient pass-through.",
  "dsp.transGain": "Transparency gain",
  "dsp.ancGain": "ANC gain trim",
  "dsp.applyAndSave": "Apply & Save",
  "dsp.reset0db": "Reset 0 dB",
  "dsp.gainSaved": "ANC / Transparency gain saved",
  "dsp.gainFailed": "Couldn’t update gain",
  "dsp.latencyTitle": "A2DP Audio Latency Tuner",
  "dsp.latencyDesc":
    "5 ms hardware steps (NVKEY 0xE440). Lower Game Mode to 80 ms (vs ~125 ms retail AirPods Pro 3) — minimal range tradeoff.",
  "dsp.latencyUnsupported": "This firmware didn’t expose NVKEY 0xE440.",
  "dsp.presetStock": "Stock (140 / 100 ms)",
  "dsp.presetLowLatency": "Low Latency (120 / 80 ms)",
  "dsp.presetUltraGaming": "Ultra Gaming (100 / 70 ms)",
  "dsp.normalLatency": "Normal mode latency",
  "dsp.gameLatency": "Game Mode latency",
  "dsp.saveLatency": "Save Latency",
  "dsp.stockLatencyBtn": "Stock 140/100 ms",
  "dsp.latencySaved": "A2DP latency updated on both buds",
  "dsp.latencySavedBody":
    "Normal {normal} ms · Game Mode {game} ms (takes effect on next play/pause or Game Mode toggle).",
  "dsp.latencyFailed": "Couldn’t update latency",
  "dsp.chimeTitle": "Global Chime & Prompt Volume",
  "dsp.chimeDesc":
    "Sets the loudness of every connect, noise-control and low-battery chime on both buds (NVKEY 0xE084, stock 13/15). Lower it to tame loud firmware sound effects; the change applies immediately, no reflash needed.",
  "dsp.chimeHowTo":
    "Drag the slider, then press Save. Toggle noise control to hear the new level.",
  "dsp.chimeQuiet": "Quiet (0)",
  "dsp.chimeLoud": "Loud (15)",
  "dsp.chimeUnsupported": "Not reported on this firmware.",
  "dsp.chimeLevel": "Chime level",
  "dsp.saveChimeLevel": "Save Chime Level",
  "dsp.stock13": "Stock (13)",
  "dsp.chimeSaved": "Chime volume updated",
  "dsp.chimeSavedBody":
    "Global chime & prompt level set to {level}/{max} on both buds.",
  "dsp.chimeFailed": "Couldn’t update chime volume",
  "dsp.fitTitle": "Ear Tip Fit Test & Ambient Sensors",
  "dsp.fitDesc":
    "Run Airoha’s built-in acoustic seal check (keep both buds in your ears) or sample live ambient noise & wind detection.",
  "dsp.testingSeal": "Testing seal…",
  "dsp.runFitTest": "Run Ear Tip Fit Test",
  "dsp.fitExperimental":
    "Experimental: on some AB1571AM builds this command dropped the Bluetooth link and may write a fit-test setting. Only run it if you can re-pair.",
  "dsp.fitRunAnyway": "Run anyway",
  "dsp.fitCancel": "Cancel",
  "dsp.readAmbientWind": "Read Ambient / Wind",
  "dsp.goodSeal": "Good seal",
  "dsp.adjustFit": "Adjust fit",
  "dsp.notDetected": "Not detected",
  "dsp.fitComplete": "Ear Tip Fit Test complete",
  "dsp.fitStopped": "Ear Tip Fit Test stopped",
  "dsp.envUnavailable": "Ambient telemetry unavailable",
  "dsp.envUnavailableBody":
    "Switch into ANC or Transparency mode with both buds in-ear to read live ambient & wind sensors.",
  "dsp.envFailed": "Couldn’t read ambient sensors",
  "dsp.envLevel": "Env level {level}",
  "dsp.ambientDb": "Ambient {db} dB",
  "dsp.windDetected": "Wind detected",
  "dsp.calmNoWind": "Calm (no wind)",

  // Equalizer Tab
  "eq.eyebrowHl": "10-band custom EQ · StarFun 0xC0 A3",
  "eq.eyebrowYfy": "10-band parametric EQ · RACE 0x0E03",
  "eq.eyebrowBt": "10-band parametric EQ · Bluetrum EQ0# (live, TWS-synced)",
  "eq.applyBt": "Apply to both buds (live)",
  "eq.btLiveNote":
    "Bluetrum EQ runs live in RAM and is synced to both buds over TWS. It resets when the earbuds reboot, so keep your curve here or as a share code. There are no flash slots on this chipset.",
  "eq.presetNameAria": "Preset name",
  "eq.peak": "Peak {val} dB",
  "eq.peakTitle": "Headroom is applied automatically",
  "eq.onEarbuds": "On earbuds",
  "eq.notApplied": "Not applied",
  "eq.dragHint":
    "Drag a node to move frequency and gain (hold Shift to lock frequency). Double-click a fader to zero it.",
  "eq.freq": "Freq",
  "eq.lowShelf": "Low shelf",
  "eq.peakFilter": "Peak",
  "eq.highShelf": "High shelf",
  "eq.filterType": "Filter type",
  "eq.resetBand": "Reset band",
  "eq.curatedPresets": "Curated presets",
  "eq.resetAll": "Reset all",
  "eq.preset.flat": "Flat",
  "eq.preset.flatDesc": "Neutral reference with 0 dB across all 10 bands",
  "eq.preset.airpods-target": "Pro 3 Balanced",
  "eq.preset.airpods-targetDesc":
    "Tight sub-bass, clean mids, smooth upper treble",
  "eq.preset.bass-boost": "Deep Bass",
  "eq.preset.bass-boostDesc": "Punchy low end without muddying vocals",
  "eq.preset.vocal": "Vocal Clarity",
  "eq.preset.vocalDesc": "Forward voices and podcasts, reduced boominess",
  "eq.preset.v-shape": "Energetic V",
  "eq.preset.v-shapeDesc": "Lively lows and crisp sparkling highs",
  "eq.preset.treble-smooth": "Warm & Smooth",
  "eq.preset.treble-smoothDesc":
    "Tames harsh sibilance for long listening sessions",
  "eq.sendEyebrow": "Send to earbuds",
  "eq.applyAndSave": "Apply & Save",
  "eq.hrNotice":
    "Custom 10-band EQ is available on TigerBuilder and Huilian earbuds.",
  "eq.offlineNotice":
    "Design freely without earbuds. Connect your earbuds to preview and save it.",
  "eq.autoPreview": "Auto-preview as you drag",
  "eq.autoPreviewDesc":
    "Hear slider changes right away while music plays (temporary until you save).",
  "eq.previewTemp": "Preview on Earbuds (Temporary)",
  "eq.liveFailed": "Live EQ failed",
  "eq.appliedLive": "EQ applied live",
  "eq.rejectedCurve": "The earbuds did not accept the live preview",
  "eq.rejectedCurveBody":
    "Nothing was changed. Play some music and try again, or save the curve to a slot. Saving does not need the preview.",
  "eq.builtInSoundPreset": "Built-in sound preset",
  "eq.hlSoundPresetDesc":
    "Switches the earbuds’ built-in sound profile. A live preview curve stays on top until you put the buds back in the case.",
  "eq.savePermanently":
    "Save permanently (stays after putting buds in case)",
  "eq.slot": "Slot {n}",
  "eq.saveToBuds": "Save to Buds",
  "eq.saveFailed": "Save failed",
  "eq.savedSlot": "Saved permanently to Slot {slot} on both buds",
  "eq.savedSlotActive":
    "Saved permanently to Slot {slot} (Preset {preset} active) on both buds",
  "eq.rejectedSlot": "Earbuds rejected the slot write",
  "eq.builtInEqPreset": "Built-in EQ preset",
  "eq.default": "Default",
  "eq.presetN": "Preset {n}",
  "eq.presetSwitchFailed": "Preset switch failed",
  "eq.builtInEqDesc":
    "Switches between the earbuds’ built-in factory sound profiles (Default = stock tuning). Any temporary preview above overrides it until the buds go back in the case.",
  "eq.shareEyebrow": "AirReps Discord",
  "eq.shareTitle": "Share Code",
  "tuning.eyebrow": "Hearing-based layer",
  "tuning.title": "Personal Tuning",
  "tuning.intro": "A short listening test (about 4 minutes) plays quiet tones in each ear. Studio turns the result into a gentle boost where you hear a little less, layered on top of whichever EQ you pick.",
  "tuning.connectFirst": "Connect your earbuds first, so the result is saved for this pair.",
  "tuning.start": "Start listening test",
  "tuning.retake": "Retake test",
  "tuning.layerOn": "Layer on",
  "tuning.layerOff": "Layer off",
  "tuning.summary": "Your layer adds up to {val} dB",
  "tuning.measured": "Measured {date}",
  "tuning.applyLayer": "Apply Personal Tuning",
  "tuning.applyLayerDesc": "Adds your layer to the EQ you preview or save to the earbuds.",
  "tuning.amount": "Amount",
  "tuning.volumeTitle": "Set a moderate volume first",
  "tuning.volumeBody": "Put both earbuds in, go somewhere quiet and set your device volume to about half. Play the sample tone: it should be clearly audible but comfortable. Do not change the volume during the test.",
  "tuning.howItWorks": "You will hear short beeps in one ear at a time. Answer after each one. The beeps get quieter until you can just hear them.",
  "tuning.sampleTone": "Play sample tone",
  "tuning.volumeReady": "Volume is set, start",
  "tuning.progress": "Tone {n} of {total}",
  "tuning.playing": "Playing",
  "tuning.listening": "Your answer",
  "tuning.leftEar": "Left ear",
  "tuning.rightEar": "Right ear",
  "tuning.question": "Did you hear the beeps?",
  "tuning.heard": "I hear it",
  "tuning.notHeard": "I don't",
  "tuning.playAgain": "Play again",
  "tuning.noAudio": "Web Audio is unavailable in this browser.",
  "tuning.disclaimer": "Not a medical hearing test. The layer only boosts, by at most +{max} dB, and is saved in this browser for the connected earbuds.",
  "tuning.badge": "+ Personal Tuning",
  "tuning.badgeTitle": "Your Personal Tuning layer is added to this curve when it is sent to the earbuds",
  "tuning.noResult": "No tones were heard, so there was nothing to measure. Your previous result was kept. Check the volume and that both earbuds are in, then try again.",
  "tuning.sessionOnly": "These earbuds don't report an address or serial, so the result can't be saved for this pair. It applies until you disconnect.",
  "fms.eyebrow": "A/B listening",
  "fms.title": "Find My Sound",
  "fms.intro": "Compare two versions of the same music for 10 rounds and pick the one you like. Each pick narrows down your bass, mids, presence and treble until a personal EQ is left.",
  "fms.source": "Music",
  "fms.sourceReference": "Reference loop",
  "fms.sourceFile": "Your track",
  "fms.noFile": "No file chosen",
  "fms.chooseFile": "Choose audio file",
  "fms.fileTooLarge": "That file is too long to load here. Pick a shorter clip (2 minutes or less).",
  "fms.decodeFailed": "This browser could not read that audio file.",
  "fms.noSource": "No music to play.",
  "fms.flatHint": "Tip: set the earbuds to a flat EQ first so they do not colour the comparison.",
  "fms.start": "Start",
  "fms.round": "Round {n} of {total}",
  "fms.dim.bass": "Bass",
  "fms.dim.mids": "Mids",
  "fms.dim.presence": "Presence",
  "fms.dim.treble": "Treble",
  "fms.nowPlaying": "Playing",
  "fms.tapToListen": "Tap to listen",
  "fms.switchHint": "Switch between A and B as often as you like. Both play at matched loudness.",
  "fms.preferA": "I prefer A",
  "fms.preferB": "I prefer B",
  "fms.noDifference": "No difference",
  "fms.play": "Play",
  "fms.pause": "Pause",
  "fms.resultTitle": "Your sound",
  "fms.yours": "Yours",
  "fms.flat": "Flat",
  "fms.again": "Start over",
  "fms.save": "Use as my EQ",
  "fms.saveHint": "Loads it into the editor above as your own curve. Preview it live or save it to an earbud slot like any custom EQ.",
  "fms.presetName": "Find My Sound",
  "fms.savedToast": "Loaded “{name}” into the editor",
  "eq.shareDesc":
    "Post your curve in the AirReps Discord as a single line. Anyone can paste it here to load the exact same 10 bands.",
  "eq.shareCodeCopied": "Share code copied",
  "eq.sharesAs":
    "Shares as “{name}”, all 10 bands with frequency, gain, Q and on/off.",
  "eq.importCode": "Import share code or AutoEQ .txt",
  "eq.loadedToast": "Loaded “{name}”",
  "eq.importModalTitle": "Import EQ curve",
  "eq.loadCurve": "Load curve",
  "eq.pastePrompt": "Paste an",
  "eq.pastePromptAutoEq": "code or AutoEQ / Squiglink .txt filters:",
  "eq.uploadTxt": "Upload .txt",
  "eq.autoeqDetected": "AutoEQ / EqualizerAPO ({count} bands)",
  "eq.autoeqPreamp": "Preamp {val} (auto-headroom handles clipping on buds)",
  "eq.autoeqTruncated": "Loaded first 10 filters ({dropped} omitted)",
  "eq.autoeqSkipped": "Skipped {count} unsupported filter(s)",
  "eq.fileTooLarge": "File is too large (max 128 KB for EQ text files).",

  // Identity Tab
  "identity.passportEyebrow": "Device passport",
  "identity.chipset": "Chipset",
  "identity.firmware": "Firmware",
  "identity.sdk": "SDK",
  "identity.built": "Built",
  "identity.btAddress": "BT address",
  "identity.battery": "Battery",
  "identity.demoData": "Demo data",
  "identity.btNameTitle": "Bluetooth Name",
  "identity.storedName": "Stored name",
  "identity.outOfSync": "Out of sync",
  "identity.outOfSyncTitle":
    "Not every name copy on the earbuds matches this one.",
  "identity.notSet": "Not set (firmware default)",
  "identity.anotherCopyReads": "Another copy reads",
  "identity.newName": "New name",
  "identity.bytesUnit": "bytes",
  "identity.rename": "Rename",
  "identity.reapply": "Reapply",
  "identity.nameControlErr":
    "Bluetooth name cannot contain line breaks or control characters.",
  "identity.nameTooLong": "Name exceeds the {max}-{unit} limit.",
  "identity.unitByte": "byte",
  "identity.unitChar": "character",
  "identity.verifiedReadBack": "Verified on read-back:",
  "identity.savedPrefix": "Saved. ",
  "identity.forgetRepairHint":
    "Forget and re-pair on your devices so they pick up the new name.",
  "identity.nameMismatchNotice":
    "The earbuds’ name copies don’t all match, so iPhones and Macs may still show an older name.",
  "identity.reapplyHint": "Reapply to write this name to every copy.",
  "identity.saveAllCopiesHint": "Saving a name writes every copy.",
  "identity.nameHelp":
    "The name your phone and computer show in Bluetooth settings.",
  "identity.nameHelpBytes":
    "1–{max} bytes; accented letters and emoji take 2–4 bytes each.",
  "identity.nameHelpChars": "1–{max} characters.",
  "identity.renameFailed": "Rename failed",
  "identity.renameRefused": "The earbuds didn’t accept the new name.",
  "identity.hrReadbackDiffTitle": "Earbuds read back a different name",
  "identity.hrReadbackDiffBody": "Stored name is “{name}”.",
  "identity.driftNotice": "The last firmware update reset your buds’ identity",
  "identity.driftCalled": "— they were called",
  "identity.driftNow": "and now show up as",
  "identity.driftSerialWas": "serial was",
  "identity.keepNew": "Keep new",
  "identity.serialNumber": "Serial Number",
  "identity.serialNumbers": "Serial Numbers",
  "identity.currentSerial": "Current serial",
  "identity.currentCaseSerial": "Current case serial",
  "identity.newSerial": "New serial",
  "identity.serialAsciiErr":
    "Use printable ASCII characters only (no accented letters or emoji).",
  "identity.serialTooLong": "Too long: maximum {max} characters.",
  "identity.serialTooShort": "Too short: at least {min} characters.",
  "identity.serialHelpYfy":
    "{min} to {max} letters and digits. On many models the iPhone only gets the first 10. Written to both buds over the partner relay, then read back to confirm.",
  "identity.serialStoredTooLong":
    "This serial has {count} characters, and the firmware takes no more than {max}. Because of that, the iPhone gets neither the model nor the serial number. Write one with 10 characters below, put both earbuds in the closed case for about 10 seconds, then connect them to the iPhone again.",
  "identity.serialHelpHr":
    "Printable ASCII, up to {max} characters. Each serial is read back after writing to confirm.",
  "identity.serialSynced": "Synced to the partner bud too. ",
  "identity.serialNotSynced":
    "Partner bud didn’t confirm. Take both buds out and write again. ",
  "identity.serialIosHint":
    "On iPhone, forget the earbuds and re-pair (or reconnect) to see the new serial.",
  "identity.serialLeftHw": "Left bud hardware serial",
  "identity.serialRightHw": "Right bud hardware serial",
  "identity.modelNumber": "Model number",
  "identity.serialBackupWarn":
    "Write down the original serial before you change it, so you can always restore it:",
  "identity.caseSerialBackupWarn":
    "Write down your original case serial before changing it:",
  "identity.serialWriteFailed": "Serial write failed",
  "identity.serialRestoreFailed": "Serial restore failed",
  "identity.hlSerialReadOnly":
    "Huilian firmware reports the serial read-only over StarFun. It’s shown here and on your QC card.",
  "identity.chip": "Chip",
  "identity.productModel": "Product model",
  "identity.productType": "Product type",
  "identity.manufacturer": "Manufacturer",
  "identity.earbudHw": "Earbud hardware",
  "identity.caseHw": "Case hardware",
  "identity.caseFw": "Case firmware",
  "identity.otaVersion": "OTA version",
  "identity.caseSerialLabel": "Case serial (AT+SN=)",
  "identity.leftBudSerialLabel": "Left bud serial (AT+SNL=)",
  "identity.rightBudSerialLabel": "Right bud serial (AT+SNR=)",
  "identity.hrSerialVerified":
    "{label} verified on read-back: {val}. Re-pair on iOS to refresh the displayed serial.",
  "identity.hrSerialMismatch":
    "{label} read back as {actual} instead of {expected}. Check that both buds are out of the case and try again.",
  "identity.copiedToast": "{label} copied",

  // iPhone identity check (Pro 3 V7 TB / S865 and Pro 2 V5.3 TB / S705)
  "identity.check.title": "iPhone identity check",
  "identity.check.eyebrow": "NVKEY 0xFB00 – 0xFB24",
  "identity.check.intro":
    "Does your iPhone show these earbuds’ model and serial number as unknown, or are features missing? The earbuds only introduce themselves to iOS when their identity records are stored and Apple mode is on. This check reads them from both earbuds and tells you what it finds. It changes nothing.",
  "identity.check.run": "Run check",
  "identity.check.rerun": "Check again",
  "identity.check.hint": "Takes a few seconds. Keep both earbuds out of the case.",
  "identity.check.failed": "Identity check failed",
  "identity.check.colRecord": "Record",
  "identity.check.colConnected": "Connected earbud",
  "identity.check.colPartner": "Partner earbud",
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
  "identity.check.cellModeOn": "On · {hex}",
  "identity.check.cellModeOff": "Off · {hex}",
  "identity.check.cellNotChecked": "Not checked yet",
  "identity.check.cellNotReached": "Not reached",
  "identity.check.valuesHidden":
    "Serial numbers and the build number are only checked for being there and for their length. The check does not show their values, masks what it reads in the packet console, and never puts them into a problem report.",
  "identity.check.okTitle": "All eight records are stored and Apple mode is on",
  "identity.check.okBody":
    "Both earbuds have everything iOS asks for, so your iPhone should show the model and serial number.",
  "identity.check.okGapsTitle": "Your iPhone should get the model and serial number",
  "identity.check.okGapsBody":
    "The records this ULTRA version needs are stored, and Apple mode is on. For any other record that is missing or too long, it sends a default value instead.",
  "identity.check.neededBody":
    "This ULTRA version needs the Apple mode switch, the main serial number and the model number. When one of them is missing or too long, the earbuds do not send their details to the iPhone. iOS then shows the model and serial number as unknown and may hide features.",
  "identity.check.okStill":
    "If it still shows them as unknown, the cause is something else. Please tell us:",
  "identity.check.okOneTitle": "The connected earbud is fine",
  "identity.check.okOneBody":
    "It stores all eight records and Apple mode is on. The partner earbud keeps its own copy and could not be reached, so it was not checked. Take both earbuds out of the case and check again.",
  "identity.check.missingTitle": "Identity records are missing",
  "identity.check.missingBody":
    "When even one of the eight is missing, the earbuds do not send their details to the iPhone. iOS then shows the model and serial number as unknown and may hide features.",
  "identity.check.modeOffTitle": "Apple mode is switched off",
  "identity.check.modeOffBody":
    "The Apple mode switch is stored as 0. While it is off, the earbuds do not send their details to the iPhone. iOS then shows the model and serial number as unknown and may hide features.",
  "identity.check.budMissing": "{bud}: missing {list}",
  "identity.check.budTooLong": "{bud}: too long: {list}",
  "identity.check.cellTooLong": "{n} bytes, max {max}",
  "identity.check.tooLongTitle": "A stored record is too long",
  "identity.check.tooLongBody":
    "When one record is longer than the firmware accepts, the earbuds drop all eight records and do not send their details to the iPhone. iOS then shows the model and serial number as unknown and may hide features.",
  "identity.check.tooLongFix":
    "To fix it, write a main serial number with 10 characters under Serial Number on this page. Put both earbuds in the closed case for about 10 seconds, then connect them to the iPhone again.",
  "identity.check.budModeOff": "{bud}: Apple mode is off",
  "identity.check.noRepair":
    "Studio has no one-click repair for this yet. Please report it so the maintainers can collect cases like yours. The report carries this result, without any serial numbers.",
  "identity.check.enableAppleModeBtn": "Enable Apple Mode (0xFB00)",
  "identity.check.enablingAppleMode": "Enabling Apple Mode…",
  "identity.check.enableAppleModeHint":
    "The serial and model records your iPhone needs are intact on both earbuds. Only the Apple mode switch (0xFB00) is off or not stored. Studio can set it to 1 on both earbuds without touching your serials or custom name.",
  "identity.check.enableAppleModeDoneTitle": "Apple Mode enabled on both earbuds",
  "identity.check.enableAppleModeDoneBody":
    "Verified 0xFB00 = 01 on both earbuds. Put both earbuds in the case, close the lid for about 10 seconds, then connect them to your iPhone. The model, the serial number and features such as Live Translation can take a while to appear: one owner had to wait about 20 minutes and connect once more. If nothing changes, use Forget This Device on the iPhone and pair again.",
  "identity.check.enableAppleModeNeedsUltra":
    "One-click Apple Mode repair needs {firmware} on both earbuds. Flash it first, then run this check again.",
  "identity.check.enableAppleModeNeedsPartner":
    "Connect both earbuds out of the case and re-run the check before enabling Apple Mode.",
  "identity.check.enableAppleModeFailed": "Could not enable Apple Mode",
  "identity.check.inconclusiveTitle": "Some records could not be read",
  "identity.check.inconclusiveBody":
    "Not every read got an answer ({count} did not), so there is no verdict yet. A read that gets no answer does not mean the record is missing. Keep both earbuds out of the case and close to this device, then check again.",
  "identity.check.inconclusiveStill": "If the same records keep failing, please tell us:",
  "identity.check.partnerNotChecked":
    "The partner earbud could not be reached, so only the connected one was checked.",

  // Advanced Lab Tab
  "lab.title": "Advanced Lab",
  "lab.subtitle":
    "For modders: flash dumps, raw NVKEYs and live packets. Writes here skip the friendly guard rails.",
  "lab.backToControls": "Back to Controls",
  "lab.dumperTitle": "Firmware Dumper",
  "lab.readOnly": "Read-only",
  "lab.dumperDesc":
    "Back up a flash region straight to a .bin on your computer. It only reads pages; nothing on the earbuds changes.",
  "lab.dumperNeedsYfy":
    "The dumper talks Airoha RACE, so it needs TigerBuilder / Airoha (YFY) earbuds.",
  "lab.dumperConnectFirst":
    "Connect TigerBuilder / Airoha earbuds to dump flash.",
  "lab.dumpPreset.rofs-chimes": "Chimes & Voice Prompts (ROFS)",
  "lab.dumpPreset.rofs-chimesDesc":
    "0x46F000 · 192 KB (~5 sec) — all MP3 chimes & voice prompts",
  "lab.dumpPreset.nvdm-config": "NVDM / Settings & ANC Backup",
  "lab.dumpPreset.nvdm-configDesc":
    "0x7E0000 · 128 KB (~4 sec) — backup serial, ANC, EQ & settings",
  "lab.dumpPreset.bootloader": "Bootloader & Partition Table",
  "lab.dumpPreset.bootloaderDesc":
    "0x000000 · 80 KB (~3 sec) — partition layout & FOTA bootloader",
  "lab.dumpPreset.full-8mb": "Full 8 MB Flash Image",
  "lab.dumpPreset.full-8mbDesc":
    "0x000000 · 8 MB (~2–4 min) — complete firmware backup for modding",
  "lab.dumpPreset.full-4mb": "Full 4 MB Flash Image",
  "lab.dumpPreset.full-4mbDesc":
    "0x000000 · 4 MB (~1–2 min) — complete 4 MB flash backup for modding",
  "lab.dumpPreset.full-2mb": "Full 2 MB Flash Image",
  "lab.dumpPreset.full-2mbDesc":
    "0x000000 · 2 MB (~35–60 sec) — complete AB1562F 2 MB flash backup for modding",
  "lab.dumpPreset.custom": "Custom address range",
  "lab.dumpPreset.customDesc":
    "Read any 256-byte aligned hex range (up to 16 MB) without writing a single byte.",
  "lab.dumpCustomStart": "Start address (hex)",
  "lab.dumpCustomLength": "Length in bytes (hex)",
  "lab.dumpCustomSummary": "Range {start} – {end} · {size} ({pages} pages)",
  "lab.dumpSavePartial": "Save partial dump ({size} · {read}/{total} pages)",
  "lab.dumpPartialHint":
    "Saved {read} of {total} pages before stopping. Download the partial .bin below so your read progress isn’t lost.",
  "lab.dumpBtn": "Dump {size} to .bin",
  "lab.readingRegion": "Reading {label}…",
  "lab.pagesProgress": "{read}/{total} pages",
  "lab.etaEstimating": "estimating…",
  "lab.etaSec": "{sec}s left",
  "lab.etaMinSec": "{min}m {sec}s left",
  "lab.cancelDump": "Cancel dump",
  "lab.dumpComplete": "Dump complete",
  "lab.dumpCancelled": "Dump cancelled",
  "lab.dumpCancelledBody": "Nothing was written to the earbuds.",
  "lab.savedInSec": "Saved {size} in {sec}s",
  "lab.downloadAgain": "Download again",
  "lab.dumpSidesTitle": "Choose which chip to dump",
  "lab.dumpSidesDesc":
    "Dual-chip H25: choose Left, Right, or both cups. Dumping the relayed cup requires both cups to be linked.",
  "lab.dumpSideLeft": "Left chip",
  "lab.dumpSideRight": "Right chip",
  "lab.dumpSideAgent": "direct (connected)",
  "lab.dumpSideRelay": "via relay",
  "lab.dumpSideChecking": "checking side…",
  "lab.dumpSideUnknown": "side not confirmed",
  "lab.dumpSideUnresolved":
    "Couldn’t confirm which cup is Left/Right. Reconnect both cups and retry.",
  "lab.dumpRetrySide": "Retry side check",
  "lab.dumpSelectAtLeastOne": "Select at least one chip to dump.",
  "lab.dumpSideNotLinked":
    "{side} isn’t linked. Reconnect both cups or deselect it.",
  "lab.dumpDoneBoth": "Selected chips dumped in {sec}s",
  "lab.nvkeyTitle": "NVKEY Inspector",
  "lab.nvkeyAirohaOnly":
    "NVKEYs are an Airoha RACE feature. {chip} earbuds don’t expose them.",
  "lab.qkSerial": "Serial",
  "lab.qkFwVersion": "FW version",
  "lab.qkAacCodec": "AAC codec",
  "lab.f204Notice":
    "0xF204 is the AAC codec switch. It is not the multipoint (two-device) setting. Turning it off drops the earbuds to the SBC codec, which sounds worse, until it is turned back on. Reading it is safe. Note the current value before you change it: every write here needs the two-step confirmation on the Write button.",
  "lab.qkBtName": "BT name",
  "lab.qkModel": "Model",
  "lab.emptyBytes": "(empty: 0 bytes)",
  "lab.bytesCount": "{n} bytes",
  "lab.hexCopied": "Hex copied",
  "lab.writeValue": "Write value",
  "lab.hexInvalid": "Hex must be pairs of 0–9 / a–f",
  "lab.relayPartner": "Relay to partner bud",
  "lab.clickAgainWrite": "Click again to write {key}",
  "lab.wroteBytes": "Wrote {n} bytes to {key}",
  "lab.relayedPartner": "Relayed to partner bud.",
  "lab.primaryOnly": "Primary bud only.",
  "lab.relayNoPartner":
    "Relay was on, but no partner bud was connected. Only the connected bud has the new value.",
  "lab.relayMismatch":
    "The partner bud reads back a different value, so it did not take the write. Only the connected bud has the new value.",
  "lab.relayUnreadable":
    "The partner bud could not be read back, so Studio can’t tell whether it took the write.",
  "lab.relayFailed":
    "The partner bud did not accept the relayed write. Only the connected bud has the new value.",
  "lab.identityKeyNotice":
    "0xFB00–0xFB24 are the iPhone identity records: serial numbers, model and the Apple mode switch. A wrong value here can stop the earbuds pairing as AirPods and is hard to undo. Read the key first and keep a note of its value. Relay to the partner bud starts off for these keys, and a value of a different length needs the key typed out. Don’t write 0xFB00 by hand.",
  "lab.identityReadFirst": "Read {key} first: identity keys can only be written after a read.",
  "lab.identityLengthChange":
    "The new value is {to} bytes, but {key} held {from} bytes. Type {key} to confirm the length change.",
  "lab.identityTypeKey": "Type {key} to confirm",
  "lab.nvkeyRejected": "Earbuds rejected the write to {key}",
  "lab.liveTransTitle": "Live Translation flag testing (865.10)",
  "lab.liveTransBody":
    "865.10 adds an extended flags byte (setting {settingId}, now {hex}) and new NVKEYs around 0xFC08/0xFC0C. What they control isn’t confirmed yet. Read and save the original bytes before you write, and share findings with a packet log.",
  "lab.consoleTitle": "Packet Console",
  "lab.consoleEyebrow": "{count} frames · newest last",
  "lab.pause": "Pause",
  "lab.resume": "Resume",
  "lab.copyLog": "Copy log",
  "lab.clearLog": "Clear log",
  "lab.copiedFrames": "Copied {n} frames",
  "lab.consoleEmpty": "Frames appear here as the app talks to the earbuds.",
  "lab.consolePaused": "Paused. New frames are still captured.",

  // Huilian firmware dump: resume after a disconnect
  "huilianDump.partialBadge": "Partial dump kept",
  "huilianDump.partialTitle": "Dump stopped at {percent}%",
  "huilianDump.partialBody":
    "The {region} dump was cut off. The {bytes} read so far are kept on this page until you close it. Put the earbuds in the case for a moment to wake them, reconnect, then resume.",
  "huilianDump.regionFull": "full flash",
  "huilianDump.regionToneEq": "TONE + EQ2P",
  "huilianDump.resume": "Resume dump",
  "huilianDump.startOver": "Start over",
  "huilianDump.resumedAt":
    "Resumed at {percent}%. The last chunk before the break was read again and matched.",
  "huilianDump.discardedIdentity":
    "A partial dump from another unit was discarded. This dump starts from the beginning.",
  "huilianDump.discardedLayout":
    "The partition table or flash size changed since the partial dump, so it was discarded. This dump starts from the beginning.",
  "huilianDump.discardedVerify":
    "The last chunk before the break read back differently, so the partial dump was discarded. This dump starts from the beginning.",
  "huilianDump.discardedNoIdentity":
    "These earbuds report no Bluetooth address or serial, so a partial dump can't be matched to them. This dump starts from the beginning.",
  "huilianDump.noResumeHint":
    "These earbuds report no Bluetooth address or serial, so a cut-off dump can't be resumed.",

  // Huilian FOTA Card
  "huilianFota.eyebrow": "Huilian StarFun OTA · 55 AA protocol",
  "huilianFota.title": "Huilian firmware flasher",
  "huilianFota.discretionBadge": "Discretion Advised",
  "huilianFota.bannerTitle":
    "Discretion Advised · Experimental Huilian Flashing",
  "huilianFota.bannerBody":
    "Huilian OTA flashing carries higher risk than TigerBuilder / Airoha FOTA. StarFun flashes Huilian earbuds one bud at a time sequentially: after the first bud finishes and reboots, reconnect and flash the second bud with the exact same .up image (unless your firmware supports dual-sync). Flashing the wrong .up build, disconnecting mid-index write, or letting a bud lose power can brick the earbuds.",
  "huilianFota.bannerTip":
    "Disconnect the earbuds from any other phone/device (multipoint off), keep both buds out of the case, and keep this tab open until done.",
  "huilianFota.step1": "1 · Huilian .up image",
  "huilianFota.officialServer": "Official StarFun OTA server",
  "huilianFota.checkOfficial": "Check official update",
  "huilianFota.updateAvailable": "Official update available",
  "huilianFota.alreadyLatest": "Already on latest StarFun build",
  "huilianFota.downloading": "Downloading{pct}",
  "huilianFota.downloadLoad": "Download & load {name}",
  "huilianFota.dropTitle": "Drop a Huilian StarFun .up firmware file",
  "huilianFota.dropDesc":
    "Verified locally: CONFIG header, partition table (FIRM & OTAP), CRC-16/CCITT and SHA-256. Nothing is uploaded.",
  "huilianFota.chooseUp": "Choose .up file",
  "huilianFota.useDemoUp": "Use small demo .up package",
  "huilianFota.parsing": "Parsing partitions & computing CRC-16 / SHA-256…",
  "huilianFota.validImage": "Valid Huilian .up image ({magic} header)",
  "huilianFota.copySha256": "Copy SHA-256",
  "huilianFota.shaCopied": "SHA-256 copied",
  "huilianFota.imageVersion": "Image version",
  "huilianFota.fileSize": "File size",
  "huilianFota.otaPayload": "OTA payload",
  "huilianFota.transferChunks": "Transfer chunks",
  "huilianFota.colPartition": "Partition",
  "huilianFota.colOffset": "Offset",
  "huilianFota.colLength": "Length",
  "huilianFota.colCrc": "CRC",
  "huilianFota.step2": "2 · Pre-flight",
  "huilianFota.recheckEarbuds": "Re-check earbuds",
  "huilianFota.versionMismatch":
    "Left and right buds report different firmware versions (C012 = 0x01). This is normal between Bud 1 and Bud 2 passes — finish flashing the remaining bud with the same .up file.",
  "huilianFota.checkBothTitle": "Both buds out of the case & connected",
  "huilianFota.connectFirst": "Connect Huilian earbuds first.",
  "huilianFota.singleBudReported":
    "Single-bud status reported (C012 = 0x02). Take both buds out.",
  "huilianFota.bothDetected": "Left and right buds detected.",
  "huilianFota.onlyOneBud":
    "Only one bud is reporting — take both buds out of the case.",
  "huilianFota.checkBatteryTitle": "Battery ≥ {min}% & not charging",
  "huilianFota.readingBattery": "Reading live battery from earbuds…",
  "huilianFota.chargingActive":
    "Charging bit active (Left {l}% · Right {r}%). Take both buds out of the case.",
  "huilianFota.batteryUnknown":
    "Left {l} · Right {r}. Take both buds out of the case.",
  "huilianFota.batteryLow":
    "Left {l}% · Right {r}%. Charge both buds to at least {min}% before flashing.",
  "huilianFota.checkOtaTitle": "Earbuds report OTA supported (C013)",
  "huilianFota.checkImageTitle": "Valid Huilian .up firmware parsed",
  "huilianFota.chooseUpHint": "Choose a Huilian .up file.",
  "huilianFota.validationFailed": "Selected file failed validation.",
  "huilianFota.ackPrefix": "Discretion advised:",
  "huilianFota.ackBody":
    "I understand Huilian OTA flashing is experimental and riskier than TigerBuilder FOTA, that a wrong or interrupted .up flash can brick my earbuds, and that I must keep both buds out of the case and reconnect if a second bud pass is required.",
  "huilianFota.step3": "3 · Flash",
  "huilianFota.flashBtn": "Flash Huilian firmware (Discretion Advised)",
  "huilianFota.stepPreflight": "Preflight",
  "huilianFota.stepPrepare": "Prepare",
  "huilianFota.stepTransfer": "Transfer",
  "huilianFota.stepVerify": "Verify",
  "huilianFota.stepReboot": "Reboot",
  "huilianFota.abortTransfer": "Abort transfer",
  "huilianFota.secondBudNotice":
    "Sequential bud pass finished ({side}). Once it reboots, reconnect to update the other bud with the same .up image.",
  "huilianFota.flashAnother": "Flash another bud / image",

  // HR FOTA Card
  "hrFota.eyebrow": "HR · BullSuper Dual-Bud FOTA",
  "hrFota.title": "Update HR firmware",
  "hrFota.loadDemoBins": "Load demo L+R bins",
  "hrFota.backupSavedTitle": "Pre-update HR backup saved",
  "hrFota.backupSavedHint": "Restore if your firmware update reset them.",
  "hrFota.step1": "1 · HR Firmware Package(s)",
  "hrFota.modeDual": "Dual L + R .bin",
  "hrFota.modeSingle": "Single .bin",
  "hrFota.leftBin": "Left earbud (.bin)",
  "hrFota.rightBin": "Right earbud (.bin)",
  "hrFota.unifiedBin": "Unified HR firmware (.bin)",
  "hrFota.chooseBin": "Choose .bin",
  "hrFota.dropBinDual":
    "Drop an HR Airoha .bin here (or drop both L & R together).",
  "hrFota.dropBinSingle": "Drop an HR Airoha .bin here.",
  "hrFota.shaValid": "SHA-256 valid",
  "hrFota.shaBad": "Bad SHA-256",
  "hrFota.swappedWarn": "Filenames look swapped (L vs R).",
  "hrFota.autoMapHint":
    "Studio auto-maps Left/Right to Agent & Partner over RACE.",
  "hrFota.swapLr": "Swap L ↔ R",
  "hrFota.officialServer": "Official BullSuper OTA server",
  "hrFota.officialFound": "Official firmware found",
  "hrFota.noOfficial": "No official package listed",
  "hrFota.downloadOfficialLr": "Download & load official L + R .bin",
  "hrFota.downloadOfficialSingle": "Download & load official .bin",
  "hrFota.copyDirectUrl": "Copy direct URL",
  "hrFota.openRawJson": "Open raw JSON",
  "hrFota.step2": "2 · Airoha RACE OTA Channel",
  "hrFota.raceDesc":
    "BullSuper sends controls over SPP 0x1101 and flashes firmware over the earbuds’ Airoha RACE channel (0099-aabbccddeeff). Open it below with both buds out of the case.",
  "hrFota.openDemoRace": "Open demo RACE channel",
  "hrFota.openRaceSpp": "Open RACE OTA (SPP)",
  "hrFota.raceViaBle": "RACE via BLE",
  "hrFota.macBridge": "macOS Bridge",
  "hrFota.raceLive": "RACE channel live",
  "hrFota.checkRaceLinked": "Both buds linked on RACE OTA channel",
  "hrFota.openRaceAbove": "Open the RACE OTA channel above.",
  "hrFota.partnerNotAnswering":
    "Partner bud isn’t answering — take both buds out of the case and click Re-check.",
  "hrFota.checkSides": "Left / Right bud sides identified",
  "hrFota.sidesAuto": "Detected automatically when RACE opens.",
  "hrFota.sidesConfirmed":
    "Agent is {side} bud — L/R bins will route to the matching buds.",
  "hrFota.sidesBlocked":
    "Couldn’t confirm Agent side — dual L+R flashing is blocked for safety.",
  "hrFota.checkBattery": "Battery ≥ {min}% on both buds",
  "hrFota.batteryNotReported": "Battery not reported yet.",
  "hrFota.checkPkgs": "HR package(s) verified & silicon compatible",
  "hrFota.chooseBothBins": "Choose both Left and Right .bin files.",
  "hrFota.chooseSingleBin": "Choose an HR .bin file.",
  "hrFota.pkgsPassed":
    "SHA-256 verified · TigerBuilder cross-flash guard passed.",
  // Flash safety gates (HR flash card)
  "hrFota.batteryUnknownBlocks":
    "Battery level not read. Flashing stays blocked until both buds report it.",
  "hrFota.checkBoard": "Package is for this board",
  "hrFota.boardWaiting": "Load the firmware package first.",
  "hrFota.boardViaCatalog": "Catalog build for {board}, matched by SHA-256.",
  "hrFota.boardViaVendor": "Chosen by the vendor's update server for {board}.",
  "hrFota.boardViaDemo": "Demo package on the simulated earbuds.",
  "hrFota.boardTwoBoards":
    "The two files are catalog builds for different boards. Load a matching pair.",
  "hrFota.boardNotHr":
    "This file is a catalog build for a different product, not HR firmware. It cannot be flashed here.",
  "hrFota.boardOtherFamily":
    "This file is a catalog build for another HR board line, not for these earbuds. It cannot be flashed here.",
  "hrFota.protocolUnconfirmed":
    "Firmware updates for this HR board are not supported yet: Studio hasn't confirmed its update protocol. Reading and settings still work.",
  "hrFota.protocolUnconfirmedShort": "updates not supported yet",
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
  "hrFota.step3": "3 · Flash",
  "hrFota.flashBtn": "Flash & reboot both HR buds",
  "hrFota.stepVerify": "Verify",
  "hrFota.stepErase": "Erase",
  "hrFota.stepWrite": "Write",
  "hrFota.stepIntegrity": "Integrity",
  "hrFota.stepCommit": "Commit",

  // Firmware Tab (owned by parent for wiring; full keys provided here)
  "firmware.installedEyebrow": "Installed",
  "firmware.currentFirmware": "Current firmware",
  "firmware.chip": "Chip",
  "firmware.product": "Product",
  "firmware.protocol": "Protocol",
  "firmware.hardware": "Hardware",
  "firmware.otaVersion": "OTA version",
  "firmware.project": "Project",
  "firmware.sdk": "SDK",
  "firmware.build": "Build",
  "firmware.flyccFeed": "FlyCC feed",
  "firmware.officialFlyccOta": "Official FlyCC OTA",
  "firmware.checkOfficialUpdate": "Check official update",
  "firmware.officialCheckHint":
    "Checks FlyCC’s live server for official builds matching {project} (Pro 3, Pro 2 V5.3/V5.2, AirPods 4, AirPods Max).",
  "firmware.officialNewerIosHint":
    "Can’t pair this Max with a newer iPhone? The manufacturer’s 152.6.230.5 adds support for newer iOS versions. Press “Check official update” to get it.",
  "firmware.officialUpdateAvailable": "Official update available",
  "firmware.officialServerChecked": "Official server checked",
  "firmware.officialShownAs": "After the update, this version shows up here as {version}.",
  "firmware.upToDate": "Up to date",
  "firmware.pkgDualLr": "Dual L+R package",
  "firmware.pkgSingleRofs": "Single-unit headset package",
  "firmware.pkgUnifiedTws": "Unified TWS package",
  "firmware.downloadOfficialLr": "Download & load official L + R .bin",
  "firmware.downloadOfficialSingle": "Download & load official .bin",
  "firmware.downloading": "Downloading {label}{pct}",
  "firmware.onBudSha256": "On-bud SHA-256",
  "firmware.verifySha256": "Verify SHA-256",
  "firmware.reverify": "Re-verify",
  "firmware.hashingFlash": "Hashing flash…",
  "firmware.verifyHint":
    "Reads the active CM4 & ROFS flash hashes directly from both buds (RACE 0x0431) to confirm whether you’re on the latest community build.",
  "firmware.statusLatest": "Up to date · latest community build",
  "firmware.statusOutdated": "Update available · older build installed",
  "firmware.statusStock": "Verified official stock build",
  "firmware.statusTester": "Verified test build",
  "firmware.statusUnrecognized": "Custom or unrecognized build",
  "firmware.statusUnsupported": "On-bud SHA-256 check unavailable",
  "firmware.bothBudsMatch": "Both buds match",
  "firmware.partnerMismatch": "Partner bud mismatch",
  "firmware.loadLatest": "Load latest {code}",
  "firmware.partitionDigests": "Partition SHA-256 digests",
  "firmware.bleWarning":
    "Connected over BLE GATT (Beta). Settings, EQ, and SHA-256 verification work over BLE; for full 1.6 MB firmware flashing, use standard Bluetooth RFCOMM when available.",
  "firmware.offlineHint":
    "Connect your earbuds to read the installed version. You can still load and inspect firmware without earbuds.",
  "firmware.unpatchedTitle":
    "You’re on stock 865.10, so popup writes won’t stick.",
  "firmware.unpatchedBody":
    "Load the recommended 865.10.ULTRA build below to restore the popup. It is checked against its SHA-256 and target chip before anything is written.",
  "firmware.catalogEyebrow": "Catalog",
  "firmware.catalogMatchedEyebrow": "Catalog · matched to {target}",
  "firmware.catalogTitle": "Official & community builds",
  "firmware.allModels": "All models",
  "firmware.forMyBuds": "For my buds ({target})",
  "firmware.noMatchingBuilds":
    "No catalog builds match {target} yet. Builds for other chipsets or models are hidden to prevent accidental cross-model flashing.",
  "firmware.recommended": "Recommended",
  "firmware.officialStockRevert": "Official Stock / Revert",
  "firmware.testerBuilds": "Experimental · testers wanted",
  "firmware.otherCommunityMods": "Other Community Mods",
  "firmware.badgeOfficial": "Official",
  "firmware.badgeCommunityMod": "Community mod",
  "firmware.badgeMod": "Mod",
  "firmware.badgeBeta": "Experimental Beta",
  // Catalog advisories (what to know before choosing a build)
  "firmware.advisoryIcloudBeta":
    "Not confirmed on real hardware. A sibling build of this iCloud Connect module for AirPods Max V3 (H25) is pulled pending verification. One headset lost its button, ANC and head detection after that build. A community report later traced that to the case-state reset that follows every Max flash, which the case step fixes. That build stays unavailable until it has been re-tested on an H25 with the case step.",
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
    "Experimental: one owner has installed this build on real earbuds so far and says everything works. Help us confirm it.",
  "firmware.advisoryTesterMax":
    "Experimental: nobody has run this build on a real headset yet, it has only been checked offline. A Max can’t be recovered from a failed flash, so only test it if you can accept that.",
  "firmware.advisoryTesterMaxFew":
    "Experimental: only two real headsets run this build so far. Both pair with iOS 27 again, but neither switches automatically between an iPhone and a Mac. A Max can’t be recovered from a failed flash, so only test it if you can accept that.",
  "firmware.advisoryTesterRough":
    "Experimental: only three real pairs run this build so far. Both of their owners saw glitches right after the update, such as buds playing out of sync, mixed-up noise modes or no connection to Studio. A reset fixed it.",
  "firmware.advisoryBeforeFlash": "Before you flash this build",
  "firmware.whatsNew": "What’s new in this build",
  "firmware.auditionChimes": "Audition chimes",
  "firmware.details": "Details",
  "firmware.detailsWithChimes": "Details & {n} chime previews",
  "firmware.useCustomUploader": "Use custom uploader",
  "firmware.loadAndVerify": "Load & Verify Directly",
  "firmware.loadedGoToFlash": "Loaded & verified · go to Flash",
  "firmware.loadingPct": "Loading{pct}",
  "firmware.forOtherModel": "For {model}",
  "firmware.vendorMirror": "Original vendor mirror",
  "firmware.showingMatchedOnly":
    "Showing builds matched to {project} only ({count} builds for other models hidden to prevent cross-model flashing).",
  "firmware.prNote":
    "Builds are added by pull request to src/lib/models.ts with the version, target chip and SHA-256.",
  "firmware.openPrs": "Open PRs",
  "firmware.eyebrowMax": "Single-unit FOTA (AirPods Max)",
  "firmware.eyebrowAb1562": "Dual-bud AB1562 TWS FOTA",
  "firmware.eyebrowTws": "Dual-bud TWS FOTA",
  "firmware.updateFirmware": "Update firmware",
  "firmware.stepPackage": "1 · Package",
  "firmware.dropOrPickTitle":
    "Pick a build from the catalog above, or drop a custom .bin",
  "firmware.dropOrPickDesc":
    "Checked locally: SHA-256, target chip and mover regions. Nothing is uploaded.",
  "firmware.chooseFile": "Choose file",
  "firmware.useDemoPkg": "Use small demo package",
  "firmware.fromCatalog": "From AirReps catalog",
  "firmware.dualLrPaired": "Dual L + R paired",
  "firmware.removePackage": "Remove package",
  "firmware.hashingParsing": "Hashing and parsing…",
  "firmware.shaMismatch": "SHA-256 mismatch: file is corrupt or modified",
  "firmware.shaCatalogMismatch": "Doesn’t match the catalog SHA-256",
  "firmware.shaVerifiedCatalog":
    "SHA-256 verified · matches the AirReps catalog",
  "firmware.shaVerified": "SHA-256 verified",
  "firmware.version": "Version",
  "firmware.targetChip": "Target chip",
  "firmware.board": "Board",
  "firmware.compression": "Compression",
  "firmware.regionHashes": "Region hashes",
  "firmware.colSource": "Source",
  "firmware.colLength": "Length",
  "firmware.colDestination": "Destination",
  "firmware.nvdmWarning":
    "This package flags an NVDM layout change. Your earbud settings may reset after flashing.",
  "firmware.stepPreflight": "2 · Pre-flight",
  "firmware.checkMaxReady": "Single-unit headset ready (AirPods Max)",
  "firmware.checkBothBudsLinked": "Both buds out of the case & linked",
  "firmware.connectFirst": "Connect first.",
  "firmware.needsTbConnection": "Needs a TigerBuilder (FlyCC) connection.",
  "firmware.singleUnitActive": "Single-unit Airoha FOTA mode active.",
  "firmware.partnerRelayUp": "Partner relay is up.",
  "firmware.partnerNotAnswering":
    "The other bud isn’t answering. Both buds must be connected: take both out of the case and wait until Studio shows both batteries.",
  "firmware.budsInCase":
    "At least one bud is still charging in the case. Take both out and keep them out until the update finishes. In the case they go to sleep and the update stops.",
  "firmware.checkBatteryMax": "Battery ≥ {min}%",
  "firmware.checkBatteryBoth": "Battery ≥ {min}% on both buds",
  "firmware.batteryNoReading":
    "No battery reading from the earbuds yet. Both buds need one before flashing.",
  "firmware.refreshBattery": "Refresh battery",
  "firmware.checkChipAb1562": "Target chip matches (AB1562)",
  "firmware.checkChipMax": "Target chip matches (Airoha FOTA)",
  "firmware.checkChipAb1571": "Target chip matches (AB1571)",
  "firmware.noChipTag": "No chip tag in package",
  "firmware.choosePackage": "Choose a package.",
  "firmware.checkProjectMatches": "Model / project matches ({project})",
  "firmware.checkProjectValid": "Model / project code valid",
  "firmware.packageVerified": "Package verified.",
  "firmware.projectMismatch":
    "Project mismatch — cross-model flashing is blocked.",
  "firmware.checkShaCatalog": "SHA-256 verified against catalog",
  "firmware.checkSha": "SHA-256 verified",
  "firmware.ackText":
    "I understand that flashing firmware, and especially modded firmware, is at my own risk. I’ll keep the buds out of the case and this tab open until it finishes.",
  "firmware.testerAck":
    "I understand this is an experimental build that nobody has tried on real earbuds, and I want to test it.",
  "firmware.testerAckOne":
    "I understand this is an experimental build that only one real pair runs so far, and I want to test it.",
  "firmware.testerAckMax":
    "I understand this is an experimental build that nobody has tried on a real headset, that a Max can’t be recovered from a failed flash, and I want to test it.",
  "firmware.testerAckMaxFew":
    "I understand this is an experimental build that only two real headsets run so far, that a Max can’t be recovered from a failed flash, and I want to test it.",
  "firmware.testerVersionChange":
    "Your headset runs {from}. Afterwards it shows {to} and uses that version’s default noise-cancelling tuning. There is no official {from} file to go back to, so save a copy of your own tuning first.",
  "firmware.testerVersionChangeLink": "How to save it",
  "firmware.testerAckRough":
    "I understand this is an experimental build that only three real pairs run so far, that it may need a reset or two after the update, and I want to test it.",
  "firmware.testerDone":
    "Thanks for testing! Please tell us how it went, good or bad: what works, what doesn’t, and which phone and iOS or Android version you use.",
  "firmware.testerSendResult": "Send your result",
  "appleModeHint.title": "Your iPhone may be hiding features",
  "appleModeHint.body":
    "Apple mode is off on these earbuds. Your iPhone may then show the model and serial number as unknown and leave out features such as Live Translation. The iPhone identity check can switch it on.",
  "appleModeHint.open": "Open the check",
  "testerResult.title": "You installed a test build: {build}",
  "testerResult.body":
    "Tried it out? Tell us how it went, good or bad: what works, what doesn’t, and which phone and iOS or Android version you use. This stays here until you send it.",
  "firmware.stepFlash": "3 · Flash",
  "firmware.flashRebootHeadset": "Flash & reboot headset",
  "firmware.flashRebootBoth": "Flash & reboot both buds",
  "firmware.flashFirmware": "Flash Firmware",
  "firmware.stepVerify": "Verify",
  "firmware.stepErase": "Erase",
  "firmware.stepWrite": "Write",
  "firmware.stepIntegrity": "Integrity",
  "firmware.stepCommit": "Commit",
  "firmware.pageWrites": "{written}/{total} page writes",
  "firmware.stagedNotice":
    "Staged and verified on both buds. Commit to swap it in and reboot.",
  "firmware.discard": "Discard",
  "firmware.commitReboot": "Commit & Reboot",

  // Flash safety gates (TigerBuilder flash card)
  "firmware.checkProjectConfirmed": "Model / project confirmed",
  "firmware.projectNeedsDevice":
    "Connect the earbuds so their model can be compared with the package.",
  "firmware.projectMatchDetail": "Package and earbuds are both {project}.",
  "firmware.projectUnknownDevice":
    "The earbuds did not report their model, so this {project} package cannot be matched to them. See the recovery step below.",
  "firmware.recoveryActive":
    "Recovery override: flashing as {project} on your typed confirmation. The earbuds did not report a model.",
  "firmware.recoveryTitle": "The earbuds did not report their model",
  "firmware.recoveryBody":
    "Studio only flashes a package onto the model it was built for, and these earbuds did not say which model they are. That can happen after an interrupted or wrong update. This package is for {project}{model}. Models that share a chip accept each other’s packages, and the wrong one usually cannot be undone from this app.",
  "firmware.recoveryPrompt":
    "Only continue if you are recovering this exact model. Type {project} to confirm:",
  "firmware.recoveryInputLabel": "Model code of the earbuds you are recovering",
  "firmware.checkSideLayout": "Left / right images match the device",
  "firmware.sideLayoutPair":
    "Left and right images are loaded and each goes to its own side.",
  "firmware.sideLayoutSingle": "One image that is not tied to a side.",
  "firmware.gateSideSpecificLeft":
    "This file is for the left bud only. Writing it to both buds would give the right bud the wrong image. Load the left and right pair from the catalog or the official download instead.",
  "firmware.gateSideSpecificRight":
    "This file is for the right bud only. Writing it to both buds would give the left bud the wrong image. Load the left and right pair from the catalog or the official download instead.",
  "firmware.gateDualCupNeedsPair":
    "This headset has a separate chip in each ear cup, and the two cups take different images. A single image would update only one cup. Load the left and right pair from the catalog or the official download.",
  "firmware.gateDualCupNeedsPartner":
    "The second ear cup is not answering. Both cups must be linked so each one receives its own image.",
  "firmware.gatePairNeedsPartner":
    "A left and right pair is loaded, but the other side is not answering. Both sides must be linked so each one receives its own image.",
  "firmware.checkTesterVersion": "Device runs {version}, the version this test build is for",
  "firmware.gateTesterVersion":
    "This test build only goes on a device that already runs {version}. Install the official firmware or the pack above for that version first, then reconnect.",
  "firmware.gateTesterVersionMax":
    "This test build is only for {version}, and this headset runs {current}. Only use a test build made for your version. Don’t install another version just for this test.",
  "firmware.gateTesterUnread":
    "Studio could not read which version this device runs. Reconnect and try again.",
  "firmware.gateWithheldBuild":
    "This build has not been confirmed on real hardware yet, so it is not available to flash from this app. Load the official package or the chime pack for your model instead.",
  "firmware.gateBleIos":
    "Firmware updates are not available from an iPhone or iPad. Over Bluetooth LE the update can stall part-way, and the earbuds may then refuse to connect to Studio until they are reset. Open Studio in Chrome or Edge on a computer to update. Settings, EQ and the other tabs still work here.",
  "firmware.checkTransport": "Connection suitable for flashing",
  "firmware.transportBleIosDetail": "Not from an iPhone or iPad. Use a computer.",

  // After a flash (post-flash checklist on the three flash cards)
  "postFlash.title": "After the update: what to expect",
  "postFlash.maxSmartCaseTitle": "AirPods Max: one more step",
  "postFlash.maxSmartCase":
    "Put the AirPods Max in its Smart Case for a few seconds, then take it out. Until you do, the button, ANC and head detection may not respond.",
  "postFlash.yfyReconnect":
    "The earbuds restart on their own. Give them about 15 seconds, then connect to Studio again.",
  "postFlash.yfyReconnectHeadset":
    "The headset restarts on its own. Give it about 15 seconds, then connect to Studio again.",
  "postFlash.yfyCheckVersion": "Check that this tab shows the build you flashed.",
  "postFlash.yfyShownVersion":
    "This tab will then show version {version}. That is correct, even if it is the same as before or doesn’t match the file’s name: this model only reports a plain number, without additions such as ULTRA.",
  "postFlash.yfyChimePack":
    "A chime pack does not change the version number, so the version shown here stays the same. Listen for the new chimes to confirm it.",
  "postFlash.yfyCase":
    "If the two earbuds do not come back together, put both in the case and close the lid for 5 seconds.",
  "postFlash.yfyIdentity":
    "The update can reset the Bluetooth name and serial to their defaults. If that happened, open the {tab} tab after reconnecting: if Studio could save yours before the update, it offers a one-click {restore} there. If no offer appears, enter them again on that tab.",
  "postFlash.yfySettings":
    "The update also resets settings such as Hey Siri (Voice Control in FlyCC), gestures, noise control, chime volume and custom EQ. Bring them back with “{backup}” below if you exported a backup, or set them again on the {tab} tab.",
  "postFlash.yfySettingsSaved":
    "The update also resets settings such as Hey Siri (Voice Control in FlyCC), gestures, noise control and EQ. Studio saved yours right before the update: after reconnecting, the {controls} and {firmware} tabs list what was reset and offer “{restore}”.",
  "postFlash.hrReconnect":
    "Both earbuds restart on their own. Connect to Studio again and check the version.",
  "postFlash.hrRestore":
    "If the Bluetooth name, serial numbers, case icon or EQ switch were reset, press {restore} in the “{banner}” banner at the top of this card.",
  "postFlash.huilianCase":
    "When both earbuds are updated, put them in the case and close the lid for 5 seconds.",
  "postFlash.huilianReconnect":
    "Connect to Studio again and check the version on both earbuds.",
  "postFlash.repair":
    "When to forget and re-pair: if your phone or computer does not reconnect, still shows the old name, or a feature is missing, forget the device in its Bluetooth settings and pair it again. Anything you had switched on for it on the phone goes back to its default after that, so switch it on again.",

  // Firmware tab toasts and flash status (TigerBuilder flash card and catalog loader)
  "firmware.toastChimeFailed": "Couldn’t play that chime",
  "firmware.toastVerificationFailed": "Verification failed",
  "firmware.dlLeftBud": "Left bud (.bin)",
  "firmware.dlRightBud": "Right bud (.bin)",
  "firmware.errOfficialMissingSide":
    "The official download is missing the left or the right file.",
  "firmware.errOfficialRightSha":
    "Right-bud official firmware failed SHA-256 verification.",
  "firmware.toastOfficialPairLoaded": "Official {version} L + R loaded",
  "firmware.toastOfficialPairBody":
    "Both Left and Right FlyCC binaries passed SHA-256 verification.",
  "firmware.toastOfficialLoaded": "Official {version} loaded",
  "firmware.toastOfficialSingleBody":
    "Primary OS firmware verified and ready for single-unit flashing.",
  "firmware.toastOfficialBody":
    "Official FlyCC firmware passed SHA-256 verification.",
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
  "firmware.maxOverrideStep2": "2. Confirm",
  "firmware.maxOverrideOptIn":
    "The vendor didn't list my version ({current}) for this update. I understand this is a tester build, and that a Max can't be recovered from a failed flash.",
  "firmware.maxOverrideStep3": "3. Download the official package",
  "firmware.maxOverrideDownload": "Download official {version}",
  "firmware.maxOverrideLoaded": "Official {version} loaded (tester build)",
  "firmware.maxOverrideLoadedBody":
    "SHA-256 matches the vendor's file. The layout is checked again right before anything is erased.",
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
  "firmware.maxCandidateLoaded": "{version} (iOS 27 fix) loaded",
  "firmware.maxCandidateLoadedBody":
    "SHA-256 matches the verified iOS 27 package. The layout is checked again right before anything is erased.",
  "firmware.checkMaxLayout": "Flash layout matches {version} (tester build)",
  "firmware.maxLayoutNeedsTester":
    "Your version isn't on the vendor's list for this package. Install it through the tester steps above.",
  "firmware.maxLayoutNeedsCheck": "Run the layout check above first.",
  "firmware.maxLayoutCheckHeaderIdentity": "Firmware header names this headset and version",
  "firmware.maxLayoutCheckHeaderRecords": "Partition records match the package",
  "firmware.maxLayoutCheckExtTable": "Secondary partition table matches",
  "firmware.maxLayoutCheckBootConfig": "Boot configuration fits every package destination",
  "firmware.maxLayoutCheckFotaPartition": "Update partition fits the package",
  "firmware.maxLayoutNeedsOptIn": "Tick the confirmation above.",
  "firmware.maxLayoutReady":
    "Layout check passed. Studio checks it again before erasing anything.",
  "firmware.toastDownloadShaFailed": "Downloaded firmware failed SHA-256 check.",
  "firmware.toastOfficialDownloadFailed": "Official download failed",
  "firmware.toastHashCopied": "{label} SHA-256 copied",
  "firmware.toastShaCopied": "SHA-256 copied",
  "firmware.toastIncompatibleTitle": "Incompatible firmware blocked",
  "firmware.toastIncompatibleHr":
    "This HR patch strictly targets {target}, not {connected}.",
  "firmware.toastIncompatibleHuilian":
    "This Huilian build strictly targets {target}, not {connected}.",
  "firmware.toastIncompatibleOther":
    "This firmware targets a different model or chipset.",
  "firmware.yourEarbuds": "your earbuds",
  "firmware.errCatalogRightSha":
    "Right-bud catalog binary failed SHA-256 verification. Don’t flash it.",
  "firmware.toastPairLoadedVerified": "{version} L + R loaded & verified",
  "firmware.toastPairCatalogBody":
    "Both Left and Right SHA-256 hashes match the AirReps catalog.",
  "firmware.toastLeftMismatch":
    "Left-bud download doesn’t match the catalog hash. Don’t flash it.",
  "firmware.toastLoadedVerified": "{version} loaded & verified",
  "firmware.toastHuilianLoadedBody":
    "SHA-256, CRC-16 & product_mode verified — loaded into the Huilian flasher above.",
  "firmware.toastHuilianLoadedOffline":
    "SHA-256, CRC-16 & product_mode verified. Connect your Huilian earbuds to flash.",
  "firmware.toastHuilianMismatch":
    "This Huilian .up download doesn’t match the catalog hash or product_mode. Don’t flash it.",
  "firmware.toastHrLoadedBody":
    "SHA-256 & HR board profile verified — loaded into the HR flasher below.",
  "firmware.toastCatalogMatchBody": "SHA-256 matches the AirReps catalog.",
  "firmware.toastCatalogMismatch":
    "This download doesn’t match the catalog hash. Don’t flash it.",
  "firmware.toastLoadFailed": "Couldn’t load firmware",
  "firmware.errLoadHttp": "Couldn’t load the firmware (HTTP {status}).",
  "firmware.statusStarting": "Starting…",
  "firmware.identityCheckRunningTitle": "Identity check still running",
  "firmware.identityCheckRunningBody":
    "Wait a few seconds for the iPhone identity check to finish, then start the update again.",
  "firmware.statusDisconnectedBeforeCommit":
    "The earbuds disconnected before the update was committed. Nothing was committed — your current firmware still runs. Reconnect and start the update again.",
  "firmware.statusCommittingHeadset":
    "Verified on headset — committing and rebooting automatically…",
  "firmware.statusCommittingBoth":
    "Verified on both buds — committing and rebooting automatically…",
  "firmware.statusDoneFirmwareHeadset":
    "Firmware installed and rebooting. Wait ~15 seconds for the headset to reconnect.",
  "firmware.statusDoneFirmwareBuds":
    "Firmware installed and rebooting. Wait ~15 seconds for the earbuds to reconnect.",
  "firmware.statusSavingSettings": "Saving your settings so they can be restored after the update…",
  "firmware.statusDoneChimeHeadset":
    "ROFS chime pack installed and rebooting. Wait ~15 seconds for the headset to reconnect.",
  "firmware.statusDoneChimeBuds":
    "ROFS chime pack installed and rebooting. Wait ~15 seconds for the earbuds to reconnect.",
  "firmware.statusRofsNote":
    "Note: ROFS-only chime packs leave the reported OS firmware version (0x1C07) unchanged — check the ROFS hash (0x0431) or listen for the new chimes.",
  "firmware.continueHint":
    "What was already written is usually kept. Start the same update again and Studio continues from there if it can.",
  "firmware.statusCancelled":
    "Update cancelled. Nothing was committed; your current firmware still runs.",
  "firmware.statusCommitted":
    "Firmware committed. Put both buds in the case and close the lid for 5 seconds.",
  "firmware.statusCommittedChime":
    "ROFS chime pack committed. Put both buds in the case and close the lid for 5 seconds. The reported OS firmware version (0x1C07) intentionally stays unchanged.",
  "firmware.toastFirmwareInstalled": "Firmware installed",
  "firmware.toastChimeInstalled": "Chime pack installed",
  "firmware.toastRofsBody":
    "ROFS verified and rebooting. The OS version string stays unchanged.",
  "firmware.toastHeadsetBody":
    "Headset verified and rebooting into the new firmware.",
  "firmware.toastBudsBody":
    "Both buds verified and rebooting into the new firmware.",
  "firmware.toastFirmwareCommitted": "Firmware committed",
  "firmware.toastChimeCommitted": "Chime pack committed",
  "firmware.toastWillReboot": "The earbuds will reboot.",
  "firmware.toastStagedDiscarded": "Staged update discarded",
  "firmware.batteryLevel": "{label} {value}",
  "firmware.batteryReadAt": "{levels} · read {time}",
  "firmware.batteryMissingDetail":
    "{levels}. {buds} didn’t report a level, so it can’t pass. Take both buds out of the case.",
  "firmware.batteryLowDetail": "{levels}. Charge {buds} to at least {min}%.",
  "firmware.batteryNeedVerified":
    "{levels}. Both buds need a verified reading before flashing.",
  "firmware.listAnd": " and ",

  // Huilian custom EQ flash panel and preset picker (Equalizer tab)
  "hlEq.preGainFailed": "Pre-gain update failed",
  "hlEq.readSavedFailed": "Could not read saved EQ",
  "hlEq.readCurveToast": "Read {n}-band curve from earbud flash",
  "hlEq.readCurveBody": "Pre-gain {gain} dB · {bytes} bytes",
  "hlEq.saveFlashFailed": "Save to earbud flash failed",
  "hlEq.saveFlashDone":
    "Saved custom EQ to earbud flash ({bytes} B in {packets} packets)",
  "hlEq.preGainTitle": "Pre-Gain · param 0xDD",
  "hlEq.preGainAria": "Custom EQ pre-gain",
  "hlEq.flashEyebrow": "Earbud Flash EQ · commands 0x93, 0x94, 0xA4",
  "hlEq.checkingSaved": "Checking saved curve…",
  "hlEq.savedInFlash": "Saved in flash:",
  "hlEq.bands": "{n} bands",
  "hlEq.preGainWord": "Pre-gain",
  "hlEq.noCurve": "No custom curve stored in flash yet.",
  "hlEq.saveToFlash": "Save to Flash",
  "hlEq.flashHelp":
    "Writes the 10-band curve above into the earbuds’ SLEQ flash storage so it survives reboots and activates the Custom preset.",
  "hlEq.presetEyebrow": "Earbud EQ preset · commands 0x90 & 0xA0",
  "hlEq.presetLabel": "Earbud EQ preset",
  "hlEq.presetFallback": "Preset {id}",
  "hlEq.presetSwitchFailed": "Preset switch failed",
  "hlEq.customActive":
    "Custom is active: the 10-band curve above is what you hear.",
  "hlEq.pickCustom":
    "Pick Custom to make the 10-band curve above the active EQ.",

  // Pre-flash settings backup & restore
  // Restore settings after a firmware update (PostFlashRestore)
  "postFlashRestore.title": "Restore your settings",
  "postFlashRestore.resetList": "The firmware update reset: {items}.",
  "postFlashRestore.heySiriNote":
    "Hey Siri (Voice Control in FlyCC) is off again. Apps that record through the earbuds' microphone may need it on.",
  "postFlashRestore.unsupported": "Not available on this firmware, so not restored: {items}.",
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
  "postFlashRestore.group.popup": "iOS popup",
  "postFlashRestore.group.gestures": "stem gestures",
  "postFlashRestore.group.noiseControl": "noise control",
  "postFlashRestore.group.eq": "EQ preset",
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

  "backup.eyebrow": "Pre-flash safety · JSON snapshot",
  "backup.title": "Settings Backup & Restore",
  "backup.desc":
    "Export Case Chime, gestures, A2DP latency, chime volume, ANC gain trim, Bluetooth name, and custom EQ slots before flashing so you can restore everything in one click after an NVDM reset.",
  "backup.exportBtn": "Backup JSON",
  "backup.loadBtn": "Load backup",
  "backup.exportSuccess": "Settings backup downloaded",
  "backup.exportFailed": "Settings backup failed",
  "backup.restoreFailed": "Settings restore failed",
  "backup.loadedMeta":
    "{settings} controls · {dsp} DSP tunings · {eqSlots} custom EQ slot(s)",
  "backup.restoreNameOption": "Also restore Bluetooth name (“{name}”)",
  "backup.restoreBtn": "Restore to Buds",
  "backup.restoreSummaryToast":
    "Restored {restored} setting(s) ({unchanged} already matched)",
  "backup.restoreReportLine":
    "Restored {restored} · Unchanged {unchanged} · Skipped {skipped}",
  "backup.fileTooLarge": "Backup file is too large (max 256 KB).",

  // Report a problem (strings live in ./report/strings.ts)
  // Bluetrum (AirPods Pro 3 SE): hero, controls, identity
  "bt.capEq": "Parametric EQ",
  "bt.capDrc": "4-band DRC",
  "bt.capAnc": "ANC / Transparency",
  "bt.capAec": "Call mic (AEC)",
  "bt.capFot": "Dual-bud OTA",
  "bt.twsLinked": "Both buds linked",
  "bt.twsNotLinked": "Partner bud not linked",
  "bt.twsSourceFot": "Reported by FOT connect state",
  "bt.twsSourceEq": "Inferred from the EQ1* TWS handshake",
  "bt.batteryNotOverSpp":
    "Battery levels aren’t reported over Bluetrum’s SPP channel. Check the case LED or your phone.",
  "bt.batteryNotOverSppShort": "Not reported over Bluetrum SPP",
  "bt.ancFailed": "Couldn’t change noise control",
  "bt.ancNoReadback":
    "Bluetrum has no mode readback, so this shows the last mode applied in this session.",
  "bt.ancRamNote":
    "Live in RAM only. Studio never sets the save flag, so the factory ANC calibration in flash is never overwritten. A reboot restores the earbuds’ own defaults.",
  "bt.ancUnsupported": "These earbuds didn’t answer the ANC? probe, so noise control isn’t offered.",
  "bt.trimEyebrow": "ANC · FF / FB digital gain",
  "bt.trimTitle": "Gain trims",
  "bt.trimFf": "Feed-forward (FF) mic",
  "bt.trimFb": "Feedback (FB) mic",
  "bt.trimDesc":
    "Fine-tunes the ANC microphones in 0.2 dB steps (−6.0 to +6.0 dB) on top of the factory calibration. Live in RAM only.",
  "bt.trimNeedsMode": "Turn on ANC or Transparency to tune the gain trims.",
  "bt.trimResetAria": "Reset {label} to 0 dB",
  "bt.aecTitle": "Call microphone (SCO / AEC)",
  "bt.aecDesc":
    "Tune the microphone and echo canceller used during phone calls. Changes apply live and are read back from the earbuds.",
  "bt.aecAnalog": "Analog gain",
  "bt.aecAnalogDesc": "Mic preamp step (0–31).",
  "bt.aecDigital": "Digital gain",
  "bt.aecDigitalDesc": "Digital mic gain step (0–63).",
  "bt.aecPost": "Post gain",
  "bt.aecPostDesc": "Gain after noise suppression (0–15).",
  "bt.aecEcho": "Echo level",
  "bt.aecEchoDesc": "Echo suppression strength (0–31).",
  "bt.aecFarOffset": "Far-end offset",
  "bt.aecFarOffsetDesc": "Delay alignment for the far-end signal (0–255).",
  "bt.aecNoise": "Noise threshold",
  "bt.aecNoiseDesc": "Noise suppression threshold (0–65535).",
  "bt.aecUnsaved": "Not applied",
  "bt.aecRevert": "Revert",
  "bt.aecApply": "Apply",
  "bt.aecApplied": "Call mic settings applied",
  "bt.aecWriteFailed": "Couldn’t apply call mic settings",
  "bt.aecReadFailed": "Couldn’t read call mic settings",
  "bt.aecRamNote":
    "RAM-only: the earbuds go back to their stored call settings after a reboot.",
  "bt.aecUnsupported":
    "These earbuds didn’t return call mic parameters (aec?), so call mic tuning isn’t offered.",
  "bt.controlsHandshakeNote":
    "Every Bluetrum control on this page writes RAM only and is TWS-synced where the firmware supports it. Nothing here touches flash.",
  "bt.idTelemetryTitle": "Hardware telemetry",
  "bt.idVersionCode": "Version code",
  "bt.idSilicon": "Silicon",
  "bt.idEqProtocol": "EQ protocol",
  "bt.idBands": "{n} bands",
  "bt.idAncEq": "ANC EQ",
  "bt.idDrc": "Dynamic range control",
  "bt.idDualBudOta": "Dual-bud OTA",
  "bt.idSingleBudOta": "Single bud only",
  "bt.idTwsLink": "TWS link",
  "bt.idCapabilities": "Verified capabilities",
  "bt.idNotExposedEyebrow": "Read-only by design",
  "bt.idNotExposedTitle": "Not exposed over Bluetrum SPP",
  "bt.idNoSerial": "Serial number",
  "bt.idNoRename": "Bluetooth name (rename)",
  "bt.idNoPopup": "iPhone popup style",
  "bt.idNotExposedBody":
    "Bluetrum’s debug SPP protocol has no commands for these, so Studio can’t read or change them on this chipset. What it does expose is listed in the telemetry card.",
  "bt.idDocsLink": "Bluetrum protocol notes",

  // Bluetrum FOT (dual-bud OTA)
  "btFota.eyebrow": "Bluetrum FOT · dual-bud OTA",
  "btFota.title": "Update Bluetrum firmware",
  "btFota.statusEyebrow": "Earbuds",
  "btFota.installed": "Installed",
  "btFota.dualBudOta": "Dual-bud OTA",
  "btFota.bothLinked": "Both buds linked",
  "btFota.recheckFailed": "Couldn’t re-check the earbuds",
  "btFota.riskTitle": "Read before flashing",
  "btFota.riskNoRollback": "No stock .fot rollback package is public yet. A bad package can’t simply be undone.",
  "btFota.riskWriteOnly": "Bluetrum OTA is write-only: there is no wireless firmware dump, so Studio can’t back up the current firmware first.",
  "btFota.riskKeepLinked": "Keep both buds out of the case, linked and close to this computer until they reboot.",
  "btFota.step1": "1 · Firmware package (.fot)",
  "btFota.dropTitle": "Drop a Bluetrum .fot file here",
  "btFota.dropDesc": "Header CRC-16 and MAC table checked locally; SHA-256 computed as a fingerprint. Nothing is uploaded.",
  "btFota.chooseFile": "Choose .fot file",
  "btFota.loadDemo": "Load demo package",
  "btFota.tooLarge": "This file is larger than the 8 MB Bluetrum .fot limit.",
  "btFota.valid": "Valid",
  "btFota.invalid": "Invalid",
  "btFota.clear": "Remove package",
  "btFota.chipMagic": "Chip magic",
  "btFota.headerCrc": "Header CRC-16",
  "btFota.crcOk": "Matches",
  "btFota.crcBad": "Mismatch",
  "btFota.macTable": "MAC preserve",
  "btFota.macOk": "{n} entries · checksum OK",
  "btFota.macBad": "Checksum failed",
  "btFota.macDisabled": "Not used",
  "btFota.payload": "Payload",
  "btFota.step2": "2 · Flash both buds",
  "btFota.ack":
    "I understand there is no public stock rollback and no firmware backup for Bluetrum, and that I flash this package at my own risk. I’ll keep both buds linked until they reboot.",
  "btFota.blockNoPackage": "Load a .fot package.",
  "btFota.blockInvalid": "The package failed validation.",
  "btFota.blockNoFot": "The earbuds didn’t answer the FOT info query. Re-check, then try again.",
  "btFota.blockTws": "Both buds must be linked over TWS.",
  "btFota.blockAck": "Tick the confirmation above.",
  "btFota.flashBtn": "Flash & reboot both buds",
  "btFota.cancel": "Cancel transfer",
  "btFota.starting": "Starting…",
  "btFota.keepOpen": "Keep this tab open and the buds linked. Navigation is locked until the transfer ends.",
  "btFota.doneReboot": "Verified on both buds. They are rebooting.",
  "btFota.doneNoReboot": "Transfer finished, but the earbuds didn’t confirm a reboot.",
  "btFota.doneRebootTitle": "Firmware flashed. Both buds are rebooting",
  "btFota.doneNoRebootTitle": "Transfer finished without a reboot confirmation",
  "btFota.failedTitle": "Bluetrum update failed",

  // Battery history
  "battHist.toggle": "History",
  "battHist.title": "Battery history",
  "battHist.range24h": "24 h",
  "battHist.range7d": "7 days",
  "battHist.rangeAria": "History range",
  "battHist.empty": "No readings yet. Levels are recorded here as your earbuds report them.",
  "battHist.charging": "Charging. A drain estimate appears once the buds run on battery.",
  "battHist.noEstimate": "Not enough discharge data for an estimate yet.",
  "battHist.drainShort": "~{rate}%/h · ~{time} left",
  "battHist.drainLong": "Draining about {rate}% per hour, roughly {time} left on the first bud to run out.",
  "battHist.estimateNote": "Rough estimate from the latest discharge, set by the faster-draining bud.",
  "battHist.durHM": "{h} h {m} min",
  "battHist.durH": "{h} h",
  "battHist.durM": "{m} min",
  "battHist.chartAria": "Battery level over time",
  "battHist.chargingLegend": "Charging",
  "battHist.now": "Now",
  "battHist.time": "Time",
  "battHist.clear": "Clear history",
  "battHist.passiveNote": "{n} readings, stored on this device only. Recorded from what the earbuds already report, with no extra Bluetooth traffic.",

  // First-run capabilities overview
  "setup.eyebrow": "Getting started",
  "setup.title": "What your {model} can do",
  "setup.intro": "Based on what Studio detected on this pair. Pick a feature to jump straight to it.",
  "setup.dismiss": "Got it",
  "setup.dismissAria": "Hide this overview",
  "setup.reopen": "What can my earbuds do?",
  "setup.optional": "Optional",
  "setup.deviceCard": "Above",
  "setup.notOnThisPair": "Not on this pair: {items}",
  "setup.cap.noise": "Noise control",
  "setup.cap.noiseDesc": "Switch noise cancelling, transparency and related modes.",
  "setup.cap.popup": "iPhone pop-up",
  "setup.cap.popupDesc": "Show or hide the connect animation when you open the case.",
  "setup.cap.gestures": "Touch controls",
  "setup.cap.gesturesDesc": "Choose what taps and presses do on each bud.",
  "setup.cap.inEar": "In-ear detection",
  "setup.cap.inEarDesc": "Pause playback when you take a bud out.",
  "setup.cap.eq": "Custom EQ",
  "setup.cap.eqDesc": "Shape the sound with presets or your own curve.",
  "setup.cap.findMe": "Find My Buds",
  "setup.cap.findMeDesc": "Play a chime to locate a lost bud.",
  "setup.cap.battery": "Battery and history",
  "setup.cap.batteryDesc": "Levels for each bud and the case, with a drain estimate over time.",
  "setup.cap.identity": "Device details",
  "setup.cap.identityDesc": "Firmware, chip and identity details for this pair.",
  "setup.cap.firmware": "Firmware updates",
  "setup.cap.firmwareDesc": "Check for and install firmware for this model.",
  "setup.cap.personalSound": "Personalise your sound",
  "setup.cap.personalSoundDesc": "Last step: tune the EQ to your ears in the Equalizer tab.",

  // EQ best match
  "eq.bestMatch": "Best match",
  "eq.bestMatchHint": "Presets ranked by how close their shape is to your current curve. Overall volume differences are ignored.",
  "eq.matchPct": "{pct}%",
  "eq.bestMatchAria": "Best match {rank}: {name}, {pct}% match. Load this preset.",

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
  ...FIRMWARE2_EN,
  ...CONNECT2_EN,
  ...HELP_EN,
  ...DEVICE_EN,
  ...SETUPS_EN,
  ...OFFLINE_EN,
  ...REPORTS2_EN,
} as const;

export type MessageKey = keyof typeof EN;
