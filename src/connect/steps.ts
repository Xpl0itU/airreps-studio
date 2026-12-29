import {
  BatteryCharging,
  Bluetooth,
  Headphones,
  Laptop,
  ListChecks,
  ListFilter,
  PackageOpen,
  RotateCcw,
  RotateCw,
  Smartphone,
  Terminal,
  Trash2,
  Unplug,
} from "lucide-react";
import type { IconType } from "../components/ui";
import type { MessageKey } from "../i18n";

/**
 * How a step looks in the step-by-step help: a few words that say what to do, above the full
 * text of `connectGuidance()`.
 */
export const STEP_LOOK: Partial<Record<MessageKey, { icon: IconType; title: MessageKey }>> = {
  // Paired and connected, where the list holds nothing else
  "guide.winPair": { icon: Bluetooth, title: "connect2.tPair" },
  "guide.linuxPair": { icon: Bluetooth, title: "connect2.tPair" },
  "guide.androidPair": { icon: Bluetooth, title: "connect2.tPair" },
  "guide.winRepair": { icon: RotateCcw, title: "connect2.tRepair" },
  "guide.winOthers": { icon: Trash2, title: "connect2.tOldDevices" },
  "guide.linuxRepair": { icon: RotateCcw, title: "connect2.tRepair" },
  "guide.androidRepair": { icon: RotateCcw, title: "connect2.tRepair" },
  "guide.androidRestart": { icon: RotateCw, title: "connect2.tRestart" },
  "connect2.macRepair": { icon: RotateCcw, title: "connect2.tRepair" },
  "guide.bridgeNoDevicesStep": { icon: Laptop, title: "connect2.tMacConnect" },

  // The right row of the list
  "guide.pickEntry": { icon: ListChecks, title: "connect2.tPick" },
  "guide.tryOtherEntry": { icon: ListChecks, title: "connect2.tOther" },
  "guide.handshakeWrongDevice": { icon: ListChecks, title: "connect2.tWrong" },
  "guide.bleStepName": { icon: ListChecks, title: "connect.iosTilePickTitle" },
  "guide.iosPickName": { icon: ListChecks, title: "connect.iosTilePickTitle" },
  "guide.standardEntryTb": { icon: ListFilter, title: "connect2.tOther" },
  "guide.tbListEmpty": { icon: ListFilter, title: "connect2.tFullList" },
  "connect.filteredMissed": { icon: ListFilter, title: "connect2.tWiden" },
  "connect2.bridgeOtherChannel": { icon: ListChecks, title: "connect2.tryChannel" },

  // Awake, close and not taken by something else
  "guide.stepBudsOut": { icon: Headphones, title: "connect2.tOut" },
  "guide.androidBuds": { icon: Headphones, title: "connect2.tOut" },
  "guide.bleKeepClose": { icon: Headphones, title: "connect2.tClose" },
  "connect2.droppedAwake": { icon: Headphones, title: "connect2.tClose" },
  "guide.bleStepPairingMode": { icon: PackageOpen, title: "connect2.tPairingMode" },
  "guide.iosCaseFirst": { icon: PackageOpen, title: "connect2.tCase" },
  "guide.iosTakeOutNext": { icon: Headphones, title: "connect2.tTakeOut" },
  "connect2.droppedCharge": { icon: BatteryCharging, title: "connect2.tCharge" },
  "guide.stepCloseApps": { icon: Smartphone, title: "connect2.tApps" },
  "guide.phoneCloseApps": { icon: Smartphone, title: "connect2.tApps" },
  "guide.portBusy": { icon: Unplug, title: "connect2.tBusy" },
  "guide.androidPortBusy": { icon: Unplug, title: "connect2.tBusy" },
  "connect2.droppedOtherDevice": { icon: Unplug, title: "connect2.tOtherDevices" },

  // Permissions
  "guide.androidPerms": { icon: Smartphone, title: "connect2.tPerms" },
  "guide.macBtPermission": { icon: Bluetooth, title: "connect2.tMacBrowser" },
  "connect2.macBtTerminal": { icon: Terminal, title: "connect2.tTerminal" },
  "connect2.iosAllowBluefy": { icon: Bluetooth, title: "connect2.tBluefy" },

  // Start something again, or go another way
  "guide.bridgeRestartStep": { icon: Terminal, title: "connect2.tBridgeRestart" },
  "connect2.iosReload": { icon: RotateCw, title: "connect2.reload" },
  "connect2.iosRestartBluefy": { icon: RotateCw, title: "connect2.tRestartBluefy" },
  "guide.serialAlt": { icon: Bluetooth, title: "connect2.tSerial" },
  "guide.androidSerialAlt": { icon: Bluetooth, title: "connect2.tSerial" },
  "guide.macBleAlt": { icon: Bluetooth, title: "connect2.tMacBle" },
  "guide.iosUseComputer": { icon: Laptop, title: "connect2.handoffTitle" },
  "guide.iosHrComputer": { icon: Laptop, title: "connect2.tHr" },
};
