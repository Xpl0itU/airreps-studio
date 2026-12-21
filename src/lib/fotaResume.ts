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
 * the file again from the start (`rejectStagedCopy`).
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
 * first page is not from this file, a page could not be read, or the pages before the break
 * did not all match.
 */
export async function countStagedPages(
  pages: readonly StagedPage[],
  readPage: (addr: number) => Promise<Uint8Array | null>,
): Promise<number> {
  let unreadable = false;
  const matches = async (index: number): Promise<boolean> => {
    const got = await readPage(pages[index].addr);
    if (!got) {
      unreadable = true;
      return false;
    }
    const want = pages[index].data;
    return got.length === want.length && want.every((b, i) => got[i] === b);
  };

  if (pages.length === 0 || !(await matches(0))) return 0;
  let staged = 1;
  let end = pages.length;
  while (staged < end) {
    const mid = Math.ceil((staged + end) / 2);
    if (await matches(mid - 1)) staged = mid;
    else end = mid - 1;
    if (unreadable) return 0;
  }
  for (let i = Math.max(1, staged - TAIL_PAGES); i < staged; i++) {
    if (!(await matches(i))) return 0;
  }
  return staged;
}

export interface ResumePlan {
  /** First sector to erase; equal to the sector count when the whole file is there. */
  firstSector: number;
  /** First entry of the page list to write; equal to its length when nothing is left. */
  firstPage: number;
  /** Share of the pages that is kept. `0` means a full transfer. */
  keptPercent: number;
}

/**
 * Where to continue. The sector holding the first missing page may be half written, and NOR
 * flash can only clear bits, so that sector is erased again and written from its start.
 * Every sector after it is erased too rather than assumed blank.
 */
export function planResume(
  pages: readonly StagedPage[],
  startAddr: number,
  sectors: number,
  staged: number,
): ResumePlan {
  if (staged >= pages.length) {
    return { firstSector: sectors, firstPage: pages.length, keptPercent: 100 };
  }
  const firstSector =
    staged <= 0 ? 0 : Math.floor((pages[staged].addr - startAddr) / SECTOR);
  const sectorAddr = startAddr + firstSector * SECTOR;
  const firstPage = pages.findIndex((p) => p.addr >= sectorAddr);
  return {
    firstSector,
    firstPage,
    keptPercent: Math.floor((firstPage / pages.length) * 100),
  };
}

export interface StagedReadOptions {
  storageType: number;
  signal?: AbortSignal;
  /** Read the other earbud through the 0x0D01 relay. */
  peer?: PeerDestination;
  /** Error to throw when the link is gone, so a drop is not mistaken for "nothing staged". */
  linkDroppedMessage: string;
}

/** Reads one staging page with the read-only 0x0403 command; `null` when it can't be read. */
export function stagedPageReader(
  race: RaceClient,
  options: StagedReadOptions,
): (addr: number) => Promise<Uint8Array | null> {
  return async (addr) => {
    try {
      return await dumpFlashRegion(race, flashOffset(addr), PAGE, {
        storageType: options.storageType,
        signal: options.signal,
        peer: options.peer,
        onProgress: () => {},
      });
    } catch {
      if (options.signal?.aborted) throw new Error("Firmware update cancelled by user.");
      if (!race.transport.connected) throw new Error(options.linkDroppedMessage);
      return null;
    }
  };
}

/**
 * Files whose resumed copy failed the unit's own integrity check in this page session. They
 * are written in full until a copy passes, so a bad resume can't repeat itself.
 */
const rejected = new Set<string>();
const fileKey = (data: Uint8Array) => toHex(data.subarray(0, 32));

export function rejectStagedCopy(data: Uint8Array): void {
  rejected.add(fileKey(data));
}

export function acceptStagedCopy(data: Uint8Array): void {
  rejected.delete(fileKey(data));
}

export function mayResume(data: Uint8Array): boolean {
  return !rejected.has(fileKey(data));
}
