import {
  AppWindow,
  AudioLines,
  BluetoothSearching,
  CircleHelp,
  HardDriveDownload,
  SlidersHorizontal,
} from "lucide-react";
import type { IconType } from "../components/ui";
import type { MessageKey } from "../i18n";
import type { ReportCategory } from "./schema";

/** How each problem type looks in the form and in "Your reports". */
export const CATEGORY_UI: Record<
  ReportCategory,
  { icon: IconType; title: MessageKey; hint: MessageKey; placeholder: MessageKey }
> = {
  connect: {
    icon: BluetoothSearching,
    title: "report.cat.connect",
    hint: "report.cat.connectHint",
    placeholder: "report.descPlaceholder.connect",
  },
  firmware: {
    icon: HardDriveDownload,
    title: "report.cat.firmware",
    hint: "report.cat.firmwareHint",
    placeholder: "report.descPlaceholder.firmware",
  },
  settings: {
    icon: SlidersHorizontal,
    title: "report.cat.settings",
    hint: "report.cat.settingsHint",
    placeholder: "report.descPlaceholder.settings",
  },
  sound: {
    icon: AudioLines,
    title: "report.cat.sound",
    hint: "report.cat.soundHint",
    placeholder: "report.descPlaceholder.sound",
  },
  app: {
    icon: AppWindow,
    title: "report.cat.app",
    hint: "report.cat.appHint",
    placeholder: "report.descPlaceholder.app",
  },
  other: {
    icon: CircleHelp,
    title: "report.cat.other",
    hint: "report.cat.otherHint",
    placeholder: "report.descPlaceholder.other",
  },
};
