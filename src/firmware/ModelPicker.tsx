import { Bluetooth, ChevronDown, ChevronRight, CircleHelp, FileSearch } from "lucide-react";
import { useId, useState } from "react";
import { ModelIcon } from "../components/Chipset";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { SUPPORTED_MODELS } from "../lib/models";
import { useSession } from "../session";
import { cx } from "../util";
import { buildsForModel } from "./builds";

/** The models that have builds, in the order of the catalog of models. */
const MODELS = SUPPORTED_MODELS.filter((m) => buildsForModel(m.id).length > 0);

/** Without earbuds: one question instead of a wall of version numbers. */
export function ModelPicker({ onPick, onFile }: { onPick: (modelId: string) => void; onFile: () => void }) {
  const { t } = useI18n();
  const { setTab } = useSession();
  const [other, setOther] = useState(false);
  const otherId = useId();
  return (
    <section aria-labelledby="fw-which">
      <h1 id="fw-which" tabIndex={-1} className="text-[20px] leading-tight font-semibold tracking-[-0.025em] outline-none lg:text-[26px]">
        {t("fw.models.title")}
      </h1>
      <p className="mt-1.5 max-w-[62ch] text-[14px] leading-relaxed text-ink-2">{t("fw.models.body")}</p>
      <ul className="mt-4 grid grid-cols-1 gap-2.5 sm:grid-cols-2 sm:gap-3 lg:grid-cols-3">
        {MODELS.map((m) => (
          <li key={m.id}>
            <button
              type="button"
              onClick={() => onPick(m.id)}
              className="card flex h-full w-full cursor-pointer items-center gap-3.5 p-3.5 text-start transition-colors hover:border-line-strong"
            >
              <ModelIcon glyph={m.iconSvg} family={m.chipset} size={52} logo />
              <span className="min-w-0 flex-1 text-[15px] leading-tight font-medium text-ink">{m.name}</span>
              <ChevronRight size={16} aria-hidden className="flex-none text-ink-3 rtl:rotate-180" />
            </button>
          </li>
        ))}
        <li>
          <button
            type="button"
            aria-expanded={other}
            aria-controls={otherId}
            onClick={() => setOther((v) => !v)}
            className="card flex h-full min-h-[80px] w-full cursor-pointer items-center gap-3.5 p-3.5 text-start transition-colors hover:border-line-strong"
          >
            <span className="grid size-[52px] flex-none place-items-center text-ink-3">
              <CircleHelp size={24} aria-hidden />
            </span>
            <span className="min-w-0 flex-1 text-[15px] leading-tight font-medium text-ink">{t("fw.models.other")}</span>
            <ChevronDown size={16} aria-hidden className={cx("flex-none text-ink-3 transition-transform", other && "rotate-180")} />
          </button>
        </li>
      </ul>
      <div id={otherId} hidden={!other} className="card mt-3 p-4 sm:p-6">
        <p className="max-w-[62ch] text-[14px] leading-relaxed text-ink-2">{t("fw.models.otherBody")}</p>
        <div className="mt-3.5 flex flex-wrap gap-2.5">
          <Button variant="primary" icon={Bluetooth} onClick={() => setTab("home")}>
            {t("connect.connectEarbuds")}
          </Button>
          <Button onClick={() => setTab("help", "which")}>{t("help.which.title")}</Button>
        </div>
      </div>
      <Button variant="ghost" icon={FileSearch} className="-ms-3 mt-3" onClick={onFile}>
        {t("fw.look.title")}
      </Button>
    </section>
  );
}
