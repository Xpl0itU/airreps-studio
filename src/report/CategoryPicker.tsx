import { useI18n } from "../i18n";
import { CATEGORY_UI } from "./categories";
import { REPORT_CATEGORIES, type ReportCategory } from "./schema";

export function CategoryPicker({
  value,
  onChange,
  missing,
  disabled,
}: {
  value: ReportCategory | null;
  onChange: (category: ReportCategory) => void;
  missing: boolean;
  disabled: boolean;
}) {
  const { t } = useI18n();
  return (
    <fieldset disabled={disabled}>
      <legend className="report-label">{t("report.categoryLabel")}</legend>
      {missing && (
        <p className="report-error" role="alert">
          {t("report.needCategory")}
        </p>
      )}
      <div className="report-cats mt-2.5" aria-invalid={missing || undefined}>
        {REPORT_CATEGORIES.map((id) => {
          const { icon: Icon, title, hint } = CATEGORY_UI[id];
          const checked = value === id;
          return (
            <label key={id} className="report-cat">
              <input
                type="radio"
                name="report-category"
                value={id}
                checked={checked}
                data-autofocus={checked || (!value && id === REPORT_CATEGORIES[0]) || undefined}
                onChange={() => onChange(id)}
              />
              <span className="report-cat-icon">
                <Icon size={16} />
              </span>
              <span className="min-w-0">
                <span className="report-cat-title block">{t(title)}</span>
                <span className="report-cat-hint">{t(hint)}</span>
              </span>
            </label>
          );
        })}
      </div>
    </fieldset>
  );
}
