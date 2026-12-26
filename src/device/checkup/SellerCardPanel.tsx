import { useEffect, useState } from "react";
import { Segmented, SettingRow, Switch } from "../../components/ui";
import { describeSession } from "../../deviceView";
import { loadLocale, translate, useI18n, type Locale, type MessageKey } from "../../i18n";
import { localeInfo } from "../../i18n/locales";
import type { TextParams } from "../../i18n/format";
import type { Session } from "../../session";
import { PictureCard } from "../PictureCard";
import { drawSellerCard } from "./drawSellerCard";
import { sellerCard, sellerCardText } from "./report";
import type { Case, Result } from "./rules";
import type { Changed } from "./store";

/** Most sellers read Chinese, the others get English. */
const SELLER_LOCALES: readonly Locale[] = ["zh", "en"];

/** The check as a picture or text for the seller, in the seller's language. */
export function SellerCardPanel({
  session,
  checked,
  result,
  changed,
  at,
}: {
  session: Session;
  checked: Case;
  result: Result;
  changed: readonly Changed[];
  at: number;
}) {
  const { t, locale } = useI18n();
  const [lang, setLang] = useState<Locale>(locale);
  const [ready, setReady] = useState<Locale>(locale);
  // Off every time: the seller may need it, a chat group does not.
  const [showSerial, setShowSerial] = useState(false);

  useEffect(() => {
    let cancelled = false;
    loadLocale(lang)
      .then(() => !cancelled && setReady(lang))
      .catch(() => !cancelled && setLang(ready));
    return () => {
      cancelled = true;
    };
  }, [lang, ready]);

  const view = describeSession(session);
  const say = (key: MessageKey, params?: TextParams) => translate(ready, key, params);
  const card = sellerCard(view, checked, result, changed, { showSerial, when: new Date(at), locale: ready }, say);
  const languages = [...new Set([locale, ...SELLER_LOCALES])];
  return (
    <section className="card p-4 sm:p-5">
      <h2 className="text-[15px] font-semibold">{t("check.card.title")}</h2>
      <p className="mt-1 mb-4 text-[13.5px] leading-relaxed text-ink-3">{t("check.card.desc")}</p>
      <div className="mb-3">
        <Segmented
          label={t("check.card.language")}
          value={lang}
          options={languages.map((id) => ({ value: id, label: localeInfo(id).name }))}
          onChange={setLang}
        />
      </div>
      <PictureCard text={sellerCardText(card)} draw={() => drawSellerCard(card)} fileName={card.fileName} />
      {view.serial && (
        <div className="-mx-4 mt-3 border-t border-line sm:-mx-5">
          <SettingRow title={t("qc.serialTitle")} help={t("qc.serialHelp")}>
            <Switch checked={showSerial} onChange={setShowSerial} label={t("qc.serialTitle")} />
          </SettingRow>
        </div>
      )}
    </section>
  );
}
