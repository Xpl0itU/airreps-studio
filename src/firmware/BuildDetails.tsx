import { Copy, ExternalLink } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { notesOf } from "../lib/buildNotes";
import type { CommunityFirmwareEntry } from "../lib/models";
import { useSession } from "../session";
import { useTechNames } from "../techNames";
import type { ChimePlayer } from "../useChimePlayer";
import { copyText } from "../util";
import { BuildBenefits } from "./BuildBenefits";
import { ChimeAudition } from "./ChimeAudition";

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
  const { notes, features, releaseNotes } = notesOf(build);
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
