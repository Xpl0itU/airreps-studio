/**
 * HR (BullSuper) Dual-Bud TWS FOTA engine — Airoha RACE over SPP / BLE / macOS Bridge.
 *
 * Verified byte-for-byte against decompiled BullSuper (`BtOtaManager`, `OtaUpgradePresenter`,
 * `AirohaConnector`, `Airoha1562FotaMgr`, `libfota1562`, and `libfota1568`):
 *
 *   - Secondary RACE SPP UUID: `00000000-0000-0000-0099-aabbccddeeff`
 *   - Chip auto-detection: NVKEY `0x1002` (`CommonStageReadChipName`)
 *     * `AB1562*` (AB1562A / AB1562E / AB1562M / AB1562AE) -> `libfota1562` relay protocol
 *     * `AB1565*` / `AB1568*` / `AB1571*` / `AB1577*` -> `libfota1568` relay protocol
 *   - Dual-file L/R packages: Agent Left/Right side probed via `0x0CD4` or NVKEY `0xF2B5`
 *     (`val[1] === 2` -> Agent is Right, `1` -> Agent is Left) so Left `.bin` ALWAYS goes to
 *     the Left bud and Right `.bin` ALWAYS goes to the Right bud.
 *   - Post-OTA identity backup/restore (`RecoverBean`): saves `AT+CA` (BT name), `AT+SN`,
 *     `AT+SNL`, `AT+SNR`, `AT+ICON` (`CM`), and `AT+EQE` (`CN`) before commit and restores
 *     them on reconnect if the firmware update resets NVDM.
 */

import {
  type ByteTransport,
  type PeerDestination,
  PartnerRelayRejectedError,
  RACE_CMD,
  RACE_TYPE_INDICATION,
  RACE_TYPE_RESPONSE,
  RaceClient,
  type RaceFrame,
  buildRaceFrame,
  buildRelayFrame,
  toHex,
  crc8Airoha,
} from "./race";
import {
  type AirohaChipFamily,
  type FlashOptions,
  type FotaPackageInfo,
  type FotaProgress,
  type InstallResult,
  classifyAirohaChipFamily,
  flashTwsFota,
  matchesRecoveryConfirmation,
  parseFotaPackage,
  requireBatteryLevels,
  requireProjectMatch,
  waitForPeerDestination,
} from "./fota";
import {
  acceptStagedCopy,
  buildStagedPages,
  countStagedPages,
  mayContinueFrom,
  mayResume,
  planResume,
  rejectStagedCopy,
  stagedPageReader,
} from "./fotaResume";
import {
  type EarbudName,
  type FlashTarget,
  FlashError,
  type Refusal,
  earbudNames,
  hexAddress,
  hexStatus,
  noAnswer,
  refusal,
  refusalError,
  refusedStep,
  sayWith,
  whyOf,
} from "./flashText";
import { isDemoSerial, resetValues, usableSerial } from "./identityGuard";
import { say } from "./say";
import { HR_KEY, HR_KEY_V1 } from "./updateRecords";
import { hrProfileFamily, type HrClient, type HrDeviceInfo, type HrSettings } from "./hr";
import { isDualCupProject } from "./airohaProject";

/** Airoha RACE SPP UUID opened by BullSuper `BtOtaManager.AIROHA_SPP_UUID` for OTA. */
export const HR_RACE_SPP_UUID = "00000000-0000-0000-0099-aabbccddeeff";

/** BullSuper official OTA version lookup endpoint (`Net.java` / `RequestInterface.java`). */
export const BULLSUPER_OTA_BASE_URL = "http://43.138.251.38/upgrade";

export type HrFotaProtocol = "ab1562" | "ab1568";

export interface HrFotaProbe {
  chipName: string | null;
  /** Where `chipName` was read: NVKEY `0x1002` (what BullSuper checks) or the build info. */
  chipNameSource?: "nvkey-0x1002" | "build-info" | null;
  chipFamily: AirohaChipFamily;
  /**
   * `null`: Studio has not confirmed how this chip takes firmware updates (AB1563, or a chip
   * it cannot map), so flashing is refused before anything is sent.
   */
  protocol: HrFotaProtocol | null;
  agentSide: "left" | "right" | null;
  peer: PeerDestination | null;
  batteryAgent: number | null;
  batteryPartner: number | null;
}

/** `reason` and `text` say why not. */
export interface HrFotaCompatibility extends Partial<Refusal> {
  ok: boolean;
}

export type HrFotaInput =
  | { mode: "dual"; leftData: Uint8Array; rightData: Uint8Array }
  | { mode: "unified"; data: Uint8Array };

export interface HrFotaOptions {
  signal?: AbortSignal;
  onProgress: (p: FotaProgress) => void;
  minBatteryPercent?: number;
  hrChipModel?: string | null;
  probe?: HrFotaProbe | null;
  /**
   * Board check for the packages being flashed. Required: `flashHrTwsFota` refuses to run
   * without it, so no caller can skip the check by leaving it out.
   */
  boardGate?: HrBoardGate;
}

/** A catalog HR image and the one board profile it was built for. */
export interface HrKnownImage {
  /** FOTA payload SHA-256 (the header hash the catalog pins). */
  sha256: string;
  /** BullSuper `deviceType` (first 5 `VER=` segments), e.g. `A5G_BY_G23_M03_EQ2`. */
  deviceType: string;
  label: string;
}

/**
 * Where a package came from, as far as the board check is concerned:
 *   - `"file"`: chosen from disk or loaded from the catalog. Only its hash can vouch for it.
 *   - `"vendor-lookup"`: returned by the vendor's OTA server for the board profile the
 *     connected earbuds reported. The server made the board choice.
 *   - `"demo"`: synthetic package on the simulated demo transport.
 */
export type HrPackageSource = "file" | "vendor-lookup" | "demo";

export interface HrBoardGate {
  /** Board profile the connected earbuds report, or null when `VER=` was not readable. */
  connectedDeviceType: string | null;
  knownImages: ReadonlyArray<HrKnownImage>;
  source: HrPackageSource;
  /** What the owner typed into the confirmation field, if anything. */
  confirmation?: string | null;
  /**
   * Catalog images that are known not to be HR firmware: builds for the other product
   * families, and builds that are withheld. A match is a hard block.
   */
  foreignImages?: ReadonlyArray<{ sha256: string; label: string }>;
}

/** Every catalog image hash that does not belong to an HR board (see `foreignImages`). */
export function hrForeignImagesFromCatalog(
  entries: ReadonlyArray<{
    version: string;
    sha256?: string;
    rightSha256?: string;
    hrDeviceType?: string;
  }>,
): Array<{ sha256: string; label: string }> {
  return entries.flatMap((e) =>
    e.hrDeviceType
      ? []
      : [e.sha256, e.rightSha256]
          .filter((sha): sha is string => Boolean(sha))
          .map((sha256) => ({ sha256, label: e.version })),
  );
}

/** Catalog entries that pin an HR image to one board profile. */
export function hrKnownImagesFromCatalog(
  entries: ReadonlyArray<{
    version: string;
    sha256?: string;
    hrDeviceType?: string;
  }>,
): HrKnownImage[] {
  return entries.flatMap((e) =>
    e.sha256 && e.hrDeviceType
      ? [{ sha256: e.sha256, deviceType: e.hrDeviceType, label: e.version }]
      : [],
  );
}

/** Typed when neither the earbuds nor the file can name a board. */
export const HR_UNVERIFIED_BOARD_PHRASE = "FLASH WITHOUT BOARD CHECK";

export type HrBoardVerdict =
  /** Every package is a catalog image for the connected board, or the vendor chose it. */
  | { status: "verified"; via: "catalog" | "vendor-lookup" | "demo" }
  /**
   * Never flashable from the HR card, whatever is typed:
   * - `two-boards`: the packages are catalog images for two different boards;
   * - `not-hr`: a package is a catalog image for another product family, or one that
   *   is withheld.
   */
  | ({
      status: "blocked";
      /** - `other-family`: a catalog image for another HR board line (e.g. A5G on A6E). */
      kind: "two-boards" | "not-hr" | "other-family";
    } & Refusal)
  /**
   * Studio cannot show that the package fits the connected board. The owner may still
   * proceed by typing `token`, which names the board they take responsibility for.
   */
  | ({
      status: "needs-confirmation";
      /**
       * - `other-board`: a catalog image for a board the earbuds do not report.
       * - `unlisted`: not a catalog image; the earbuds report `connectedDeviceType`.
       * - `nothing-known`: not a catalog image and the earbuds report no board.
       */
      kind: "other-board" | "unlisted" | "nothing-known";
      token: string;
      /** Board the package is known to be for (`other-board` only). */
      packageDeviceType: string | null;
      connectedDeviceType: string | null;
    } & Refusal);

function sameBoard(a: string | null | undefined, b: string | null | undefined) {
  return Boolean(a && b && a.trim().toUpperCase() === b.trim().toUpperCase());
}

/**
 * HR board check. The board a BullSuper image was built for is only visible after LZMA
 * decompression, which Studio cannot do, and the two HR images in the catalog are almost
 * entirely different code. So a package counts as right for the connected board only when
 * its hash is one the catalog pins for that board (or the vendor's server picked it for
 * that board). Everything else needs a typed confirmation that names a board: that keeps
 * a wrongly flashed or half-updated pair recoverable without ever passing silently.
 */
export function assessHrBoard(
  pkgs: ReadonlyArray<Pick<FotaPackageInfo, "computedSha256" | "sha256Valid">>,
  gate: Pick<
    HrBoardGate,
    "connectedDeviceType" | "knownImages" | "source" | "foreignImages"
  >,
): HrBoardVerdict {
  // A file the catalog knows as something other than HR firmware is certainly wrong for
  // these earbuds. That is not a case for a typed confirmation.
  for (const pkg of pkgs) {
    const hash = pkg.computedSha256.toLowerCase();
    const foreign = gate.foreignImages?.find(
      (k) => k.sha256.toLowerCase() === hash,
    );
    if (foreign) {
      return {
        status: "blocked",
        kind: "not-hr",
        ...refusal("flash.hr.notHr", { build: foreign.label }),
      };
    }
  }
  const connected = gate.connectedDeviceType?.trim() || null;
  // A catalog image for another board line is never right, whatever is typed and wherever
  // the file came from: A5G iOS 27 patches must not reach an A6E (AB1563E) board.
  const connectedFamily = hrProfileFamily(connected);
  if (connectedFamily && gate.source !== "demo") {
    for (const pkg of pkgs) {
      if (!pkg.sha256Valid) continue;
      const hash = pkg.computedSha256.toLowerCase();
      const known = gate.knownImages.find((k) => k.sha256.toLowerCase() === hash);
      const family = hrProfileFamily(known?.deviceType);
      if (known && family && family !== connectedFamily) {
        return {
          status: "blocked",
          kind: "other-family",
          ...refusal("flash.hr.otherFamily", {
            build: known.label,
            fileBoard: known.deviceType,
            earbudBoard: connected ?? connectedFamily,
          }),
        };
      }
    }
  }
  if (gate.source === "demo") return { status: "verified", via: "demo" };
  if (gate.source === "vendor-lookup" && connected) {
    return { status: "verified", via: "vendor-lookup" };
  }

  const boards = pkgs.map((pkg) => {
    if (!pkg.sha256Valid) return null;
    const hash = pkg.computedSha256.toLowerCase();
    return (
      gate.knownImages.find((k) => k.sha256.toLowerCase() === hash)
        ?.deviceType ?? null
    );
  });
  const named = Array.from(
    new Set(boards.filter((b): b is string => b !== null).map((b) => b.toUpperCase())),
  );
  if (named.length > 1) {
    return {
      status: "blocked",
      kind: "two-boards",
      ...refusal("flash.hr.twoBoards", { first: named[0], second: named[1] }),
    };
  }
  const allKnown = boards.length > 0 && boards.every((b) => b !== null);
  const packageBoard = boards.find((b): b is string => b !== null) ?? null;

  if (allKnown && sameBoard(packageBoard, connected)) {
    return { status: "verified", via: "catalog" };
  }
  if (packageBoard && !sameBoard(packageBoard, connected)) {
    return {
      status: "needs-confirmation",
      kind: "other-board",
      token: packageBoard,
      packageDeviceType: packageBoard,
      connectedDeviceType: connected,
      ...(connected
        ? refusal("flash.hr.otherBoard", { fileBoard: packageBoard, earbudBoard: connected })
        : refusal("flash.hr.boardNotReported", { fileBoard: packageBoard })),
    };
  }
  if (connected) {
    return {
      status: "needs-confirmation",
      kind: "unlisted",
      token: connected,
      packageDeviceType: null,
      connectedDeviceType: connected,
      ...refusal("flash.hr.unlisted", { earbudBoard: connected }),
    };
  }
  return {
    status: "needs-confirmation",
    kind: "nothing-known",
    token: HR_UNVERIFIED_BOARD_PHRASE,
    packageDeviceType: null,
    connectedDeviceType: null,
    ...refusal("flash.hr.nothingKnown"),
  };
}

/** True when the verdict lets the flash go ahead, given what the owner typed. */
export function isHrBoardCleared(
  verdict: HrBoardVerdict,
  confirmation: string | null | undefined,
): boolean {
  if (verdict.status === "verified") return true;
  if (verdict.status === "blocked") return false;
  return matchesRecoveryConfirmation(confirmation, verdict.token);
}

/** What an update can reset on HR earbuds. An empty value was not read, or not reset. */
interface HrIdentity {
  btName: string;
  serial: string;
  serialLeft: string;
  serialRight: string;
  iconId: number | null;
  eqEnable: number | null;
}

export interface HrOtaRecoverySnapshot extends HrIdentity {
  savedAt: number;
}

const SECTOR = 4096;

/**
 * Derive BullSuper's `deviceType` & direct official OTA metadata URL from `VER=`.
 * Matches `OtaFragmentPresenter.java`: first 5 underscore-separated segments.
 */
export function getBullSuperOtaLookup(
  otaVersion: string | null | undefined,
): { deviceType: string; url: string } | null {
  if (!otaVersion) return null;
  const parts = otaVersion
    .trim()
    .split("_")
    .filter((s) => s.length > 0);
  if (parts.length < 5) return null;
  const deviceType = parts.slice(0, 5).join("_");
  return {
    deviceType,
    url: `${BULLSUPER_OTA_BASE_URL}?deviceType=${encodeURIComponent(deviceType)}&gray=`,
  };
}

/**
 * Which FOTA library an HR unit takes, or `null` to refuse flashing.
 *
 * BullSuper's `AirohaConnector` reads the chip name (NVKEY `0x1002`) and picks:
 * `AB1562*` → `libfota1562`; `AB1565*` / `AB1568*` / `MT*` → `libfota1568`; anything else,
 * including AB1563, → `libfota155x`, which Studio does not implement. Studio follows the
 * first two and refuses the rest until a protocol is confirmed on hardware:
 * - any AB1563 in the RACE chip name or the `AT+CB` chip (e.g. code `15E`);
 * - a chip name, or with none an `AT+CB` chip, that maps to neither library.
 */
export function selectHrFotaProtocol(
  chipName: string | null | undefined,
  hrChipModel?: string | null,
): HrFotaProtocol | null {
  const race = (chipName ?? "").trim().toUpperCase();
  const atcb = (hrChipModel ?? "").trim().toUpperCase();
  if (/AB1563/.test(`${race} ${atcb}`)) return null;
  const pick = (chip: string): HrFotaProtocol | null => {
    if (/AB1562/.test(chip)) return "ab1562";
    if (/AB156[58]|\bMT\d{4}/.test(chip)) return "ab1568";
    return null;
  };
  return race ? pick(race) : pick(atcb);
}

/**
 * Safety check preventing TigerBuilder (`FlyCC` `V310.*` / `S865` / `S705`) or wrong-silicon
 * FOTA binaries from being flashed onto HR (BullSuper) earbuds.
 */
export function checkHrFotaCompatibility(
  pkg: FotaPackageInfo,
  hrChipModel?: string | null,
  raceChipName?: string | null,
): HrFotaCompatibility {
  if (!pkg.sha256Valid) {
    return { ok: false, ...refusal("flash.file.damaged", {}, "SHA-256 mismatch") };
  }
  if (!pkg.isAirohaFotaCompatible) {
    return {
      ok: false,
      ...refusal("flash.hr.notFirmware", {}, `target chip: ${pkg.targetChip ?? "unknown"}`),
    };
  }
  // Hard block TigerBuilder / FlyCC builds (`V310.*` with YFY project code S865/S705/S605/F01).
  if (
    pkg.version &&
    (/^V310\./i.test(pkg.version) ||
      /\b(YFY|FLYCC|ULTRA)\b/i.test(pkg.version))
  ) {
    return {
      ok: false,
      ...refusal("flash.hr.tigerBuilder", { file: pkg.version }),
    };
  }
  if (pkg.targetBoard && /YFY/i.test(pkg.targetBoard)) {
    return {
      ok: false,
      ...refusal("flash.hr.tigerBuilder", { file: pkg.targetBoard }),
    };
  }

  const deviceFamily = classifyAirohaChipFamily(raceChipName || hrChipModel);
  if (
    deviceFamily !== "unknown" &&
    pkg.chipFamily !== "unknown" &&
    deviceFamily !== pkg.chipFamily
  ) {
    return {
      ok: false,
      ...refusal(
        "flash.hr.otherChip",
        {
          fileChip: pkg.targetChip ?? pkg.chipFamily,
          earbudChip: raceChipName || hrChipModel || deviceFamily,
        },
        deviceFamily,
      ),
    };
  }

  return { ok: true };
}

/**
 * Probe the HR earbuds' Airoha RACE channel for chip family, Agent Left/Right side,
 * AWS Partner relay destination, and per-bud battery levels.
 */
export async function probeHrRaceChannel(
  race: RaceClient,
  hrChipModel?: string | null,
): Promise<HrFotaProbe> {
  const { name: chipName, source: chipNameSource } =
    await race.readChipNameWithSource(1800);
  const chipFamily = classifyAirohaChipFamily(chipName || hrChipModel);
  const protocol = selectHrFotaProtocol(chipName, hrChipModel);
  const agentSide = await race.getAudioChannel(1500);
  const peer = await race.getPeerDestination(1500);

  let batteryAgent: number | null = null;
  let batteryPartner: number | null = null;
  try {
    const r = await race.request(
      buildRaceFrame(RACE_CMD.TWS_GET_BATTERY, new Uint8Array([0x00])),
      (f) =>
        f.cmd === RACE_CMD.TWS_GET_BATTERY && f.type === RACE_TYPE_INDICATION,
      1500,
    );
    if (r.payload.length >= 3 && r.payload[0] === 0 && r.payload[2] <= 100) {
      batteryAgent = r.payload[2];
    }
  } catch {
    // Optional; HR AT+CC already provides live battery
  }
  if (peer) {
    try {
      const inner = buildRaceFrame(
        RACE_CMD.TWS_GET_BATTERY,
        new Uint8Array([0x00]),
      );
      const pr = await race.relayRaceFrame(
        inner,
        peer,
        RACE_CMD.TWS_GET_BATTERY,
        RACE_TYPE_INDICATION,
        1800,
      );
      if (
        pr.payload.length >= 3 &&
        pr.payload[0] === 0 &&
        pr.payload[2] <= 100
      ) {
        batteryPartner = pr.payload[2];
      }
    } catch {
      // Optional
    }
  }

  return {
    chipName,
    chipNameSource,
    chipFamily,
    protocol,
    agentSide,
    peer,
    batteryAgent,
    batteryPartner,
  };
}

/** `libfota1562` treats status 0, -48 (0xD0), and -47 (0xD1) as success on erase/write/commit. */
function is1562OkStatus(status: number): boolean {
  return status === 0 || status === 0xd0 || status === 0xd1;
}

function build1562PageProgramFrame(
  storageType: number,
  addr: number,
  data: Uint8Array,
): Uint8Array {
  const payload = new Uint8Array(2 + 261);
  const dv = new DataView(payload.buffer);
  payload[0] = storageType & 0xff;
  payload[1] = 1; // libfota1562 FotaStage_12_WriteFlash writes 1 page per packet
  payload[2] = crc8Airoha(data);
  dv.setUint32(3, addr >>> 0, true);
  payload.set(data, 7);
  return buildRaceFrame(RACE_CMD.STORAGE_PAGE_PROGRAM, payload);
}

interface Partition1562Info {
  recipient: number;
  partitionId: number;
  storageType: number;
  startAddr: number;
  length: number;
}

/** Texts that an owner of a headset reads in other words, e.g. without a charging case. */
type OnBothSides =
  | "flash.needBoth"
  | "flash.swapped"
  | "flash.unsure"
  | "flash.sideUnknown"
  | "flash.sideChanged"
  | `flash.commit.${"oneOnly" | "oneUnknown" | "notPassedOn" | "refusedOne" | "refusedOneBattery" | "stuck"}`;

function parse1562PartitionResp(
  payload: Uint8Array,
  name: EarbudName,
  /** What the owner reads instead of `name`. */
  shown: FlashTarget,
  all: "both" | "headset",
): Partition1562Info {
  // RespQueryPartitionInfo.extractRespPartitionInfo:
  // packet[6]=status, packet[7]=count, packet[8]=recipient, packet[9]=partId,
  // packet[10]=storageType, packet[11..14]=addr LE, packet[15..18]=len LE
  // (payload starts at packet[6])
  if (payload.length < 13) {
    throw new FlashError(
      `flash.badReply.${all}`,
      {},
      `${name} earbud, query FOTA partition: ${payload.length} bytes`,
    );
  }
  const status = payload[0];
  if (status !== 0) {
    throw refusedStep(shown, `Query FOTA partition, ${name} earbud`, status);
  }
  const count = payload[1];
  if (count < 1) {
    throw new FlashError(`flash.badReply.${all}`, {}, `${name} earbud: no FOTA partitions`);
  }
  const dv = new DataView(
    payload.buffer,
    payload.byteOffset,
    payload.byteLength,
  );
  return {
    recipient: payload[2],
    partitionId: payload[3],
    storageType: payload[4],
    startAddr: dv.getUint32(5, true),
    length: dv.getUint32(9, true),
  };
}

/**
 * A duplicated download can have two different file names. Compare the
 * payloads themselves. Tagged builds must agree down to the build suffix
 * and name opposite sides. Stock images can both say "version_string".
 */
export function requireCupPair(
  a: Pick<FotaPackageInfo, "version" | "computedSha256">,
  b: Pick<FotaPackageInfo, "version" | "computedSha256">,
): void {
  const split = (version: string | null) =>
    /^(.*?)[_. -](LEFT|RIGHT|L|R)$/i.exec(version?.trim() ?? "");
  const first = split(a.version);
  const second = split(b.version);
  const match = first && second
    ? first[1] === second[1] && first[2][0].toUpperCase() !== second[2][0].toUpperCase()
    : !first && !second && a.version === b.version;
  if (!match || a.computedSha256 === b.computedSha256) {
    throw new FlashError("flash.file.notAPair");
  }
}

/**
 * TigerBuilder (FlyCC) entry point for a two-bud AB156x flash. `flashHr1562TwsFota` is the
 * raw transfer and has no model or battery gate of its own, so FlyCC callers go through
 * here: both images must match the connected project (an unknown device project is a
 * refusal) and every battery level must be known and high enough before anything is sent.
 */
export async function flashYfy1562TwsFota(
  race: RaceClient,
  agentData: Uint8Array,
  partnerData: Uint8Array,
  peer: PeerDestination,
  batteries: Array<{ label: string; value: number | null }>,
  options: FlashOptions & {
    agentLabel?: string;
    partnerLabel?: string;
    agentSide?: "left" | "right" | null;
    /** The two are the cups of one headset. */
    headset?: boolean;
  },
): ReturnType<typeof flashHr1562TwsFota> {
  const agentPkg = await parseFotaPackage(agentData);
  const partnerPkg =
    partnerData === agentData ? agentPkg : await parseFotaPackage(partnerData);
  const agentMatch = requireProjectMatch(agentPkg, options);
  const partnerMatch = requireProjectMatch(partnerPkg, options);
  if (isDualCupProject(agentMatch.pkgProject) || isDualCupProject(partnerMatch.pkgProject)) {
    requireCupPair(agentPkg, partnerPkg);
  }
  requireBatteryLevels(batteries, options.minBatteryPercent ?? 20, options.headset ? "headset" : "both");
  return flashHr1562TwsFota(race, agentData, partnerData, peer, {
    signal: options.signal,
    onProgress: options.onProgress,
    agentLabel: options.agentLabel,
    partnerLabel: options.partnerLabel,
    agentSide: options.agentSide,
    headset: options.headset,
  });
}

/** The other bud stopped answering, as opposed to answering with an error. */
class PartnerLostError extends FlashError {}

/** How long to wait for the other bud to come back, and how often to ask. */
const PARTNER_WAIT_MS = 120_000;
const PARTNER_POLL_MS = 4000;
const PARTNER_SETTLE_MS = 1500;

/**
 * Dual-Bud AB1562 (`libfota1562`) TWS FOTA matching BullSuper's `Airoha1562FotaMgr.startUpdateDualFotaPartition()`.
 *
 * Uses plain `0x05` RACE frames (`cmd.getRaw()`):
 *   1. Agent: QueryPartition (`0x1C00 [1, 0xFF, 0]`) -> FotaStart (`0x1C08 [1, 0xFF]`) ->
 *      StartTransaction (`0x1C0A [1, rcpt]`) -> Unlock (`0x0430 [1, rcpt, st, 0]`) ->
 *      Erase 4 KB sectors (`0x0404 [1, rcpt, st, addr, 4096]`) ->
 *      Write 256 B pages (`0x0402 [st, 1, crc8, addr, data]`) ->
 *      IntegrityCheck (`0x1C01 [1, rcpt, st]`) -> WriteState `0x0311` (`0x1C06 [1, rcpt, 0x11, 0x03]`)
 *   2. Partner: exact same sequence wrapped in `0x0D01` (`RACE_RELAY_PASS_TO_DST`) to AWS peer.
 *   3. DualCommit (`FotaStageDualCommit`): `0x1C02 [1, rcpt]` to Partner FIRST via relay,
 *      then Agent SECOND direct, and wait for earbuds to reboot.
 */
export async function flashHr1562TwsFota(
  race: RaceClient,
  agentData: Uint8Array,
  partnerData: Uint8Array,
  peer: PeerDestination,
  options: {
    signal?: AbortSignal;
    onProgress: (p: FotaProgress) => void;
    /** Names each earbud's record of an interrupted copy (`fotaResume.ts`). Never shown. */
    agentLabel?: string;
    partnerLabel?: string;
    /** The side `agentData` was picked for, when left and right get different files. */
    agentSide?: "left" | "right" | null;
    /** The two are the cups of one headset. Only changes what the owner reads. */
    headset?: boolean;
  },
): Promise<{
  agentPkg: FotaPackageInfo;
  partnerPkg: FotaPackageInfo;
  commit: () => Promise<InstallResult>;
}> {
  const {
    signal,
    onProgress,
    agentLabel = "first bud",
    partnerLabel = "second bud",
  } = options;
  const [connectedBud, otherBud] = earbudNames(options.agentSide);
  /** What the owner reads. It never names a side of a headset, so the detail of the error does. */
  const shownAs = <T extends EarbudName>(name: T) => (options.headset ? "headset" : name);
  const all = options.headset ? "headset" : "both";
  const stop = (key: OnBothSides, detail?: string) =>
    new FlashError(options.headset ? `${key}.headset` : key, {}, detail);

  const checkAbort = () => {
    if (signal?.aborted) {
      throw new FlashError("flash.cancelled");
    }
  };

  onProgress({
    stage: "preflight",
    percent: 1,
    ...say("flash.checkingFile"),
  });
  const agentPkg = await parseFotaPackage(agentData);
  const partnerPkg =
    partnerData === agentData ? agentPkg : await parseFotaPackage(partnerData);
  if (!agentPkg.sha256Valid || !partnerPkg.sha256Valid) {
    throw new FlashError("flash.file.damaged", {}, "SHA-256 mismatch");
  }

  // Match AB157x FOTA backoff so slow Windows RFCOMM links recover without spurious failure.
  const RETRY_WAITS_MS = [600, 2000, 5000, 9000];

  // Confirm the partner link is live before touching agent flash (prevents wasting 5–7 min
  // flashing one bud when the partner relay already dropped before start).
  let activePeer: PeerDestination = peer;
  const freshPeer = await waitForPeerDestination(race, {
    signal,
    attempts: 4,
    timeoutMs: 1500,
    delayMs: 500,
  });
  if (freshPeer) {
    activePeer = freshPeer;
  } else if (!race.transport.connected) {
    throw new FlashError("flash.linkDropped");
  }
  const partnerListed = freshPeer !== null;

  const refreshPartnerPeer = async (): Promise<boolean> => {
    const refreshed = await waitForPeerDestination(race, {
      signal,
      attempts: 3,
      timeoutMs: 1500,
      delayMs: 500,
    });
    if (refreshed) {
      activePeer = refreshed;
      return true;
    }
    return false;
  };

  const sendBudCmd = async (
    isPartner: boolean,
    label: string,
    cmd: number,
    payload: Uint8Array,
    expectedType: number,
    timeoutMs: number,
    matchInner?: (f: RaceFrame) => boolean,
  ): Promise<RaceFrame> => {
    checkAbort();
    if (!race.transport.connected) {
      throw new FlashError("flash.linkDropped");
    }
    const inner = buildRaceFrame(cmd, payload);
    const maxAttempts = isPartner ? 3 : 1;
    let lastErr: unknown;
    for (let attempt = 0; attempt < maxAttempts; attempt++) {
      checkAbort();
      if (!race.transport.connected) {
        throw new FlashError("flash.linkDropped");
      }
      try {
        if (isPartner) {
          return await race.relayRaceFrame(
            inner,
            activePeer,
            cmd,
            expectedType,
            timeoutMs,
            matchInner,
          );
        }
        return await race.request(
          inner,
          (f) =>
            f.cmd === cmd &&
            f.type === expectedType &&
            (matchInner ? matchInner(f) : true),
          timeoutMs,
        );
      } catch (e) {
        lastErr = e;
        if (signal?.aborted) throw e;
        if (!race.transport.connected) {
          throw new FlashError("flash.linkDropped");
        }
        if (isPartner && e instanceof PartnerRelayRejectedError && attempt + 1 < maxAttempts) {
          await refreshPartnerPeer();
          continue;
        }
        break;
      }
    }
    if (!isPartner) throw noAnswer(race.transport, shownAs(connectedBud), label, lastErr);
    throw new PartnerLostError(
      `flash.noAnswer.${shownAs(otherBud)}`,
      {},
      `${label}: ${whyOf(lastErr)}`,
    );
  };

  /**
   * The buds can swap roles while the link stays up. Every step here goes to "the connected
   * bud" or "the other bud", so after a swap the file, its check and the commit would land on
   * different buds. The same question Airoha's own updater asks before it commits.
   */
  const swapped = () => stop("flash.swapped");
  const unsure = () => stop("flash.unsure");
  const leftAndRight = agentData !== partnerData;
  const readSide = async () => {
    const answer = await race.readAudioChannel(1500).catch(() => null);
    checkAbort();
    if (!race.transport.connected) throw new FlashError("flash.linkDropped");
    return answer;
  };
  // With a left and a right file, one lost answer must not make the second-best source
  // (NVKEY 0xF2B5) the one everything is compared with.
  let firstSide = await readSide();
  if (leftAndRight) {
    for (let again = 0; firstSide?.source !== "0x0CD4" && again < 2; again++) {
      firstSide = (await readSide()) ?? firstSide;
    }
    if (!firstSide) {
      throw stop("flash.sideUnknown");
    }
    if (options.agentSide && firstSide.side !== options.agentSide) {
      throw stop("flash.sideChanged");
    }
  }
  let partnerWasLost = false;
  /** Set once a bud's first page is written: does it still hold that page of its file? */
  const holdsFile: { [bud in "agent" | "partner"]?: () => Promise<boolean | null> } = {};
  /** What confirmed that the connected bud is the side it should be, or `null`. Throws if it isn't. */
  const sideFits = async (): Promise<"0x0CD4" | "0xF2B5" | null> => {
    if (!firstSide) return null;
    // A lost answer is asked for again where the answer decides whether to go on.
    const tries = leftAndRight || partnerWasLost ? 3 : 1;
    for (let i = 0; i < tries; i++) {
      const now = await readSide();
      if (!now) continue;
      if (now.source === firstSide.source) {
        if (now.side !== firstSide.side) throw swapped();
        return now.source;
      }
      if (leftAndRight && now.source === "0x0CD4") {
        if (now.side !== firstSide.side) throw unsure();
        return now.source;
      }
    }
    return null;
  };
  /**
   * Throws when the buds swapped. Otherwise `true` when the connected bud is certainly still
   * the same one, and `false` when it can't tell.
   */
  const requireSameBud = async (): Promise<boolean> => {
    const fits = await sideFits();
    if (fits === "0x0CD4") return true;
    // 0xF2B5 is a stored setting, which can be the same on both buds. Look at the flash too.
    const agentHolds = (await holdsFile.agent?.()) ?? null;
    const partnerHolds = (await holdsFile.partner?.()) ?? null;
    if (agentHolds === false || partnerHolds === false) throw swapped();
    // A bud that was away can come back as the connected one: no answer is not enough then.
    if (partnerWasLost && !fits && !agentHolds) throw unsure();
    return fits !== null || (leftAndRight && agentHolds === true);
  };
  /** Never write a left file to a bud that may be the right one. */
  const requireRightSide = async (): Promise<void> => {
    if (leftAndRight && !(await requireSameBud())) throw unsure();
  };

  /**
   * Ask the other bud something read-only. Being listed is not enough: in AR-M9V9CK the
   * connected bud still listed its partner while refusing to pass anything on to it.
   */
  const partnerAnswers = async (): Promise<boolean> => {
    await refreshPartnerPeer();
    checkAbort();
    try {
      await race.relayRaceFrame(
        buildRaceFrame(RACE_CMD.FOTA_PARTITION_INFO, new Uint8Array([0x01, 0xff, 0x00])),
        activePeer,
        RACE_CMD.FOTA_PARTITION_INFO,
        RACE_TYPE_INDICATION,
        3000,
      );
      return true;
    } catch {
      checkAbort();
      if (!race.transport.connected) throw new FlashError("flash.linkDropped");
      return false;
    }
  };

  /** The other bud went to sleep or out of range: give the user two minutes to get it back. */
  const waitForPartner = async (): Promise<void> => {
    const deadline = Date.now() + PARTNER_WAIT_MS;
    while (Date.now() < deadline) {
      // Two answers in a row: a bud at the edge of range answers once and is gone again.
      if (await partnerAnswers()) {
        await new Promise((r) => setTimeout(r, PARTNER_SETTLE_MS));
        if (await partnerAnswers()) return;
      }
      onProgress({
        stage: "query-partition",
        percent: 50,
        bud: 2,
        ...say(`flash.away.${shownAs(otherBud)}`),
      });
      await new Promise((r) => setTimeout(r, PARTNER_POLL_MS));
      checkAbort();
      if (!race.transport.connected) throw new FlashError("flash.linkDropped");
    }
    throw new FlashError(`flash.gone.${shownAs(otherBud)}`, {}, `${otherBud} earbud`);
  };

  if (!partnerListed && !(await partnerAnswers())) {
    throw stop("flash.needBoth");
  }

  const flashSingleSide = async (
    isPartner: boolean,
    data: Uint8Array,
    unit: string,
    basePct: number,
    spanPct: number,
    allowResume = true,
  ): Promise<Partition1562Info> => {
    const name = isPartner ? otherBud : connectedBud;
    const shown = shownAs(name);
    const report = (p: Omit<FotaProgress, "bud">) =>
      onProgress({ ...p, bud: isPartner ? 2 : 1 });
    report({
      stage: "query-partition",
      percent: basePct,
      ...sayWith("query partition", `flash.prepare.${shown}`),
    });
    const partResp = await sendBudCmd(
      isPartner,
      `Query partition, ${name} earbud`,
      RACE_CMD.FOTA_PARTITION_INFO,
      new Uint8Array([0x01, 0xff, 0x00]),
      RACE_TYPE_INDICATION,
      5000,
    );
    const part = parse1562PartitionResp(partResp.payload, name, shown, all);
    if (part.storageType !== 1 && part.startAddr === 0) {
      throw new FlashError(`flash.badReply.${all}`, {}, `${name} earbud: empty FOTA partition`);
    }
    const eraseLen = Math.ceil(data.length / SECTOR) * SECTOR;
    if (part.length > 0 && eraseLen > part.length) {
      throw new FlashError(
        `flash.file.tooBig.${all}`,
        {},
        `${name} earbud: ${data.length} of ${part.length} bytes`,
      );
    }

    // What did an interrupted attempt already leave on this bud? (read-only)
    const sectors = eraseLen / SECTOR;
    const pages = buildStagedPages(data, part.startAddr);
    const readPage = stagedPageReader(race, {
      storageType: part.storageType,
      signal,
      peer: isPartner ? () => activePeer : undefined,
      refreshPeer: isPartner ? refreshPartnerPeer : undefined,
    });
    const who = isPartner ? "partner" : "agent";
    const holdsFirstPage = async () => {
      const got = await readPage(pages[0].addr);
      return got && pages[0].data.every((b, i) => got[i] === b);
    };
    let staged =
      allowResume && mayResume(data, unit) ? await countStagedPages(pages, readPage) : 0;

    report({
      stage: "start-transaction",
      percent: basePct + 1,
      ...sayWith("AB1562, enter update mode", `flash.prepare.${shown}`),
    });
    const startResp = await sendBudCmd(
      isPartner,
      `Start FOTA, ${name} earbud`,
      RACE_CMD.FOTA_START,
      new Uint8Array([0x01, 0xff]),
      RACE_TYPE_INDICATION,
      5000,
    );
    if (startResp.payload.length > 0 && !is1562OkStatus(startResp.payload[0])) {
      throw refusedStep(shown, `Start FOTA, ${name} earbud`, startResp.payload[0]);
    }

    const txResp = await sendBudCmd(
      isPartner,
      `Start transaction, ${name} earbud`,
      RACE_CMD.FOTA_START_TRANSACTION,
      new Uint8Array([0x01, part.recipient]),
      RACE_TYPE_INDICATION,
      5000,
    );
    if (txResp.payload.length > 0 && !is1562OkStatus(txResp.payload[0])) {
      throw refusedStep(shown, `Start transaction, ${name} earbud`, txResp.payload[0]);
    }

    // Unlock flash partition (0x0430: [count=1, recipient, storageType, 0=unlock])
    const unlockResp = await sendBudCmd(
      isPartner,
      `Unlock flash, ${name} earbud`,
      RACE_CMD.STORAGE_LOCK_UNLOCK,
      new Uint8Array([0x01, part.recipient, part.storageType, 0x00]),
      RACE_TYPE_INDICATION,
      5000,
    );
    if (
      unlockResp.payload.length > 0 &&
      !is1562OkStatus(unlockResp.payload[0])
    ) {
      throw refusedStep(shown, `Unlock flash, ${name} earbud`, unlockResp.payload[0]);
    }

    // Starting a transaction must not have cleared the staged pages: look again first.
    if (
      staged > 0 &&
      (await countStagedPages([pages[0], pages[staged - 1]], readPage)) !== 2
    ) {
      staged = 0;
    }
    let plan = planResume(pages, part.startAddr, sectors, staged);
    if (!mayContinueFrom(data, unit, plan.firstPage)) {
      plan = planResume(pages, part.startAddr, sectors, 0);
    }
    const resumed = plan.firstPage > 0;
    if (resumed) {
      report({
        stage: "start-transaction",
        percent: basePct + 1,
        ...say(`flash.resume.${shown}`, { percent: plan.keptPercent }),
      });
    }

    const eraseSpan = Math.round(spanPct * 0.2);
    const writeStartPct = basePct + 2 + eraseSpan;
    const writeSpan = Math.max(1, spanPct - eraseSpan - 5);
    let finishing = false;
    const reportRange: typeof report = (p) => {
      if (!finishing) report(p);
    };
    const writeRange = async (
      sectorFrom: number,
      sectorTo: number,
      pageFrom: number,
      pageTo: number,
    ): Promise<void> => {
      await requireRightSide();
      if (pageFrom === 0) delete holdsFile[who];
      // Erase 4 KB sectors (0x0404: [count=1, recipient, storageType, addr LE32, len LE32])
      for (let s = sectorFrom; s < sectorTo; s++) {
        const addr = part.startAddr + s * SECTOR;
        const erasePayload = new Uint8Array(11);
        const edv = new DataView(erasePayload.buffer);
        erasePayload[0] = 0x01;
        erasePayload[1] = part.recipient;
        erasePayload[2] = part.storageType;
        edv.setUint32(3, addr >>> 0, true);
        edv.setUint32(7, SECTOR, true);

        let lastErr = "";
        let ok = false;
        let unanswered = false;
        for (let attempt = 0; attempt <= RETRY_WAITS_MS.length; attempt++) {
          if (attempt > 0) {
            if (!race.transport.connected) {
              throw new FlashError("flash.linkDropped");
            }
            reportRange({
              stage: "erase",
              percent: basePct + 2 + Math.round((s / Math.max(1, sectors)) * eraseSpan),
              ...sayWith(`sector ${s + 1}/${sectors}, ${lastErr}`, `flash.busy.${shown}`, {
                attempt,
                attempts: RETRY_WAITS_MS.length,
              }),
            });
            await new Promise((r) => setTimeout(r, RETRY_WAITS_MS[attempt - 1]));
          }
          try {
            const resp = await sendBudCmd(
              isPartner,
              `Erase ${hexAddress(addr)}, ${name} earbud`,
              RACE_CMD.STORAGE_PARTITION_ERASE,
              erasePayload,
              RACE_TYPE_INDICATION,
              8000,
              (f) => {
                if (f.payload.length < 8) return true;
                const rdv = new DataView(
                  f.payload.buffer,
                  f.payload.byteOffset,
                  f.payload.byteLength,
                );
                return rdv.getUint32(4, true) === addr >>> 0;
              },
            );
            if (resp.payload.length === 0 || is1562OkStatus(resp.payload[0])) {
              ok = true;
              break;
            }
            lastErr = hexStatus(resp.payload[0]);
            unanswered = false;
          } catch (e) {
            if (signal?.aborted) throw e;
            if (!race.transport.connected) {
              throw new FlashError("flash.linkDropped");
            }
            unanswered = true;
            lastErr = whyOf(e);
          }
        }
        if (!ok) {
          checkAbort();
          if (!race.transport.connected) throw new FlashError("flash.linkDropped");
          throw new (isPartner && unanswered ? PartnerLostError : FlashError)(
            `flash.${unanswered ? "noAnswer" : "refused"}.${shown}`,
            {},
            `Erase sector ${hexAddress(addr)}, ${name} earbud, failed: ${lastErr}`,
          );
        }
        if (s % 8 === 0 || s + 1 === sectors) {
          reportRange({
            stage: "erase",
            percent:
              basePct + 2 + Math.round(((s + 1) / sectors) * eraseSpan),
            ...say(`flash.clear.${shown}`, { done: s + 1, total: sectors }),
          });
        }
      }

      await requireRightSide();
      // Write 256-byte pages (`0x0402`), 1 page per packet (matches `libfota1562`)
      for (let i = pageFrom; i < pageTo; i++) {
        const pg = pages[i];
        const frame = build1562PageProgramFrame(
          part.storageType,
          pg.addr,
          pg.data,
        );
        let lastErr = "";
        let ok = false;
        let unanswered = false;
        for (let attempt = 0; attempt <= RETRY_WAITS_MS.length; attempt++) {
          if (attempt > 0) {
            if (!race.transport.connected) {
              throw new FlashError("flash.linkDropped");
            }
            reportRange({
              stage: "program",
              percent:
                writeStartPct + Math.round((i / Math.max(1, pages.length)) * writeSpan),
              ...sayWith(`page ${i + 1}/${pages.length}, ${lastErr}`, `flash.busy.${shown}`, {
                attempt,
                attempts: RETRY_WAITS_MS.length,
              }),
              pagesWritten: i,
              pagesTotal: pages.length,
            });
            await new Promise((r) => setTimeout(r, RETRY_WAITS_MS[attempt - 1]));
          }
          checkAbort();
          if (!race.transport.connected) {
            throw new FlashError("flash.linkDropped");
          }
          try {
            const resp = isPartner
              ? await race.relayRaceFrame(
                  frame,
                  activePeer,
                  RACE_CMD.STORAGE_PAGE_PROGRAM,
                  RACE_TYPE_RESPONSE,
                  9000,
                  (f) => {
                    if (f.payload.length < 7) return true;
                    const rdv = new DataView(
                      f.payload.buffer,
                      f.payload.byteOffset,
                      f.payload.byteLength,
                    );
                    return rdv.getUint32(3, true) === pg.addr >>> 0;
                  },
                )
              : await race.request(
                  frame,
                  (f) => {
                    if (
                      f.cmd !== RACE_CMD.STORAGE_PAGE_PROGRAM ||
                      f.type !== RACE_TYPE_RESPONSE
                    ) {
                      return false;
                    }
                    if (f.payload.length < 7) return true;
                    const rdv = new DataView(
                      f.payload.buffer,
                      f.payload.byteOffset,
                      f.payload.byteLength,
                    );
                    return rdv.getUint32(3, true) === pg.addr >>> 0;
                  },
                  7000,
                );
            const count = resp.payload.length >= 3 ? resp.payload[2] : 1;
            if (
              (resp.payload.length === 0 || is1562OkStatus(resp.payload[0])) &&
              count > 0
            ) {
              ok = true;
              break;
            }
            lastErr = count === 0 ? "write queue full" : hexStatus(resp.payload[0]);
            unanswered = false;
          } catch (e) {
            if (signal?.aborted) throw e;
            if (!race.transport.connected) {
              throw new FlashError("flash.linkDropped");
            }
            unanswered = true;
            if (isPartner && e instanceof PartnerRelayRejectedError) {
              await refreshPartnerPeer();
            }
            lastErr = whyOf(e);
          }
        }
        if (!ok) {
          checkAbort();
          if (!race.transport.connected) throw new FlashError("flash.linkDropped");
          throw new (isPartner && unanswered ? PartnerLostError : FlashError)(
            `flash.${unanswered ? "noAnswer" : "refused"}.${shown}`,
            {},
            `Write page ${hexAddress(pg.addr)}, ${name} earbud, failed: ${lastErr}`,
          );
        }
        // Only of use on firmware that reads back what was just written.
        if (i === 0 && (await holdsFirstPage())) holdsFile[who] = holdsFirstPage;
        if (i % 16 === 0 || i + 1 === pages.length) {
          reportRange({
            stage: "program",
            percent:
              writeStartPct + Math.round(((i + 1) / Math.max(1, pages.length)) * writeSpan),
            ...say(`flash.write.${shown}`, { done: i + 1, total: pages.length }),
            pagesWritten: i + 1,
            pagesTotal: pages.length,
          });
        }
      }
    };
    await writeRange(plan.firstSector, sectors, plan.firstPage, pages.length);
    if (resumed) {
      // The first sector holds the SHA-256 of everything after it. Writing it again, last,
      // makes the bud's own check below prove that this exact file is on this exact bud, no
      // matter which bud answered the reads above. The last sector alone can't prove that:
      // the S65 left and right packages end in the same 4 KB.
      const inFirstSector = pages.filter((p) => p.addr < part.startAddr + SECTOR).length;
      report({
        stage: "program",
        percent: basePct + spanPct - 3,
        ...sayWith("first sector again, last", `flash.write.${shown}`, {
          done: pages.length,
          total: pages.length,
        }),
      });
      finishing = true;
      await writeRange(0, 1, 0, inFirstSector);
    }

    // Integrity check (`0x1C01`: [count=1, recipient, storageType])
    report({
      stage: "integrity-check",
      percent: basePct + spanPct - 2,
      ...say(`flash.verify.${shown}`),
    });
    await requireSameBud();
    const checkResp = await sendBudCmd(
      isPartner,
      `Integrity check, ${name} earbud`,
      RACE_CMD.FOTA_INTEGRITY_CHECK,
      new Uint8Array([0x01, part.recipient, part.storageType]),
      RACE_TYPE_INDICATION,
      30000,
    );
    if (checkResp.payload.length === 0 || checkResp.payload[0] !== 0) {
      if (resumed) {
        rejectStagedCopy(data, unit);
        // A swap can be why the check failed.
        await requireSameBud();
        report({
          stage: "start-transaction",
          percent: basePct,
          ...say(`flash.again.${shown}`),
        });
        return flashSingleSide(isPartner, data, unit, basePct, spanPct, false);
      }
      throw new FlashError(
        `flash.checkFailed.${shown}`,
        {},
        `integrity check, ${name} earbud: ${hexStatus(checkResp.payload[0])}`,
      );
    }

    // An older complete package on the other bud passes the check too, if the buds swapped.
    await requireSameBud();
    acceptStagedCopy(data, unit);

    // Write state `0x0311` (`785`, integrity verified — `0x1C06`: [count=1, recipient, 0x11, 0x03])
    const stateResp = await sendBudCmd(
      isPartner,
      `Write ready state, ${name} earbud`,
      RACE_CMD.FOTA_WRITE_STATE,
      new Uint8Array([0x01, part.recipient, 0x11, 0x03]),
      RACE_TYPE_INDICATION,
      5000,
    );
    if (stateResp.payload.length > 0 && !is1562OkStatus(stateResp.payload[0])) {
      throw refusedStep(shown, `Write ready state, ${name} earbud`, stateResp.payload[0]);
    }

    // Firmware may keep the ready state in the first page. The page says nothing after that.
    if (await holdsFirstPage()) holdsFile[who] = holdsFirstPage;
    else delete holdsFile[who];

    return part;
  };

  // Flash Agent (2% -> 49%), refresh 0x0D00 peer ID, then Partner over 0x0D01 relay (50% -> 97%)
  const agentPart = await flashSingleSide(false, agentData, agentLabel, 2, 47);
  await refreshPartnerPeer();
  checkAbort();
  await requireSameBud();
  // The other bud can drop off while the first one is written, which takes minutes. Wait for
  // it and carry on from what it already has.
  const flashPartner = async (returnsLeft: number): Promise<Partition1562Info> => {
    try {
      return await flashSingleSide(true, partnerData, partnerLabel, 50, 47);
    } catch (e) {
      if (!(e instanceof PartnerLostError) || returnsLeft === 0) throw e;
      if (signal?.aborted || !race.transport.connected) throw e;
      // Without either way to recognise the connected bud afterwards, waiting is no use.
      if (!firstSide && !holdsFile.agent) throw e;
      partnerWasLost = true;
      await waitForPartner();
      await requireSameBud();
      return flashPartner(returnsLeft - 1);
    }
  };
  const partnerPart = await flashPartner(2);
  checkAbort();

  onProgress({
    stage: "ready-to-commit",
    percent: 98,
    ...say(`flash.ready.${all}`),
  });

  /** Last look before anything is installed. */
  const requireBothReady = async (): Promise<void> => {
    checkAbort();
    const sure = await requireSameBud();
    if (sure && !partnerWasLost) return;
    // Roles may have moved, even there and back: let both buds check their copy again.
    for (const [isPartner, part, name] of [
      [false, agentPart, connectedBud],
      [true, partnerPart, otherBud],
    ] as const) {
      const status = await sendBudCmd(
        isPartner,
        `Last check before installing, ${name} earbud`,
        RACE_CMD.FOTA_INTEGRITY_CHECK,
        new Uint8Array([0x01, part.recipient, part.storageType]),
        RACE_TYPE_INDICATION,
        30000,
      ).then(
        (r) => r.payload[0],
        async (e) => {
          checkAbort();
          // It passed once. That still counts if nothing went missing since.
          const missing = partnerWasLost || !race.transport.connected;
          if (!missing && (!isPartner || (await partnerAnswers()))) return 0;
          throw noAnswer(
            race.transport,
            shownAs(name),
            `last check before installing, ${name} earbud`,
            e,
          );
        },
      );
      if (status !== 0) {
        throw new FlashError(
          `flash.checkFailed.${shownAs(name)}`,
          {},
          `last check before installing, ${name} earbud: ${hexStatus(status)}`,
        );
      }
      checkAbort();
    }
  };

  const commit = async () => {
    try {
      await requireBothReady();
    } catch (e) {
      // A dead link gets its own message below, which says that nothing was sent.
      if (race.transport.connected) throw e;
    }
    onProgress({
      stage: "committing",
      percent: 99,
      ...say(`flash.installing.${all}`),
    });
    const COMMIT_WAIT_MS = 10 * 60_000;
    const outcome = await new Promise<InstallResult | FlashError>(
      (resolve) => {
        let settled = false;
        // A dropped link only means "rebooted into the new firmware" once both commit
        // commands have left. Before that it is a failure, and which commands went out
        // decides what state the pair is in.
        let partnerCommit: "pending" | "writing" | "sent" = "pending";
        let agentCommit: "pending" | "writing" | "sent" = "pending";
        // Which earbuds answered that they accept it.
        let partnerAccepted = false;
        let agentAccepted = false;
        const done = (v: InstallResult | FlashError) => {
          if (settled) return;
          settled = true;
          clearTimeout(timer);
          unsubFrame();
          unsubDisc();
          resolve(v);
        };
        /** For the log. */
        const sentSoFar = () =>
          `${otherBud} earbud: ${partnerCommit}, ${connectedBud} earbud: ${agentCommit}`;
        const commitInterrupted = (cause?: unknown): FlashError => {
          const detail = cause ? `${sentSoFar()}; ${whyOf(cause)}` : sentSoFar();
          if (agentCommit === "writing") return new FlashError("flash.commit.unknown", {}, detail);
          if (partnerCommit === "writing") {
            return stop("flash.commit.oneUnknown", detail);
          }
          if (partnerCommit === "sent") return stop("flash.commit.oneOnly", detail);
          return new FlashError("flash.commit.notSent", {}, detail);
        };
        // At the deadline, say what was actually sent, and never that it was accepted.
        const commitTimedOut = (): FlashError =>
          agentCommit === "sent"
            ? new FlashError(`flash.commit.noRestartUnconfirmed.${all}`, {}, sentSoFar())
            : stop("flash.commit.stuck", sentSoFar());
        const timer = setTimeout(() => done(commitTimedOut()), COMMIT_WAIT_MS);
        const unsubDisc = race.transport.onDisconnect(() =>
          done(
            agentCommit === "sent"
              ? { outcome: partnerAccepted && agentAccepted ? "acknowledged" : "link-closed" }
              : commitInterrupted(),
          ),
        );
        const commitRejected = (status: number): FlashError => {
          const detail = `${sentSoFar()}; ${hexStatus(status)}`;
          const batteryLow = status === 21;
          // The other earbud refused before the connected one was told: nothing was installed.
          if (agentCommit === "pending") {
            return new FlashError(`flash.commit.${batteryLow ? "batteryLow" : "refused"}.${all}`, {}, detail);
          }
          return stop(batteryLow ? "flash.commit.refusedOneBattery" : "flash.commit.refusedOne", detail);
        };
        const unsubFrame = race.onFrame((f) => {
          // The connected bud answers its own commit directly.
          if (f.cmd === RACE_CMD.FOTA_COMMIT) {
            if (f.payload.length > 0 && !is1562OkStatus(f.payload[0])) {
              done(commitRejected(f.payload[0]));
            } else if (f.payload.length > 0 && f.type === RACE_TYPE_RESPONSE) {
              agentAccepted = true;
            }
            return;
          }
          if (f.cmd !== RACE_CMD.RELAY_PASS_TO_DST) return;
          const p = f.payload;
          // The partner's answer arrives wrapped: [peerType, peerId, 05 5B len(2) cmd(2) status…].
          if (
            f.type === RACE_TYPE_INDICATION &&
            p.length >= 9 &&
            (p[6] | (p[7] << 8)) === RACE_CMD.FOTA_COMMIT
          ) {
            if (is1562OkStatus(p[8])) partnerAccepted = true;
            else done(commitRejected(p[8]));
            return;
          }
          // The connected bud refused to forward the partner's commit at all.
          if (
            f.type === RACE_TYPE_RESPONSE &&
            p.length === 1 &&
            p[0] !== 0 &&
            partnerCommit !== "pending" &&
            agentCommit === "pending"
          ) {
            done(
              stop("flash.commit.notPassedOn", `relay ${hexStatus(p[0])}`),
            );
          }
        });

        // BullSuper `FotaStageDualCommit`: Partner commit via relay FIRST, then Agent commit!
        const partnerCommitInner = buildRaceFrame(
          RACE_CMD.FOTA_COMMIT,
          new Uint8Array([0x01, partnerPart.recipient]),
        );
        const partnerCommitOuter = buildRelayFrame(partnerCommitInner, activePeer);
        const agentCommitFrame = buildRaceFrame(
          RACE_CMD.FOTA_COMMIT,
          new Uint8Array([0x01, agentPart.recipient]),
        );
        const requireLink = () => {
          if (!race.transport.connected) throw new FlashError("flash.linkDropped");
        };
        void (async () => {
          requireLink();
          partnerCommit = "writing";
          await race.sendRaw(partnerCommitOuter);
          partnerCommit = "sent";
          await new Promise((r) => setTimeout(r, 150));
          // The partner rejected its commit, or the link dropped: do not commit the
          // connected bud on its own.
          if (settled) return;
          requireLink();
          agentCommit = "writing";
          await race.sendRaw(agentCommitFrame);
          agentCommit = "sent";
        })().catch((e) => done(commitInterrupted(e)));
      },
    );
    if (outcome instanceof FlashError) throw outcome;
    onProgress({
      stage: "complete",
      percent: 100,
      ...say(
        `flash.${outcome.outcome === "acknowledged" ? "done" : "doneUnconfirmed"}.${all}`,
      ),
    });
    return outcome;
  };

  return { agentPkg, partnerPkg, commit };
}

/**
 * Identifies one HR flash selection: the mode and the exact images in their assigned
 * order. The typed board confirmation and the risk acknowledgement are stored against
 * this key, so neither survives a switch between a single image and a pair, a changed
 * image, or left and right being swapped.
 */
export function hrConsentKey(
  mode: "dual" | "unified",
  headerSha256s: readonly string[],
): string {
  return `${mode}:${headerSha256s.map((sha) => sha.toLowerCase()).join(",")}`;
}

/**
 * The RACE probe's battery reading for one side, used when the HR session did not report
 * that side itself.
 *
 * The probe reads "connected bud" and "partner bud". Those map onto left and right only
 * when the probe knows which side the connected bud is. When it does not, a reading
 * cannot be pinned to a bud, so both sides take the lower of the two: otherwise the
 * partner's level stood in for both and a nearly empty connected bud passed the check.
 * One unread level leaves both unknown.
 */
export function hrProbeBatteryFor(
  side: "left" | "right",
  probe:
    | Pick<HrFotaProbe, "agentSide" | "batteryAgent" | "batteryPartner">
    | null
    | undefined,
): number | null {
  if (!probe) return null;
  const agent = probe.batteryAgent ?? null;
  const partner = probe.batteryPartner ?? null;
  if (probe.agentSide) return probe.agentSide === side ? agent : partner;
  if (agent === null || partner === null) return null;
  return Math.min(agent, partner);
}

/**
 * Unified HR (BullSuper) Dual-Bud TWS FOTA entrypoint.
 *
 * Automatically:
 *   1. Probes the RACE channel for silicon (`AB1562` vs `AB1568`/`AB157x`), Agent side (L/R),
 *      and AWS Partner relay destination.
 *   2. Enforces strict HR compatibility checks (blocks TB/FlyCC cross-flashes and chip mismatches).
 *   3. Maps Left `.bin` -> Left bud and Right `.bin` -> Right bud accurately regardless of
 *      which earbud is currently the Bluetooth Agent.
 *   4. Dispatches to `libfota1562` (`flashHr1562TwsFota`) or `libfota1568` (`flashTwsFota`).
 */
export async function flashHrTwsFota(
  race: RaceClient,
  input: HrFotaInput,
  batteryLeft: number | null,
  batteryRight: number | null,
  options: HrFotaOptions,
): Promise<{
  protocol: HrFotaProtocol;
  agentSide: "left" | "right" | null;
  commit: () => Promise<InstallResult>;
}> {
  const { onProgress, signal, minBatteryPercent = 20, hrChipModel } = options;

  onProgress({
    stage: "preflight",
    percent: 0,
    ...sayWith("probe RACE", "flash.prepare.both"),
  });
  const probe =
    options.probe ?? (await probeHrRaceChannel(race, hrChipModel));

  // Before any other check or write: an unconfirmed update method is never tried.
  if (!probe.protocol) {
    throw new FlashError(
      "flash.hr.notSupported",
      {},
      `chip: ${probe.chipName ?? hrChipModel ?? "unknown"}`,
    );
  }

  if (!probe.peer) {
    throw new FlashError("flash.needBoth");
  }

  const effBattL = batteryLeft ?? hrProbeBatteryFor("left", probe);
  const effBattR = batteryRight ?? hrProbeBatteryFor("right", probe);
  // Unknown is not a pass: same rule as the TigerBuilder flash card.
  requireBatteryLevels(
    [
      { label: "L", value: effBattL },
      { label: "R", value: effBattR },
    ],
    minBatteryPercent,
    "both",
  );

  const requireCompatible = (pkg: FotaPackageInfo) => {
    const compat = checkHrFotaCompatibility(pkg, hrChipModel, probe.chipName);
    if (!compat.ok) throw refusalError({ ...refusal("flash.hr.notFirmware"), ...compat });
  };
  const requireBoardCleared = (pkgs: FotaPackageInfo[]) => {
    const gate = options.boardGate;
    if (!gate) {
      throw new FlashError("flash.hr.needsConfirmation", {}, "no board check was supplied");
    }
    const verdict = assessHrBoard(pkgs, gate);
    if (verdict.status === "blocked") throw refusalError(verdict);
    if (!isHrBoardCleared(verdict, gate.confirmation)) {
      throw new FlashError(
        "flash.hr.needsConfirmation",
        {},
        verdict.status === "needs-confirmation" ? verdict.reason : undefined,
      );
    }
  };

  let agentData: Uint8Array;
  let partnerData: Uint8Array;
  let agentLabel = "first bud";
  let partnerLabel = "second bud";

  if (input.mode === "dual") {
    if (!probe.agentSide) {
      throw new FlashError("flash.sideUnknown", {}, "0x0CD4 / NVKEY 0xF2B5");
    }
    const leftPkg = await parseFotaPackage(input.leftData);
    const rightPkg = await parseFotaPackage(input.rightData);
    for (const pkg of [leftPkg, rightPkg]) requireCompatible(pkg);
    requireBoardCleared([leftPkg, rightPkg]);
    if (probe.agentSide === "right") {
      agentData = input.rightData;
      partnerData = input.leftData;
      agentLabel = "Right bud (Agent)";
      partnerLabel = "Left bud (Partner)";
    } else {
      agentData = input.leftData;
      partnerData = input.rightData;
      agentLabel = "Left bud (Agent)";
      partnerLabel = "Right bud (Partner)";
    }
  } else {
    const pkg = await parseFotaPackage(input.data);
    requireCompatible(pkg);
    requireBoardCleared([pkg]);
    agentData = input.data;
    partnerData = input.data;
    if (probe.agentSide === "right") {
      agentLabel = "Right bud (Agent)";
      partnerLabel = "Left bud (Partner)";
    } else if (probe.agentSide === "left") {
      agentLabel = "Left bud (Agent)";
      partnerLabel = "Right bud (Partner)";
    }
  }

  if (probe.protocol === "ab1562") {
    const { commit } = await flashHr1562TwsFota(
      race,
      agentData,
      partnerData,
      probe.peer,
      { signal, onProgress, agentLabel, partnerLabel, agentSide: probe.agentSide },
    );
    return { protocol: "ab1562", agentSide: probe.agentSide, commit };
  }

  const battAgent =
    probe.agentSide === "right" ? effBattR : effBattL;
  const battPartner =
    probe.agentSide === "right" ? effBattL : effBattR;
  const { commit } = await flashTwsFota(race, agentData, battAgent, battPartner, {
    signal,
    onProgress,
    minBatteryPercent,
    partnerFotaData: partnerData,
    agentSide: probe.agentSide,
    allowNonAB1571: true,
    // BullSuper packages carry no FlyCC project code; the HR board gate above replaces it.
    modelGate: "hr-board",
  });
  return { protocol: "ab1568", agentSide: probe.agentSide, commit };
}

/* -------------------------------------------------------------------------- */
/* BullSuper RecoverBean: pre-OTA backup & post-OTA restore                   */
/* -------------------------------------------------------------------------- */

const HR_RECOVERY_MAX_AGE_MS = 14 * 24 * 3600 * 1000;
/** Pairs whose values are kept, newest first. */
const HR_RECOVERY_MAX = 3;

interface HrRecoveryRecord {
  savedAt: number;
  /** The board, which an update does not change. */
  deviceType: string | null;
  /** From Studio 1, which stored no board. Whether the update reset any of it is not known either. */
  fromV1?: boolean;
  before: HrIdentity;
  /** What this pair reported on the first connection after the update. */
  after?: HrIdentity;
  /** The pairs the owner said this record is not about, see `hrPairMark`. */
  notThese?: string[];
}

/** The parts of an HR session the recovery needs. */
export interface HrRecoverySession {
  id: number;
  kind: string;
  info: Pick<HrDeviceInfo, "otaVersion" | "bluetoothName" | "serial" | "serialLeft" | "serialRight">;
  settings: Pick<HrSettings, "iconId" | "eqEnable">;
}

export interface HrOtaRecovery {
  /** Only what the update reset. */
  snapshot: HrOtaRecoverySnapshot;
  /**
   * False when the serial numbers differ: the update may have reset them, or this is another
   * pair of the same model. HR earbuds report nothing else to tell. Ask the owner, with
   * `was` in the question, before anything is restored.
   */
  samePair: boolean;
  /** What the pair reported before the update. */
  was: Pick<HrIdentity, "btName" | "serial">;
  /** Saved by Studio 1: a value that differs may also be the owner's own change. */
  fromV1: boolean;
}

const hrIdentityOf = ({ info, settings }: HrRecoverySession): HrIdentity => ({
  btName: info.bluetoothName,
  serial: info.serial,
  serialLeft: info.serialLeft,
  serialRight: info.serialRight,
  iconId: settings.iconId,
  eqEnable: settings.eqEnable,
});

const boardOf = ({ info }: HrRecoverySession) => getBullSuperOtaLookup(info.otaVersion)?.deviceType ?? null;

/** The copy of Studio 1. It had no end date there, so the two weeks start when it is found. */
function hrRecordOfV1(): HrRecoveryRecord[] {
  const old = JSON.parse(localStorage.getItem(HR_KEY_V1) ?? "null") as HrOtaRecoverySnapshot | null;
  if (!old?.savedAt || isDemoSerial(old.serial)) return [];
  const { savedAt: _, ...before } = old;
  return [{ savedAt: Date.now(), deviceType: null, fromV1: true, before }];
}

function readHrRecords(): HrRecoveryRecord[] {
  try {
    const stored = JSON.parse(localStorage.getItem(HR_KEY) ?? "[]") as HrRecoveryRecord[];
    const oldest = Date.now() - HR_RECOVERY_MAX_AGE_MS;
    const records = stored.filter((r) => r.savedAt >= oldest && r.before);
    if (localStorage.getItem(HR_KEY_V1) === null) return records;
    const all = [...records, ...hrRecordOfV1()];
    writeHrRecords(all);
    return all;
  } catch {
    return [];
  }
}

function writeHrRecords(records: HrRecoveryRecord[]): void {
  try {
    localStorage.setItem(HR_KEY, JSON.stringify(records.slice(0, HR_RECOVERY_MAX)));
    localStorage.removeItem(HR_KEY_V1);
  } catch {
    // Storage unavailable: the offer just won't appear.
  }
}

/** Whose record it is: this pair's, maybe this pair's, or (null) that of other earbuds. */
function hrRecordOwner(record: HrRecoveryRecord, session: HrRecoverySession): "same" | "maybe" | null {
  const { before } = record;
  const now = hrIdentityOf(session);
  const sameSerial = (["serial", "serialLeft", "serialRight"] as const).some(
    (key) => usableSerial(before[key]) && before[key] === now[key],
  );
  if (record.fromV1) return sameSerial ? "same" : "maybe";
  if (record.deviceType !== boardOf(session)) return null;
  if (sameSerial) return "same";
  return record.deviceType === null ? null : "maybe";
}

/** What a pair is known by when the owner says it is another one. The name can change. */
function hrPairMark({ info }: HrRecoverySession): string {
  const serials = [info.serial, info.serialLeft, info.serialRight];
  return serials.some(usableSerial) ? serials.join("|") : info.bluetoothName;
}

/** What the update reset on this pair and the owner has not changed since. */
function stillReset(record: HrRecoveryRecord, session: HrRecoverySession): Partial<HrIdentity> {
  const now = hrIdentityOf(session);
  return resetValues(record.before, record.after ?? now, now);
}

/** The connection the update ran on still reports the old values. */
let hrSavedOn: number | null = null;

/**
 * Stores the name, serial numbers, icon and EQ switch of a pair, right before its update is
 * installed. What an earlier update reset and nobody has restored keeps its old value: the
 * earbuds only report the reset one now.
 */
export function saveHrOtaRecovery(session: HrRecoverySession): void {
  if (session.kind === "demo") return;
  const records = readHrRecords();
  const own = records.find((r) => hrRecordOwner(r, session) === "same");
  writeHrRecords([
    {
      savedAt: Date.now(),
      deviceType: boardOf(session),
      before: { ...hrIdentityOf(session), ...(own ? stillReset(own, session) : {}) },
    },
    ...records.filter((r) => r !== own),
  ]);
  hrSavedOn = session.id;
}

/** What the last update reset on the connected pair, as far as Studio can tell. */
export function loadHrOtaRecovery(session: HrRecoverySession): HrOtaRecovery | null {
  if (session.kind === "demo" || session.id === hrSavedOn) return null;
  const records = readHrRecords();
  const own = records.find((r) => hrRecordOwner(r, session) === "same");
  if (own && !own.after) {
    own.after = hrIdentityOf(session);
    writeHrRecords(records);
  }
  const mark = hrPairMark(session);
  const maybe = records.filter((r) => hrRecordOwner(r, session) === "maybe" && !r.notThese?.includes(mark));
  for (const record of own ? [own, ...maybe] : maybe) {
    const reset = stillReset(record, session);
    if (Object.keys(reset).length === 0) {
      // This pair came through its update unchanged, or the owner has set it all again.
      if (record === own) writeHrRecords(records.filter((r) => r !== own));
      continue;
    }
    const nothing: HrIdentity = {
      btName: "",
      serial: "",
      serialLeft: "",
      serialRight: "",
      iconId: null,
      eqEnable: null,
    };
    return {
      snapshot: { ...nothing, ...reset, savedAt: record.savedAt },
      samePair: record === own,
      was: record.before,
      fromV1: record.fromV1 === true,
    };
  }
  return null;
}

/** The owner said that this record is about other earbuds. It waits for those. */
export function notThisHrPair(session: HrRecoverySession, snapshot: HrOtaRecoverySnapshot): void {
  const mark = hrPairMark(session);
  writeHrRecords(
    readHrRecords().map((r) =>
      r.savedAt === snapshot.savedAt ? { ...r, notThese: [...(r.notThese ?? []), mark] } : r,
    ),
  );
}

/** Forgets one record: it was restored, or the owner does not want it. */
export function clearHrOtaRecovery(snapshot: HrOtaRecoverySnapshot): void {
  writeHrRecords(readHrRecords().filter((r) => r.savedAt !== snapshot.savedAt));
}

/**
 * Writes back what an update reset (mirrors `OtaUpgradePresenter.saveRebootValues()` and
 * its recovery after the reconnect). Rejects when the earbuds report another name or
 * serial number afterwards, or none. The icon and the EQ switch cannot be read back.
 */
export async function restoreHrOtaRecovery(hr: HrClient, saved: HrOtaRecoverySnapshot): Promise<void> {
  const notKept: string[] = [];
  const write = async (what: string, value: string, set: (value: string) => Promise<string | null>) => {
    if (value && (await set(value)) !== value.trim()) notKept.push(what);
  };
  await write("Bluetooth name", saved.btName, (v) => hr.setBluetoothName(v));
  await write("case serial", saved.serial, (v) => hr.setSerial(v));
  await write("left serial", saved.serialLeft, (v) => hr.setSerialLeft(v));
  await write("right serial", saved.serialRight, (v) => hr.setSerialRight(v));
  if (saved.iconId !== null) await hr.setIconId(saved.iconId);
  if (saved.eqEnable !== null) await hr.setEqEnable(saved.eqEnable);
  if (notKept.length > 0) throw new FlashError("flash.restore.notKept", {}, notKept.join(", "));
}

/* -------------------------------------------------------------------------- */
/* Demo HR FOTA package + simulated AB1562 / AB1568 RACE transport            */
/* -------------------------------------------------------------------------- */

function tlv(type: number, value: Uint8Array): Uint8Array {
  const out = new Uint8Array(4 + value.length);
  const dv = new DataView(out.buffer);
  dv.setUint16(0, type, true);
  dv.setUint16(2, value.length, true);
  out.set(value, 4);
  return out;
}

function ascii(s: string): Uint8Array {
  return new TextEncoder().encode(s + "\0");
}

/**
 * Synthesize a cryptographically valid Airoha HR FOTA `.bin` (for Demo mode & unit tests).
 */
export async function buildDemoHrFotaPackage(opts?: {
  chip?: string;
  version?: string;
  board?: string;
  fillByte?: number;
}): Promise<Uint8Array<ArrayBuffer>> {
  const chip = opts?.chip ?? "AB1562AE";
  const version = opts?.version ?? "HR_1562AE_V208";
  const board = opts?.board ?? "hr_bullsuper_demo";
  const fillByte = opts?.fillByte ?? 0x5a;

  const size = 0x2000; // 8 KB (2 sectors)
  const buf = new Uint8Array(size);
  buf.fill(0xff);

  const mover = new Uint8Array(16);
  const mdv = new DataView(mover.buffer);
  mdv.setUint32(0, 1, true);
  mdv.setUint32(4, 0x1000, true);
  mdv.setUint32(8, 0x1000, true);
  mdv.setUint32(12, 0x08000000, true);

  const records = [
    tlv(0x0011, new Uint8Array([1, 0])),
    tlv(0x0013, ascii(version)),
    tlv(0x0012, mover),
    tlv(0x0020, ascii(chip)),
    tlv(0x0021, ascii(board)),
  ];
  let off = 0x100;
  for (const r of records) {
    buf.set(r, off);
    off += r.length;
  }
  buf.fill(fillByte, 0x1000, size);

  const body = new Uint8Array(buf.subarray(0x100));
  const digest = new Uint8Array(await crypto.subtle.digest("SHA-256", body));
  buf.set(digest, 0);
  return buf;
}

/**
 * Simulated HR Airoha RACE transport (supports both AB1562 and AB1568 protocols)
 * used by `?demo=hr` and unit tests.
 */
export class DemoHrRaceTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name: string;
  connected = true;
  private dataCbs = new Set<(c: Uint8Array) => void>();
  private discCbs = new Set<() => void>();
  readonly agentFlash = new Map<number, Uint8Array>();
  readonly partnerFlash = new Map<number, Uint8Array>();
  readonly agentErased: number[] = [];
  readonly partnerErased: number[] = [];
  committedAgent = false;
  committedPartner = false;
  readonly chipName: string;
  readonly agentSide: "left" | "right";
  readonly protocol: HrFotaProtocol | null;
  readonly failPartnerIntegrity: boolean;
  /** Test hook: answer this many integrity checks with a failure first. */
  failIntegrityChecks = 0;
  /** Test hook: drop the link when this many page writes have been accepted. */
  dropAfterWrites: number | null = null;
  /** Page writes accepted, per bud (test hook). */
  readonly pageWrites = { agent: 0, partner: 0 };

  constructor(opts?: {
    chipName?: string;
    agentSide?: "left" | "right";
    failPartnerIntegrity?: boolean;
  }) {
    this.chipName = opts?.chipName ?? "AB1562AE";
    this.agentSide = opts?.agentSide ?? "right";
    this.protocol = selectHrFotaProtocol(this.chipName);
    this.failPartnerIntegrity = opts?.failPartnerIntegrity ?? false;
    this.name = `Demo HR RACE (${this.chipName})`;
  }

  onData(cb: (chunk: Uint8Array) => void): () => void {
    this.dataCbs.add(cb);
    return () => this.dataCbs.delete(cb);
  }

  onDisconnect(cb: () => void): () => void {
    this.discCbs.add(cb);
    return () => this.discCbs.delete(cb);
  }

  private emit(frame: Uint8Array): void {
    queueMicrotask(() => {
      if (!this.connected) return;
      for (const cb of this.dataCbs) cb(frame);
    });
  }

  private handleInner(
    cmd: number,
    payload: Uint8Array,
    isPartner: boolean,
  ): Uint8Array | null {
    const flash = isPartner ? this.partnerFlash : this.agentFlash;
    const erased = isPartner ? this.partnerErased : this.agentErased;
    const partBase = 0x08300000;

    if (cmd === RACE_CMD.NVKEY_READ && payload.length >= 2) {
      const nvkey = payload[0] | (payload[1] << 8);
      if (nvkey === 0x1002) {
        const bytes = new TextEncoder().encode(this.chipName);
        const p = new Uint8Array(2 + bytes.length);
        p[0] = bytes.length & 0xff;
        p[1] = (bytes.length >> 8) & 0xff;
        p.set(bytes, 2);
        return buildRaceFrame(RACE_CMD.NVKEY_READ, p, RACE_TYPE_RESPONSE);
      }
      if (nvkey === 0xf2b5) {
        const ch = this.agentSide === "right" ? 2 : 1;
        return buildRaceFrame(
          RACE_CMD.NVKEY_READ,
          new Uint8Array([0x04, 0x00, 0x00, ch, 0x00, 0x00]),
          RACE_TYPE_RESPONSE,
        );
      }
      return buildRaceFrame(
        RACE_CMD.NVKEY_READ,
        new Uint8Array([0x00, 0x00]),
        RACE_TYPE_RESPONSE,
      );
    }

    if (cmd === RACE_CMD.GET_AUDIO_CHANNEL) {
      if (this.protocol === "ab1562") {
        // AB1562 uses NVKEY 0xF2B5 fallback
        return buildRaceFrame(
          RACE_CMD.GET_AUDIO_CHANNEL,
          new Uint8Array([0x01]),
          RACE_TYPE_RESPONSE,
        );
      }
      return buildRaceFrame(
        RACE_CMD.GET_AUDIO_CHANNEL,
        new Uint8Array([0x00, this.agentSide === "right" ? 1 : 0]),
        RACE_TYPE_RESPONSE,
      );
    }

    if (cmd === RACE_CMD.RELAY_GET_AVA_DST) {
      return buildRaceFrame(
        RACE_CMD.RELAY_GET_AVA_DST,
        new Uint8Array([0x05, 0x06]),
        RACE_TYPE_RESPONSE,
      );
    }

    if (cmd === RACE_CMD.TWS_GET_BATTERY) {
      return buildRaceFrame(
        RACE_CMD.TWS_GET_BATTERY,
        new Uint8Array([0x00, isPartner ? 1 : 0, isPartner ? 92 : 95]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_PARTITION_INFO) {
      // AB1562 format: [status, count=1, rcpt=0xFF, partId=0, storage=0, addr LE32, len LE32]
      const p = new Uint8Array(13);
      const dv = new DataView(p.buffer);
      p[0] = 0x00;
      p[1] = 0x01;
      p[2] = 0xff;
      p[3] = 0x00;
      p[4] = 0x00;
      dv.setUint32(5, partBase, true);
      dv.setUint32(9, 0x100000, true);
      return buildRaceFrame(RACE_CMD.FOTA_PARTITION_INFO, p, RACE_TYPE_INDICATION);
    }

    if (cmd === RACE_CMD.FOTA_TWS_QUERY_PARTITION) {
      const p = new Uint8Array(20);
      const dv = new DataView(p.buffer);
      p[0] = 0x00;
      p[1] = 0x00;
      p[2] = 0x00;
      dv.setUint32(3, partBase, true);
      dv.setUint32(7, 0x100000, true);
      p[11] = 0x00;
      dv.setUint32(12, partBase, true);
      dv.setUint32(16, 0x100000, true);
      return buildRaceFrame(
        RACE_CMD.FOTA_TWS_QUERY_PARTITION,
        p,
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_START) {
      return buildRaceFrame(
        RACE_CMD.FOTA_START,
        new Uint8Array([0x00]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_QUERY_TRANSMIT_INTERVAL) {
      return buildRaceFrame(
        RACE_CMD.FOTA_QUERY_TRANSMIT_INTERVAL,
        new Uint8Array([0x00]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.STORAGE_ERASE_STATUS) {
      const role = payload[1] ?? 0;
      const p = new Uint8Array(14);
      p[0] = 0x00;
      p[1] = 0x00;
      p[2] = role;
      p[11] = 0x01;
      p[12] = 0x00;
      p[13] = 0x00;
      return buildRaceFrame(
        RACE_CMD.STORAGE_ERASE_STATUS,
        p,
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_START_TRANSACTION) {
      const respType =
        this.protocol === "ab1562" ? RACE_TYPE_INDICATION : RACE_TYPE_RESPONSE;
      return buildRaceFrame(
        RACE_CMD.FOTA_START_TRANSACTION,
        new Uint8Array([0x00]),
        respType,
      );
    }

    if (cmd === RACE_CMD.FOTA_TWS_START_TRANSACTION) {
      return buildRaceFrame(
        RACE_CMD.FOTA_TWS_START_TRANSACTION,
        new Uint8Array([0x00]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.STORAGE_LOCK_UNLOCK) {
      return buildRaceFrame(
        RACE_CMD.STORAGE_LOCK_UNLOCK,
        new Uint8Array([0x00]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.STORAGE_PARTITION_ERASE) {
      const dv = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      );
      const addr = dv.getUint32(3, true);
      erased.push(addr);
      for (let a = addr; a < addr + SECTOR; a += 256) flash.delete(a);
      const p = new Uint8Array(12);
      const rdv = new DataView(p.buffer);
      p[0] = 0x00;
      p[1] = 0x01;
      p[2] = payload[1];
      p[3] = payload[2];
      rdv.setUint32(4, addr, true);
      rdv.setUint32(8, SECTOR, true);
      return buildRaceFrame(
        RACE_CMD.STORAGE_PARTITION_ERASE,
        p,
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.STORAGE_DUAL_ERASE) {
      const dv = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      );
      const aLen = dv.getUint32(1, true);
      const aAddr = dv.getUint32(5, true);
      const pLen = dv.getUint32(10, true);
      const pAddr = dv.getUint32(14, true);
      if (aLen > 0) this.agentErased.push(aAddr);
      if (pLen > 0) this.partnerErased.push(pAddr);
      const p = new Uint8Array(19);
      const rdv = new DataView(p.buffer);
      p[0] = 0x00;
      p[1] = payload[0];
      rdv.setUint32(2, aLen, true);
      rdv.setUint32(6, aAddr, true);
      p[10] = payload[9];
      rdv.setUint32(11, pLen, true);
      rdv.setUint32(15, pAddr, true);
      return buildRaceFrame(
        RACE_CMD.STORAGE_DUAL_ERASE,
        p,
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.STORAGE_PAGE_PROGRAM) {
      const storageType = payload[0];
      const count = payload[1];
      const dv = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      );
      const resp = new Uint8Array(3 + count * 4);
      const rdv = new DataView(resp.buffer);
      resp[0] = 0x00;
      resp[1] = storageType;
      resp[2] = count;
      for (let i = 0; i < count; i++) {
        const o = 2 + i * 261;
        const addr = dv.getUint32(o + 1, true);
        const page = payload.slice(o + 5, o + 261);
        flash.set(addr, page);
        rdv.setUint32(3 + i * 4, addr, true);
        this.pageWrites[isPartner ? "partner" : "agent"]++;
      }
      if (this.dropAfterWrites !== null && --this.dropAfterWrites <= 0) {
        this.dropAfterWrites = null;
        void this.close();
        return null;
      }
      return buildRaceFrame(
        RACE_CMD.STORAGE_PAGE_PROGRAM,
        resp,
        RACE_TYPE_RESPONSE,
      );
    }

    if (cmd === RACE_CMD.STORAGE_PAGE_READ && payload.length >= 6) {
      const addr = new DataView(
        payload.buffer,
        payload.byteOffset,
        payload.byteLength,
      ).getUint32(2, true);
      // Reads use the plain flash offset, writes the mapped address (partBase).
      const page =
        flash.get(((partBase & 0xff000000) | addr) >>> 0) ??
        new Uint8Array(256).fill(0xff);
      const p = new Uint8Array(8 + 256);
      p[1] = payload[0];
      new DataView(p.buffer).setUint32(4, addr, true);
      p.set(page, 8);
      return buildRaceFrame(RACE_CMD.STORAGE_PAGE_READ, p, RACE_TYPE_RESPONSE);
    }

    if (cmd === RACE_CMD.STORAGE_PARTITION_SHA256) {
      // Return unsupported status so flashTwsFota falls back cleanly to integrity check
      return buildRaceFrame(
        RACE_CMD.STORAGE_PARTITION_SHA256,
        new Uint8Array([0x01]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_INTEGRITY_CHECK) {
      const checkingPartner =
        isPartner || (payload.length >= 2 && payload[1] === 1);
      const failOnce = this.failIntegrityChecks > 0;
      if (failOnce) this.failIntegrityChecks--;
      const status =
        failOnce || (checkingPartner && this.failPartnerIntegrity) ? 0x02 : 0x00;
      return buildRaceFrame(
        RACE_CMD.FOTA_INTEGRITY_CHECK,
        new Uint8Array([status, 0x01, payload[1] ?? 0, payload[2] ?? 0]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_WRITE_STATE) {
      const respType =
        this.protocol === "ab1562" ? RACE_TYPE_INDICATION : RACE_TYPE_RESPONSE;
      return buildRaceFrame(
        RACE_CMD.FOTA_WRITE_STATE,
        new Uint8Array([0x00]),
        respType,
      );
    }

    if (cmd === RACE_CMD.FOTA_TWS_WRITE_STATE) {
      return buildRaceFrame(
        RACE_CMD.FOTA_TWS_WRITE_STATE,
        new Uint8Array([0x00]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_TWS_QUERY_STATE) {
      return buildRaceFrame(
        RACE_CMD.FOTA_TWS_QUERY_STATE,
        new Uint8Array([0x00, 0x11, 0x03, 0x11, 0x03]),
        RACE_TYPE_INDICATION,
      );
    }

    if (cmd === RACE_CMD.FOTA_COMMIT || cmd === RACE_CMD.FOTA_TWS_COMMIT) {
      if (isPartner) {
        this.committedPartner = true;
        return buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE);
      }
      this.committedAgent = true;
      if (cmd === RACE_CMD.FOTA_TWS_COMMIT) this.committedPartner = true;
      setTimeout(() => {
        if (!this.connected) return;
        this.connected = false;
        for (const cb of this.discCbs) cb();
      }, 20);
      return buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE);
    }

    return buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE);
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this.connected) throw new Error("Disconnected");
    if (data.length < 6) return;
    const cmd = data[4] | (data[5] << 8);
    const payload = data.slice(6);

    if (cmd === RACE_CMD.RELAY_PASS_TO_DST && payload.length >= 8) {
      const peerType = payload[0];
      const peerId = payload[1];
      const inner = payload.slice(2);
      const innerCmd = inner[4] | (inner[5] << 8);
      const innerPayload = inner.slice(6);
      const innerResp = this.handleInner(innerCmd, innerPayload, true);
      if (innerResp) {
        const outPayload = new Uint8Array(2 + innerResp.length);
        outPayload[0] = peerType;
        outPayload[1] = peerId;
        outPayload.set(innerResp, 2);
        this.emit(
          buildRaceFrame(
            RACE_CMD.RELAY_PASS_TO_DST,
            outPayload,
            RACE_TYPE_INDICATION,
          ),
        );
      }
      return;
    }

    const resp = this.handleInner(cmd, payload, false);
    if (resp) this.emit(resp);
  }

  async close(): Promise<void> {
    if (!this.connected) return;
    this.connected = false;
    for (const cb of this.discCbs) cb();
  }

  /** Bring the link back up with the flash contents kept, like a reconnect (test hook). */
  reopen(): void {
    this.connected = true;
  }
}

export { toHex };
