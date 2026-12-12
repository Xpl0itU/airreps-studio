/**
 * TigerBuilder model map — machine-readable version of docs/model-map.md.
 *
 * Every entry is labelled with the confidence of its retail-model mapping:
 *  - "confirmed": a named source explicitly states the mapping (see `sources`).
 *  - "inferred": deduced — the reasoning is in docs/model-map.md.
 *  - "unknown": searched, not found. Unknown fields are null, never guessed.
 *
 * Research date: 2026-12-12. Sources: Studio src/lib/models.ts + src/lib/fota.ts,
 * AirFirmwareDL inventory, airpodsreplicas.com FlyCC guide + version-info pages,
 * seller pages — full list with URLs in docs/model-map.md.
 */

export type ModelConfidence = "confirmed" | "inferred" | "unknown";

export interface TbModel {
  /** TigerBuilder name as used by the community (null if none is known). */
  tbName: string | null;
  /** Retail AirPods model this variant clones (null = not sourced). */
  retailModel: string | null;
  /** YFY/FlyCC project code, e.g. "S865" (null = not found in any source). */
  project: string | null;
  /** Chip as named in sources, e.g. "AB1571AM", "AB1562AE", "1563E". */
  chip: string | null;
  /** Full chip string used in FOTA packages, when a package has been seen. */
  packageChip: string | null;
  companionApp: string | null;
  /** Firmware versions actually seen (packages in hand or catalogued). */
  firmwareVersions: string[];
  /** FOTA payload compression: 1 = LZMA only, 2 = AES-CBC + LZMA (null = no package seen). */
  compressionType: 1 | 2 | null;
  confidence: ModelConfidence;
  /** Which part is uncertain, when confidence is not "confirmed". */
  confidenceNote: string | null;
  sources: string[];
}

export const TB_MODELS: TbModel[] = [
  {
    tbName: "V7 TB", retailModel: "AirPods Pro 3", project: "S865", chip: "AB1571AM",
    packageChip: "AB1571AM_Earbuds", companionApp: "FlyCC",
    firmwareVersions: ["V310.1.865.8", "V310.1.865.10"], compressionType: 2,
    confidence: "confirmed", confidenceNote: null,
    sources: ["src/lib/fota.ts comment", "src/lib/models.ts pro3-v7-tb", "airpodsreplicas.com FlyCC guide", "FOTA host manifest S865"],
  },
  {
    tbName: "V5.3 TB", retailModel: "AirPods Pro 2", project: "S705", chip: "AB1571AM",
    packageChip: "AB1571AM_Earbuds", companionApp: "FlyCC",
    firmwareVersions: ["V310.1.705.59"], compressionType: 2,
    confidence: "confirmed", confidenceNote: null,
    sources: ["src/lib/fota.ts comment", "src/lib/models.ts pro2-v53-tb", "airpodsreplicas.com version-info/airpods-pro-2", "FOTA host manifest S705"],
  },
  {
    tbName: "V5.2 TB", retailModel: "AirPods Pro 2", project: "S505", chip: "AB1562AE",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: ["V310.6.505.133", "V310.6.505.135", "V310.6.505.152", "V310.6.505.153"],
    compressionType: 1,
    confidence: "confirmed", confidenceNote: null,
    sources: ["AirFirmwareDL inventory", "unpacked S505 plaintext (S505_cc ultra, PRODUCT_TYPE:AB1562AE)", "airpodsreplicas.com FlyCC guide"],
  },
  {
    tbName: "V4.9 TB", retailModel: "AirPods Pro (1st generation)", project: "S305", chip: "AB1562AE",
    packageChip: null, companionApp: "FlyCC / CloudCC",
    firmwareVersions: ["V31.6.305.162"], compressionType: 1,
    confidence: "confirmed", confidenceNote: "Retail mapping and project code come from two different sources combined (FlyCC guide says 'Pro 1 V4.9'; AirFirmwareDL maps V4.9 TB to S305).",
    sources: ["AirFirmwareDL inventory", "airpodsreplicas.com FlyCC guide ('Pro 1 V4.9')", "airpodsreplicas.com version-info/pro"],
  },
  {
    tbName: "V1E", retailModel: "AirPods (3rd generation)", project: "S45", chip: "AB1562E",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: ["V31.6.45.144"], compressionType: 1,
    confidence: "confirmed", confidenceNote: "Project code is literally S45 (version field '45', not '045').",
    sources: ["AirFirmwareDL inventory", "airpodsreplicas.com version-info/airpods-3", "unpacked S45 plaintext (AB1562E_ENC+_L)"],
  },
  {
    tbName: null, retailModel: null, project: "S605", chip: "AB1571AM",
    packageChip: "AB1571AM_Earbuds", companionApp: "FlyCC",
    firmwareVersions: ["V310.1.605.27"], compressionType: 2,
    confidence: "unknown",
    confidenceNote: "Project/chip/firmware confirmed from the FOTA host + package in hand; NO source names a retail model or TB name for S605. Deliberately not inferred from the numeric sequence.",
    sources: ["FOTA host manifest S605", "package V310.1.605.27.CC in hand", "src/lib/fota.ts getFlyccFotaUrls (S605 -> AB1571AM)"],
  },
  {
    tbName: "V3 TB", retailModel: "AirPods 4", project: null, chip: "AB1571AM",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: [], compressionType: null,
    confidence: "confirmed", confidenceNote: "Retail model + chip confirmed; no project code found in any source.",
    sources: ["airpodsreplicas.com FlyCC guide", "airpodsreplicas.com version-info/airpods"],
  },
  {
    tbName: "V6 TB", retailModel: "AirPods Pro 3", project: null, chip: "1563E",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: [], compressionType: null,
    confidence: "confirmed", confidenceNote: "Retail model + chip confirmed; no project code found; no Studio catalog entry exists.",
    sources: ["airpodsreplicas.com version-info/pro", "seller pages (Jenny/Earhive)"],
  },
  {
    tbName: "V2 TB", retailModel: "AirPods 4", project: null, chip: "1563E",
    packageChip: null, companionApp: "FlyCC / CloudCC",
    firmwareVersions: [], compressionType: null,
    confidence: "confirmed",
    confidenceNote: "Chip per AirReps; Studio's combined 'AirPods 4 V3 / V2 TB' entry says 'AB1571AM / 1562E' without splitting V3/V2 — flagged ambiguity, not resolved.",
    sources: ["airpodsreplicas.com version-info/airpods", "airpodsreplicas.com FlyCC guide", "src/lib/models.ts airpods4-v3-tb (ambiguous)"],
  },
  {
    tbName: "V3E", retailModel: "AirPods (2nd generation)", project: null, chip: "1562E",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: [], compressionType: null,
    confidence: "inferred",
    confidenceNote: "Retail model + chip confirmed; TB attribution inferred — the name has no 'TB' suffix; the only TB link is AirReps grouping it in the TigerBuilder/Airoha FlyCC row.",
    sources: ["airpodsreplicas.com version-info/airpods", "airpodsreplicas.com useful-apps (TB/Airoha row)"],
  },
  {
    tbName: "V3 TB (Max)", retailModel: "AirPods Max", project: null, chip: "AB1562AE",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: [], compressionType: null,
    confidence: "confirmed", confidenceNote: "Retail model + chip confirmed; no project code found.",
    sources: ["airpodsreplicas.com version-info/airpods-max", "airpodsreplicas.com FlyCC guide"],
  },
  {
    tbName: "V2 TB (Max)", retailModel: "AirPods Max", project: null, chip: "1561M",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: [], compressionType: null,
    confidence: "confirmed", confidenceNote: "Retail model + chip confirmed; no project code found.",
    sources: ["airpodsreplicas.com version-info/airpods-max", "airpodsreplicas.com FlyCC guide"],
  },
  {
    tbName: "V3P (Max)", retailModel: "AirPods Max", project: null, chip: "1561M",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: [], compressionType: null,
    confidence: "confirmed", confidenceNote: "Retail model + chip confirmed; TB attribution ambiguous in sources; no project code found.",
    sources: ["airpodsreplicas.com version-info/airpods-max", "airpodsreplicas.com FlyCC guide"],
  },
  {
    tbName: "V5.3 Lite (TB)", retailModel: "AirPods Pro 2", project: null, chip: "1563E",
    packageChip: null, companionApp: "FlyCC",
    firmwareVersions: [], compressionType: null,
    confidence: "inferred",
    confidenceNote: "Retail model confirmed; chip inferred by elimination — the source lists 'Airoha 1563E / Huilian 227' for the Lite without saying which chip the TB build uses.",
    sources: ["airpodsreplicas.com version-info/airpods-pro-2", "hicitypods.com buying guide"],
  },
  {
    tbName: null, retailModel: null, project: "F01", chip: "AB1571",
    packageChip: null, companionApp: null,
    firmwareVersions: [], compressionType: null,
    confidence: "unknown",
    confidenceNote: "Exists only as a special case in Studio's extractProjectCode() (version field '1' -> 'F01'); no device, package or listing ever found.",
    sources: ["src/lib/fota.ts extractProjectCode / getFlyccFotaUrls"],
  },
];

/** Look up a model by project code (e.g. "S865"), case-insensitive. */
export function modelByProject(project: string): TbModel | undefined {
  return TB_MODELS.find((m) => m.project?.toLowerCase() === project.toLowerCase());
}

/** Look up a model by the project code extracted from a firmware version string. */
export function modelByVersion(version: string | null | undefined): TbModel | undefined {
  if (!version) return undefined;
  const parts = version.trim().split(".");
  if (parts.length < 4 || !/^\d+$/.test(parts[2])) return undefined;
  const project = parts[2] === "1" ? "F01" : `S${parts[2]}`;
  return modelByProject(project);
}
