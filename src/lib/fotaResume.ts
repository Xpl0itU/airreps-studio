/**
 * Continue an interrupted firmware transfer instead of starting over.
 *
 * Nothing about the earlier attempt is stored in the browser. What is already in the
 * staging flash is read back from the unit itself, so this also works after a page reload
 * and when the other earbud answers after a reconnect.
 *
 * Why the staging flash can be trusted to show where an attempt stopped:
 *   - The first page of a package holds the SHA-256 of everything after it, so a matching
 *     first page means "this exact file", never a similar build.
 *   - Every flasher here erases upwards from its first sector and only then writes pages
 *     upwards. A matching first page therefore means no later update has started erasing,
 *     and the pages that match form one run from the start.
 *
 * A wrong guess costs time, not earbuds: the unit still checks the SHA-256 of the whole
 * staged file before a commit is sent. If that check fails after a resume, the caller writes
 * the file again from the start (`rejectStagedCopy`). If attempts keep stopping at the same
 * place, the file is also written in full (`mayContinueFrom`), so a resume can't get stuck.
 */

import { dumpFlashRegion } from "./dumper";
import type { FotaProgress } from "./fota";
import { flashOffset } from "./maxLayout";
import { type PeerDestination, type RaceClient, toHex } from "./race";

export interface StagedPage {
  addr: number;
  data: Uint8Array;
}

/**
 * True when a transfer stopped after pages were written, so the next attempt can continue.
 * From 50% on, the first bud is done whatever the stage.
 */
export function canContinueLater(progress: FotaProgress | null): boolean {
  if (!progress || progress.stage === "committing" || progress.stage === "complete") return false;
  return progress.stage === "program" || progress.percent >= 50;
}

const PAGE = 256;
const SECTOR = 4096;
/** Pages just before the break that are all compared, not only sampled: one 4 KB sector. */
const TAIL_PAGES = SECTOR / PAGE;

/** The non-blank 256-byte pages of a package, in flash order. */
export function buildStagedPages(data: Uint8Array, startAddr: number): StagedPage[] {
  const pages: StagedPage[] = [];
  for (let off = 0; off < data.length; off += PAGE) {
    const page = new Uint8Array(PAGE).fill(0xff);
    page.set(data.subarray(off, Math.min(off + PAGE, data.length)));
    if (page.some((b) => b !== 0xff)) {
      pages.push({ addr: (startAddr + off) >>> 0, data: page });
    }
  }
  return pages;
}

/**
 * How many pages, counted from the start, are already in flash. `0` means start over: the
 * first page is not from this file or can't be read, or the pages before the break did not
 * all match. A page that can't be read further on counts as missing, so a weak link costs a
 * few sectors and not the whole transfer.
 */
export async function countStagedPages(
  pages: readonly StagedPage[],
  readPage: (addr: number) => Promise<Uint8Array | null>,
): Promise<number> {
  const check = async (index: number): Promise<"match" | "differs" | "unreadable"> => {
    const got = await readPage(pages[index].addr);
    if (!got) return "unreadable";
    const want = pages[index].data;
    return got.length === want.length && want.every((b, i) => got[i] === b)
      ? "match"
      : "differs";
  };

  if (pages.length === 0 || (await check(0)) !== "match") return 0;
  let staged = 1;
  let end = pages.length;
  while (staged < end) {
    const mid = Math.ceil((staged + end) / 2);
    if ((await check(mid - 1)) === "match") staged = mid;
    else end = mid - 1;
  }
  // Every page just before the break has to match, not only the sampled ones.
  for (let attempt = 0; attempt < 3; attempt++) {
    let unreadableAt = -1;
    for (let i = Math.max(1, staged - TAIL_PAGES); i < staged; i++) {
      const found = await check(i);
      if (found === "differs") return 0;
      if (found === "unreadable") {
        unreadableAt = i;
        break;
      }
    }
    if (unreadableAt < 0) return staged;
    staged = unreadableAt;
  }
  return 0;
}

export interface ResumePlan {
  /** First sector to erase. */
  firstSector: number;
  /** First entry of the page list to write. `0` means a full transfer. */
  firstPage: number;
  /** Share of the pages that is kept, for messages. At least 1 when anything is kept. */
  keptPercent: number;
}

/**
 * Where to continue. The sector holding the first missing page may be half written, and NOR
 * flash can only clear bits, so that sector is erased again and written from its start.
 * Every sector after it is erased too rather than assumed blank.
 *
 * The last sector is always written again, even when the whole file is there. The unit's own
 * check only proves that some complete package is staged, so this makes sure the file being
 * checked is this one and not an older package on a bud whose reads were answered by the other.
 */
export function planResume(
  pages: readonly StagedPage[],
  startAddr: number,
  sectors: number,
  staged: number,
): ResumePlan {
  const full: ResumePlan = { firstSector: 0, firstPage: 0, keptPercent: 0 };
  if (staged <= 0 || pages.length === 0) return full;
  const next = pages[Math.min(staged, pages.length - 1)];
  const firstSector = Math.min(sectors - 1, Math.floor((next.addr - startAddr) / SECTOR));
  const sectorAddr = startAddr + firstSector * SECTOR;
  const firstPage = pages.findIndex((p) => p.addr >= sectorAddr);
  if (firstPage <= 0) return full;
  return {
    firstSector,
    firstPage,
    keptPercent: Math.max(1, Math.floor((firstPage / pages.length) * 100)),
  };
}

export interface StagedReadOptions {
  storageType: number;
  signal?: AbortSignal;
  /** Read the other earbud through the 0x0D01 relay. Asked again before every read. */
  peer?: () => PeerDestination;
  /** Look up the other earbud's address again after a failed relayed read. */
  refreshPeer?: () => Promise<unknown>;
  /** Error to throw when the link is gone, so a drop is not mistaken for "nothing staged". */
  linkDroppedMessage: string;
}

/** Tries per page: fewer until the unit has answered once, as some firmware can't read back. */
const READ_TRIES_FIRST = 2;
const READ_TRIES = 3;

/** Reads one staging page with the read-only 0x0403 command; `null` when it can't be read. */
export function stagedPageReader(
  race: RaceClient,
  options: StagedReadOptions,
): (addr: number) => Promise<Uint8Array | null> {
  let answered = false;
  return async (addr) => {
    for (let attempt = 1; ; attempt++) {
      try {
        const page = await dumpFlashRegion(race, flashOffset(addr), PAGE, {
          storageType: options.storageType,
          signal: options.signal,
          peer: options.peer?.(),
          onProgress: () => {},
        });
        answered = true;
        return page;
      } catch {
        if (options.signal?.aborted) throw new Error("Firmware update cancelled by user.");
        if (!race.transport.connected) throw new Error(options.linkDroppedMessage);
        if (attempt >= (answered ? READ_TRIES : READ_TRIES_FIRST)) return null;
        await options.refreshPeer?.();
      }
    }
  };
}

/**
 * What this page session knows about continuing a file on one unit. `unit` tells the two buds
 * of a pair apart, because both often get the same file.
 */
interface ResumeRecord {
  /** The continued copy failed: write the file in full until a copy passes. */
  rejected: boolean;
  /** Where the last attempt continued from, and how many in a row got no further. */
  from: number;
  stalled: number;
}
const records = new Map<string, ResumeRecord>();
const MAX_STALLED = 2;
const recordKey = (data: Uint8Array, unit: string) => `${unit}:${toHex(data.subarray(0, 32))}`;

/** The continued copy failed the unit's own check, or could not be finished. */
export function rejectStagedCopy(data: Uint8Array, unit: string): void {
  records.set(recordKey(data, unit), { rejected: true, from: 0, stalled: 0 });
}

/** The copy on this unit passed its check. */
export function acceptStagedCopy(data: Uint8Array, unit: string): void {
  records.delete(recordKey(data, unit));
}

export function mayResume(data: Uint8Array, unit: string): boolean {
  return !records.get(recordKey(data, unit))?.rejected;
}

/**
 * Call once per attempt with how much is already there (`0` = full transfer). `false` when
 * attempts keep starting from the same place: whatever stops them may be the resume itself,
 * so this one writes the whole file, as an update without resume would.
 */
export function mayContinueFrom(data: Uint8Array, unit: string, from: number): boolean {
  const key = recordKey(data, unit);
  const last = records.get(key);
  if (last?.rejected) return false;
  if (from <= 0) {
    records.delete(key);
    return false;
  }
  const stalled = last && from <= last.from ? last.stalled + 1 : 0;
  if (stalled >= MAX_STALLED) {
    records.delete(key);
    return false;
  }
  records.set(key, { rejected: false, from, stalled });
  return true;
}
