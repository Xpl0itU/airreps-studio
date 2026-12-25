import { parseBluetrumFotPackage } from "../lib/bluetrumFota";
import { parseFotaPackage } from "../lib/fota";
import { parseHuilianUpPackage } from "../lib/huilianFota";
import { COMMUNITY_FIRMWARES } from "../lib/models";
import { StudioError } from "../lib/say";
import { buildLabel, modelName } from "./builds";
import type { FileContents } from "./FileFacts";

/** Larger than any firmware for earbuds. */
const MAX_BYTES = 16 * 1024 * 1024;

export interface OpenedFile extends FileContents {
  /** The file is what it says it is, from start to end. */
  whole: boolean;
}

/**
 * Reads a firmware file without earbuds, to look at. The kind follows from its name, as it does
 * where each family asks for its own. Whether it fits earbuds is only known with them connected.
 */
export async function openFile(file: File): Promise<OpenedFile> {
  if (file.size > MAX_BYTES) throw new StudioError("fw.look.notFirmware");
  const bytes = new Uint8Array(await file.arrayBuffer());
  const about = { fileNames: [file.name], size: bytes.length, tb: null, huilian: null };
  const kind = /\.(up|fot)$/i.exec(file.name)?.[1].toLowerCase();
  if (kind === "up") {
    const huilian = await parseHuilianUpPackage(bytes);
    return { ...about, sha256: huilian.sha256, huilian, whole: true };
  }
  if (kind === "fot") {
    const { sha256, valid } = await parseBluetrumFotPackage(bytes);
    return { ...about, sha256, whole: valid };
  }
  const tb = await parseFotaPackage(bytes);
  if (!tb.isAirohaFotaCompatible) throw new StudioError("fw.look.notFirmware");
  return { ...about, sha256: tb.computedSha256, tb, whole: tb.sha256Valid };
}

/** What Studio calls this very file, and for which models it has it. */
export const knownAs = ({ sha256, whole }: OpenedFile): string =>
  COMMUNITY_FIRMWARES.filter(
    (b) => whole && [b.sha256, b.rightSha256].some((sha) => sha?.toLowerCase() === sha256.toLowerCase()),
  )
    .map((b) => `${buildLabel(b)} · ${modelName(b.modelId)}`)
    .join(", ");
