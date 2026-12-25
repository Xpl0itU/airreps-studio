import { ChevronDown } from "lucide-react";
import { useId, useState } from "react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import type { CommunityFirmwareEntry } from "../lib/models";
import type { ChimePlayer } from "../useChimePlayer";
import { cx } from "../util";
import { BENEFIT_TEXT } from "./benefits";
import { BuildDetails } from "./BuildDetails";
import { buildLabel, groupBuilds, modelName, olderBase, splitVersion } from "./builds";
import { FirmwareAdvisories } from "./FirmwareAdvisories";

function BuildRow({
  build,
  chimes,
  installed,
  reported,
  locked,
  model,
  onChoose,
}: {
  build: CommunityFirmwareEntry;
  chimes: ChimePlayer;
  installed: boolean;
  /** Version on the connected earbuds, to warn about a step back. */
  reported: string | null;
  locked: boolean;
  /** The model it is for, in a list for more than one. */
  model: string | null;
  onChoose?: (build: CommunityFirmwareEntry) => void;
}) {
  const { t } = useI18n();
  const [open, setOpen] = useState(false);
  const detailsId = useId();
  const aboutId = useId();
  const name = buildLabel(build);
  const { code } = splitVersion(build.version);
  const older = olderBase(reported, build.version);
  return (
    <li className="px-4 py-3.5">
      <div className="flex items-start gap-3">
        <button
          type="button"
          aria-expanded={open}
          aria-controls={detailsId}
          onClick={() => setOpen((v) => !v)}
          className="min-h-11 min-w-0 flex-1 cursor-pointer text-start"
        >
          <span className="flex flex-wrap items-center gap-x-2 gap-y-1">
            <span className="font-mono text-[15px] leading-tight font-medium text-ink">{name}</span>
            {installed && <span className="badge badge-ok">{t("fw.build.installed")}</span>}
            {build.experimental && <span className="badge badge-warn">{t("firmware.badgeBeta")}</span>}
          </span>
          {model && <span className="mt-1 block text-[13px] leading-snug font-medium text-ink">{model}</span>}
          {code !== name && (
            <span className="mt-1 block font-mono text-[12px] leading-snug [overflow-wrap:anywhere] text-ink-3">{code}</span>
          )}
          <span id={aboutId} className="mt-1.5 block text-[13px] leading-snug text-ink-2">
            {build.benefits?.slice(0, 2).map((b) => (
              <span key={b} className="block">
                {t(BENEFIT_TEXT[b])}
              </span>
            ))}
          </span>
          <span className="mt-2 inline-flex items-center gap-1 text-[13px] font-medium text-teal">
            {t("fw.build.details")}
            <ChevronDown size={14} aria-hidden className={cx("transition-transform", open && "rotate-180")} />
          </span>
        </button>
        {onChoose && (
          <Button
            className="!h-11 flex-none"
            disabled={locked}
            aria-label={model ? t("fw.build.chooseFor", { name, model }) : t("fw.build.chooseName", { name })}
            aria-describedby={aboutId}
            onClick={() => onChoose(build)}
          >
            {t("fw.build.choose")}
          </Button>
        )}
      </div>
      <FirmwareAdvisories advisories={build.advisories} className="mt-2" />
      {older && <p className="mt-2 text-[12px] leading-snug text-warn">{t("fw.older.note", older)}</p>}
      <div id={detailsId} hidden={!open} className="pt-3">
        {open && <BuildDetails build={build} chimes={chimes} />}
      </div>
    </li>
  );
}

/** The catalog for one model: our pick, the maker's own, the rest, and the builds for testers. */
export function BuildList({
  builds,
  chimes,
  installedId = null,
  reported = null,
  locked = false,
  anyModel = false,
  onChoose,
}: {
  builds: CommunityFirmwareEntry[];
  chimes: ChimePlayer;
  installedId?: string | null;
  reported?: string | null;
  locked?: boolean;
  /** The model of the earbuds is not known: name it on every row, and recommend nothing. */
  anyModel?: boolean;
  /** Leave out to only look around, without earbuds. */
  onChoose?: (build: CommunityFirmwareEntry) => void;
}) {
  const { t } = useI18n();
  return (
    <div className="grid gap-5">
      {groupBuilds(builds, !anyModel).map((group) => (
        <section key={group.key}>
          <h2 className="mb-2 px-1 text-[14px] font-medium text-ink-2">{t(group.label)}</h2>
          <ul className={cx("card list-card divide-y divide-line overflow-hidden", group.key === "tester" && "!border-warn/30")}>
            {group.items.map((build) => (
              <BuildRow
                key={build.id}
                build={build}
                chimes={chimes}
                installed={build.id === installedId}
                reported={reported}
                locked={locked}
                model={anyModel ? modelName(build.modelId) : null}
                onChoose={onChoose}
              />
            ))}
          </ul>
        </section>
      ))}
    </div>
  );
}
