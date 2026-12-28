/**
 * Which earbuds an owner is asking about, worked out from a firmware number, a picked model or
 * the connected pair. For answers only: what may be installed is still decided in the Firmware
 * section, from what the earbuds report themselves.
 */
import { HUILIAN_PRODUCT_MODE_MODELS, NAMED_BY_BOARD, describeSession, resolveHrModel } from "../deviceView";
import { isUnknownModel } from "../device/modelLabel";
import { borrowsVersion, extractProjectCode, getFlyccFotaUrls, knownChipForProject } from "../lib/airohaProject";
import { resolveBluetrumAppleModel } from "../lib/bluetrum";
import { hrProfileFamily } from "../lib/hr";
import { getBullSuperOtaLookup } from "../lib/bullSuper";
import { normalizeHuilianProductMode } from "../lib/huilian";
import {
  COMMUNITY_FIRMWARES,
  SUPPORTED_MODELS,
  readBaseVersion,
  shownVersionAfterUpdate,
  type AirRepsModelSpec,
  type ChipsetFamily,
} from "../lib/models";
import type { Session } from "../session";
import { resolveModel } from "../util";

export interface Subject {
  maker: ChipsetFamily;
  /** One when it is certain, several when the number fits more than one, none when unknown. */
  models: AirRepsModelSpec[];
  /** What Studio calls the connected pair. Null when it can't name the model, or nothing is connected. */
  name: string | null;
  /** TigerBuilder board such as `S865` or `H23`. */
  board: string | null;
  /** HR update profile, e.g. `A5G_BY_G23_M05_ST`. */
  hrProfile: string | null;
  huilianMode: string | null;
  /** The number the way the earbuds report it, e.g. `31.6.505.190`. HR pairs show one that names no board. */
  version: string | null;
  /** Chip module the connected earbuds name, empty when they name none. Null: nothing is connected. */
  module: string | null;
  /** The number belongs to another model, so nothing that is known about that one is true here. */
  borrowed?: true;
}

export type Decoded =
  | { kind: "pair"; subject: Subject }
  /** What an iPhone shows: the number or model of the AirPods being imitated. */
  | { kind: "imitated"; shell: string | null }
  /** The beginning of a firmware number: still being typed, or pasted without its end. */
  | { kind: "unfinished" }
  | { kind: "unknown" };

/** More than this is not a firmware number with some words around it. */
const MAX_TEXT = 2000;

const EMPTY = { models: [], name: null, board: null, hrProfile: null, huilianMode: null, version: null, module: null };

/** Some HR pairs answer with `03E_HR_V53_...`, which names the chip and not the board. */
const hrProfileOf = (ver: string | null) =>
  hrProfileFamily(ver) ? (getBullSuperOtaLookup(ver)?.deviceType.toUpperCase() ?? null) : null;

const modelById = (id: string) => SUPPORTED_MODELS.find((m) => m.id === id) ?? null;

const isBoard = (code: string) => code in NAMED_BY_BOARD || knownChipForProject(code) !== null;

/** The number a TigerBuilder version starts with, for owners who only give the last two parts. */
function versionPrefix(board: string): string {
  // The one small board with numbers of this kind, like `130.6.52.29`.
  if (board === "S52") return "130.6";
  if (knownChipForProject(board) === "AB1561M") return "152.6";
  return knownChipForProject(board) === "AB1571AM" ? "310.1" : "31.6";
}

function tigerBuilder(board: string, version: string | null): Subject {
  const model = resolveModel(version, { fotaCompany: board }) ?? modelById(NAMED_BY_BOARD[board] ?? "");
  return {
    ...EMPTY,
    maker: "airoha-yfy",
    models: model ? [model] : [],
    board,
    version: shownVersionAfterUpdate(version) ?? readBaseVersion(version),
  };
}

/** Letters that look like digits, in what is otherwise a number with dots: `152.6.23.5O`. */
const readDigits = (text: string): string =>
  text.replace(/(?<![\w.])V?[\dOIl]{2,3}(?:\.[\dOIl]{1,4})+(?!\w)/gi, (number) =>
    number.replace(/O/gi, "0").replace(/[Il]/gi, "1"),
  );

function decodeTigerBuilder(pasted: string): Subject | null {
  const text = readDigits(pasted);
  // A letter right behind it is a typing error, and without it the number would be another one.
  const full = /(?<![\d.])V?(?:(?:31|310|152)\.\d{1,3}\.\d{1,3}|130\.6\.52)\.\d{1,4}(?![\da-z])/i.exec(text)?.[0];
  if (full) return tigerBuilder(extractProjectCode(full)!, full);

  // `S505_cc ultra_...` in a file name, or just the board.
  const code = /(?:^|\s)(S\d{2,3}|H\d{2,3}|F01)(?:_cc|$|[\s,])/i.exec(text)?.[1].toUpperCase();
  if (code && isBoard(code)) return tigerBuilder(code, null);

  // "865.10" or "23.50": how owners write it, and only for numbers that are a known board.
  const short = /^V?(\d{2,3})\.(\d{1,3})(?![\da-z.])/i.exec(text);
  if (!short) return null;
  const board = [`S${short[1]}`, `H${short[1]}`].find(isBoard);
  return board ? tigerBuilder(board, `${versionPrefix(board)}.${short[1]}.${short[2]}`) : null;
}

/** An update profile (`A5G_BY_G23_M05_ST_007_...`), or the version HR pairs show (`03E_HR_V53_...`). */
function decodeHr(text: string): Subject | null {
  const profile = /(?<![A-Z0-9])[A-Z0-9]{3}_BY_[A-Z0-9]+(?:_[A-Z0-9]+)*/i.exec(text)?.[0] ?? null;
  const shown = /(?<![A-Z0-9])[A-Z0-9]{3}_HR_V\d\w*/i.exec(text)?.[0].toUpperCase() ?? null;
  if (!profile && !shown) return null;
  const { model } = resolveHrModel({ otaVersion: profile, chipCode: shown?.split("_")[0] ?? "" });
  return {
    ...EMPTY,
    maker: "airoha-hr",
    models: model ? [model] : [],
    hrProfile: hrProfileOf(profile),
    version: shown,
  };
}

/** Huilian versions are the build time, `YYMMDDhhmm`. The catalog says which models use which. */
function decodeHuilian(text: string): Subject | null {
  const stamp = /(?<!\d)2\d(?:0[1-9]|1[0-2])(?:0[1-9]|[12]\d|3[01])(?:[01]\d|2[0-3])[0-5]\d(?!\d)/.exec(text)?.[0];
  if (stamp) {
    const builds = COMMUNITY_FIRMWARES.filter((f) => f.huilianProductMode && f.version.startsWith(stamp));
    const modes = [...new Set(builds.map((f) => f.huilianProductMode!))];
    const ids = [...new Set(builds.map((f) => f.modelId))];
    return {
      ...EMPTY,
      maker: "huilian",
      models: ids.map(modelById).filter((m) => m !== null),
      huilianMode: modes.length === 1 ? modes[0] : null,
      version: stamp,
    };
  }
  const known = HUILIAN_PRODUCT_MODE_MODELS.get(normalizeHuilianProductMode(text));
  if (!known) return null;
  return { ...EMPTY, maker: "huilian", models: [modelById(known)!], huilianMode: text };
}

/**
 * Numbers from the iPhone's settings: Apple's own version (`8B40`, `76.1.11`), a model number
 * (`A3064`) or an order number (`MFHP4LL/A`). Copies send the ones of the AirPods they imitate.
 */
function decodeImitated(text: string): Decoded | null {
  const modelNumber = /\bA\d{4}\b/i.exec(text)?.[0];
  const shell = resolveBluetrumAppleModel({ modelNumber })?.name ?? null;
  // Three parts starting with 31 are the beginning of a TigerBuilder number.
  const appleVersion = /\b\d{1,2}[A-Z]\d{2,4}[a-z]?\b|(?<![\d.])(?!31\.)\d{2}\.\d{1,2}\.\d{1,3}(?![\d.])/.test(text);
  const orderNumber = /\b[A-Z0-9]{5}[A-Z]{1,2}\/A\b/.test(text);
  if (!shell && !appleVersion && !orderNumber) return null;
  // That table is for Bluetrum pairs and says so in each name; the shell is the same for all.
  return { kind: "imitated", shell: shell?.replace(/ \([^)]*Bluetrum\)$/, "") ?? null };
}

/** How the numbers of the three makers begin. Nobody is told off for one they are still typing. */
const UNFINISHED = [/^V?(?:31|310|152|130)(?:\.\d{1,3}){0,2}\.?$/i, /^2\d{3,8}$/, /^[A-Z0-9]{3}_(?:B|BY_?|H|HR_?|HR_V)?$/i];

/** Reads a firmware number out of whatever was pasted. Never guesses: unknown stays unknown. */
export function decodeFirmwareText(raw: string): Decoded {
  const text = raw.slice(0, MAX_TEXT).replace(/\s+/g, " ").trim();
  if (!text) return { kind: "unknown" };
  const subject = decodeHr(text) ?? decodeTigerBuilder(text) ?? decodeHuilian(text);
  if (subject) return { kind: "pair", subject };
  if (UNFINISHED.some((start) => start.test(text))) return { kind: "unfinished" };
  return decodeImitated(text) ?? { kind: "unknown" };
}

export function subjectOfModel(model: AirRepsModelSpec): Subject {
  return { ...EMPTY, maker: model.chipset, models: [model], board: soleBoard(model) };
}

/** The boards a TigerBuilder model is known to come on. */
export function boardsOf(model: AirRepsModelSpec): string[] {
  const built = COMMUNITY_FIRMWARES.filter((f) => f.modelId === model.id).map((f) => f.targetProject);
  const seen = Object.keys(NAMED_BY_BOARD).filter((board) => NAMED_BY_BOARD[board] === model.id);
  return [...new Set([model.yfyProject, ...built, ...seen])].filter((board) => board !== undefined);
}

/** The board of a model that only exists on one. AirPods 4, Pro 2 V5.2 TB and Max come on several. */
function soleBoard(model: AirRepsModelSpec): string | null {
  const boards = boardsOf(model);
  return boards.length === 1 ? boards[0] : null;
}

export function subjectOfSession(session: Session): Subject {
  const view = describeSession(session);
  const base: Subject = {
    ...EMPTY,
    maker: view.family,
    models: view.model ? [view.model] : [],
    name: isUnknownModel(view) ? null : view.modelName,
  };
  if (session.chipset === "hr") {
    return { ...base, hrProfile: hrProfileOf(session.info.otaVersion), version: session.info.otaVersion ?? view.firmware };
  }
  if (session.chipset === "huilian") {
    return { ...base, huilianMode: session.info.productModel || null, version: view.firmware };
  }
  // What Bluetrum pairs report is the version of their equalizer, not of the firmware.
  if (session.chipset === "bluetrum") return base;
  const { firmwareVersion, fotaCompany, fotaModule } = session.info;
  if (borrowsVersion(fotaCompany)) {
    return { ...base, models: [], version: readBaseVersion(firmwareVersion), module: fotaModule ?? "", borrowed: true };
  }
  return {
    ...base,
    board: getFlyccFotaUrls(firmwareVersion ?? "", fotaCompany)?.project ?? null,
    version: readBaseVersion(firmwareVersion),
    module: fotaModule ?? "",
  };
}

/** The number an owner would type for these earbuds, or nothing when only the model is known. */
export const numberOf = (s: Subject | null): string => s?.hrProfile ?? s?.version ?? "";

/**
 * The subject as one short value for a link (`&for=152.6.23.41`). Only values Studio recognised
 * get in, never the pasted text: iPhone settings also hold a serial number.
 */
export function subjectToken(s: Subject): string {
  return numberOf(s) || (s.board ?? s.huilianMode ?? s.models[0]?.id ?? "");
}

export function subjectFromToken(token: string | null): Subject | null {
  if (!token) return null;
  const model = modelById(token);
  if (model) return subjectOfModel(model);
  const decoded = decodeFirmwareText(token);
  return decoded.kind === "pair" ? decoded.subject : null;
}
