import type { ReactNode } from "react";
import type { CommunityFirmwareEntry } from "../lib/models";
import type { FlashFamily } from "./run";

/** `warning` does not stop the update, `failed` does. */
export type CheckState = "ok" | "waiting" | "warning" | "failed";

export interface FlashCheck {
  id: string;
  title: string;
  state: CheckState;
  detail?: ReactNode;
  /** The engine's own reason, shown with technical names on. */
  tech?: string;
  /** Not asked yet: the owner starts this check, see `Flasher.recheck`. */
  onDemand?: boolean;
  /** An earbud is half-written, so no help may send it into the case. */
  keepOut?: boolean;
  /** Installing this version first makes the check pass. */
  first?: CommunityFirmwareEntry;
}

/** A box the owner ticks. Its text is what they agree to. */
export interface Confirmation {
  id: string;
  text: ReactNode;
  checked: boolean;
  disabled: boolean;
  onChange: (checked: boolean) => void;
  /** Stands out: this build has been tried on few earbuds or none. */
  tester?: boolean;
}

export interface ChosenFirmware {
  /** Short name, e.g. "ULTRA 1.7.0". */
  name: string;
  /** The catalog build, or null for a file of one's own and one from the maker. */
  entry: CommunityFirmwareEntry | null;
  fileNames: string[];
  size: number;
  sha256: string;
}

export interface Loading {
  /** The catalog build being fetched, or null for a file. */
  entryId: string | null;
  percent: number | null;
}

/** What the screens need to know about an update, the same for all four chip families. */
export interface Flasher {
  family: FlashFamily;
  chosen: ChosenFirmware | null;
  loading: Loading | null;
  /** Why the file could not be loaded. */
  problem: string | null;
  checks: FlashCheck[];
  confirmations: Confirmation[];
  /** Every gate of this family is open and every box is ticked. */
  canInstall: boolean;
  install: () => Promise<void>;
  /** Both resolve to true when the file can be looked at on the next screen. */
  loadBuild: (entry: CommunityFirmwareEntry) => Promise<boolean>;
  loadFiles: (files: File[]) => Promise<boolean>;
  forget: () => void;
  /** Ask the earbuds again, for a check that can change by itself. */
  recheck: (() => void) | null;
  rechecking: boolean;
  /** What a file of one's own looks like for this family. */
  files: { accept: string; leftAndRight: boolean; demo: (() => Promise<boolean>) | null };
  maker: MakerServer | null;
}

export interface MakerUpdate {
  version: string | null;
  /** The maker has something newer than what the earbuds run. */
  isNewer: boolean;
  notes: string | null;
  fileNames: string[];
  /** Why Studio does not install this update; null when it can. */
  blocked: string | null;
}

/** The server the earbuds' maker puts its own updates on. */
export interface MakerServer {
  name: string;
  /** False when the earbuds did not report what the server is asked with. */
  canAsk: boolean;
  /** What the maker's own server is asked with for these earbuds, where a browser can open that. */
  address: string | null;
  asking: boolean;
  answer: MakerUpdate | null;
  problem: string | null;
  downloading: { percent: number | null } | null;
  ask: () => Promise<void>;
  /** Fetches and loads the files; true when they can be looked at on the next screen. */
  download: () => Promise<boolean>;
}
