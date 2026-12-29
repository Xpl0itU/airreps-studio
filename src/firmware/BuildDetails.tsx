import { Copy, ExternalLink, ShieldAlert } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { notesOf } from "../lib/buildNotes";
import {
  CUSTOM_AUDIT_VERIFIED,
  CUSTOM_CHANGES,
  CUSTOM_STATUS_LINE,
  customModelManifest,
  isCustomFirmwareEntry,
} from "../lib/customFirmware";
import type { CommunityFirmwareEntry } from "../lib/models";
import { useSession } from "../session";
import { useTechNames } from "../techNames";
import type { ChimePlayer } from "../useChimePlayer";
import { copyText } from "../util";
import { BuildBenefits } from "./BuildBenefits";
import { ChimeAudition } from "./ChimeAudition";

/**
 * The fork's custom source-built builds carry their honest status line, the
 * full changes listing and the per-model build audit from the manifest —
 * the same content the pre-v2 Firmware tab showed in its custom section.
 */
function CustomBuildAudit({ build }: { build: CommunityFirmwareEntry }) {
  const mm = customModelManifest(build.id);
  const audit = mm?.audit;
  return (
    <div className="grid gap-3">
      <div className="flex items-start gap-2 rounded-lg border border-warn/35 bg-warn/10 px-3 py-2 text-[12px] leading-relaxed text-ink-2">
        <ShieldAlert size={14} className="mt-0.5 flex-none text-warn" />
        <span>
          {CUSTOM_STATUS_LINE}{" "}
          {CUSTOM_AUDIT_VERIFIED
            ? "The full pre-listing build audit passed for this package — details in the changes listing below."
            : "This listing's build audit has not completed yet."}
        </span>
      </div>
      {CUSTOM_CHANGES.map((sec) => (
        <div key={sec.title}>
          <div className="font-medium text-ink">{sec.title}</div>
          <ul className="mt-1 list-disc space-y-1 ps-4 marker:text-ink-3">
            {sec.items.map((it) => (
              <li key={it}>{it}</li>
            ))}
          </ul>
        </div>
      ))}
      {mm && (
        <div>
          <div className="font-medium text-ink">Build audit — {mm.model}</div>
          <ul className="mt-1 list-disc space-y-1 ps-4 marker:text-ink-3">
            <li>
              Stock-confinement:{" "}
              {audit?.stockConfinementPass
                ? `${audit.cm4DiffVsStockBytes?.toLocaleString()} CM4 bytes differ from stock in ${audit.cm4DiffVsStockRanges} ranges, all inside the declared change set (${audit.changeSetRegions} regions), ${audit.cm4DiffRangesOutsideChangeSet} ranges outside`
                : "not yet recorded"}
            </li>
            <li>
              Data segments:{" "}
              {audit?.nvdmRecordDiffVsStock
                ? `NVDM records changed vs stock: ${audit.nvdmRecordDiffVsStock.join(", ")}; ROFS ${audit.rofsFiles} files (${audit.rofsOurFiles} ours: Slide_Up + generated prompt tables; ${audit.rofsAdoptedFiles} adopted ULTRA v1.7.0 chime data)`
                : "not yet recorded"}
            </li>
            <li>
              MagicPairing harness:{" "}
              {audit?.mpHarnessPass
                ? `${audit.mpHarnessChecks} Unicorn checks passed (crypto, provisioning, F3/F5 fixes, any-device P1–P6)`
                : "not yet recorded"}
            </li>
            <li>
              Emulator boot trace:{" "}
              {audit?.bootTraceMatchesStock && audit.bootTrace
                ? `identical to stock in full (${audit.bootTrace.instructions.toLocaleString()} instructions / ${audit.bootTrace.cycles.toLocaleString()} cycles, same stop)`
                : "not yet recorded"}
            </li>
            <li>
              Package SHA-256: <span className="font-mono text-[11.5px]">{mm.packageSha256 ?? "pending build"}</span>
            </li>
            <li>
              CM4 segment SHA-256: <span className="font-mono text-[11.5px]">{mm.segments.cm4.sha256}</span>
            </li>
          </ul>
        </div>
      )}
    </div>
  );
}

/** Everything the catalog says about a build: what it does for an owner, then its own notes. */
export function BuildDetails({
  build,
  chimes,
}: {
  build: CommunityFirmwareEntry;
  /** Leave out where the benefits and the chimes are already on screen. */
  chimes?: ChimePlayer;
}) {
  const { t, locale } = useI18n();
  const { toast } = useSession();
  const tech = useTechNames();
  // Builds with no written notes of their own (the manifest-driven custom
  // builds) show the notes and features they carry on the entry instead.
  const { notes, features, releaseNotes } = notesOf(build) ?? {
    notes: build.notes ?? "",
    features: build.features ?? [],
  };
  return (
    <div className="grid gap-3.5 text-[13px] leading-relaxed text-ink-2">
      {chimes && build.benefits && <BuildBenefits benefits={build.benefits} />}
      {chimes && build.chimePreviews && build.chimePreviews.length > 0 && (
        <ChimeAudition previews={build.chimePreviews} player={chimes} />
      )}
      {/* Written once, for the people who make and test these versions. */}
      {!locale.startsWith("en") && <p className="text-ink-3">{t("fw.build.english")}</p>}
      <div lang="en" dir="ltr" className="grid gap-3">
        <p>{notes}</p>
        {features.length > 0 && (
          <ul className="list-disc space-y-1 ps-4 marker:text-ink-3">
            {features.map((f) => (
              <li key={f}>{f}</li>
            ))}
          </ul>
        )}
        {releaseNotes?.map((section) => (
          <div key={section.title}>
            <div className="font-medium text-ink">{section.title}</div>
            <ul className="mt-1 list-disc space-y-1 ps-4 marker:text-ink-3">
              {section.items.map((item) => (
                <li key={item}>{item}</li>
              ))}
            </ul>
          </div>
        ))}
        {isCustomFirmwareEntry(build) && <CustomBuildAudit build={build} />}
      </div>
      {tech && (
        <div className="font-mono text-[12px] break-all text-ink-3">
          {build.version} · {build.chip}
        </div>
      )}
      <div className="flex flex-wrap gap-2 empty:hidden">
        {tech && build.sha256 && (
          <Button
            size="sm"
            variant="ghost"
            icon={Copy}
            onClick={async () => {
              if (await copyText(build.sha256!)) toast({ tone: "info", title: t("firmware.toastShaCopied") });
            }}
          >
            SHA-256 {build.sha256.slice(0, 8)}…
          </Button>
        )}
        {build.officialUrl && (
          <a className="btn btn-ghost btn-sm" href={build.officialUrl} target="_blank" rel="noreferrer">
            <ExternalLink size={14} /> {t(build.channel === "official" ? "fw.build.maker" : "fw.build.source")}
          </a>
        )}
      </div>
    </div>
  );
}
