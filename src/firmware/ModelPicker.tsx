import { ChevronRight } from "lucide-react";
import { ModelIcon } from "../components/Chipset";
import { useI18n } from "../i18n";
import { SUPPORTED_MODELS } from "../lib/models";
import { buildsForModel } from "./builds";

/** The models that have builds, in the order of the catalog of models. */
const MODELS = SUPPORTED_MODELS.filter((m) => buildsForModel(m.id).length > 0);

/** Without earbuds: one question instead of a wall of version numbers. */
export function ModelPicker({ onPick }: { onPick: (modelId: string) => void }) {
  const { t } = useI18n();
  return (
    <section aria-labelledby="fw-which">
      <h1 id="fw-which" className="text-[20px] leading-tight font-semibold tracking-[-0.025em] lg:text-[26px]">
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
      </ul>
    </section>
  );
}
