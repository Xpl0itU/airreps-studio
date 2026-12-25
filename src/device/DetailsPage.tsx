import { BookOpen } from "lucide-react";
import { BLUETRUM_DOCS_URL } from "../components/BluetrumExtras";
import { ListCard, ListRow, SettingRow, Switch } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n, type I18nContextValue } from "../i18n";
import { YFY_NVKEY } from "../lib/yfy";
import type { Session } from "../session";
import { setTechNames, useTechNames } from "../techNames";
import { hex16 } from "../util";
import { FactList, FactRow } from "./facts";
import { modelLabel } from "./modelLabel";

interface Fact {
  label: string;
  value: string | null;
  tech?: string;
  copy?: boolean;
  /** Means nothing without protocol knowledge: shown with technical names only. */
  expert?: boolean;
}

function detailFacts(session: Session, t: I18nContextValue["t"]): Fact[] {
  const v = describeSession(session);
  const facts: Fact[] = [
    { label: t("device.details.model"), value: modelLabel(v, t) },
    { label: t("identity.firmware"), value: v.firmware, copy: true },
    { label: t("identity.chip"), value: v.chipLabel },
  ];
  switch (session.chipset) {
    case "yfy":
      facts.push(
        { label: t("identity.modelNumber"), value: v.modelNumber, tech: hex16(YFY_NVKEY.MODEL_NUMBER) },
        { label: t("identity.sdk"), value: v.sdk, copy: true },
        { label: t("identity.built"), value: v.buildDate },
      );
      break;
    case "huilian": {
      const { info } = session;
      facts.push(
        { label: t("identity.productModel"), value: info.productModel || null, tech: "0x04" },
        { label: t("identity.btAddress"), value: v.mac, tech: "0x06", copy: true },
        { label: t("identity.productType"), value: info.productType ? `0x${info.productType}` : null, tech: "0x08", expert: true },
      );
      break;
    }
    case "hr": {
      const { info } = session;
      facts.push(
        { label: t("identity.productModel"), value: info.productModel, tech: "PRO=" },
        { label: t("identity.manufacturer"), value: info.manufacturer, tech: "MANU=" },
        { label: t("identity.earbudHw"), value: info.hardwareVersion, tech: "HD=" },
        { label: t("identity.caseHw"), value: info.caseHardwareVersion, tech: "CHGHD=" },
        { label: t("identity.caseFw"), value: info.caseSoftwareVersion, tech: "CHGSF=" },
        { label: t("identity.otaVersion"), value: info.otaVersion, tech: "VER=", copy: true },
      );
      break;
    }
    case "bluetrum": {
      const { info } = session;
      const bands = (n: number) => t("bt.idBands", { n });
      facts.push(
        { label: t("identity.btAddress"), value: info.btAddress, tech: "EDR_ADDR", copy: true },
        { label: t("bt.idTwsLink"), value: v.linkGuessed ? null : t(v.linked ? "bt.twsLinked" : "bt.twsNotLinked"), tech: "DEV_CONNECT_STA" },
        {
          label: t("bt.idVersionCode"),
          value: info.fotVersionCode === null ? null : hex16(info.fotVersionCode),
          tech: "DEV_VER",
          expert: true,
        },
        {
          label: t("bt.idEqProtocol"),
          value: [
            info.eqCaps.protocolVersion === 1 ? "EQ1* · Q27" : "EQ0* · Q23",
            bands(info.eqCaps.maxBands),
            ...(info.eqCaps.ancEqSupported ? [t("bt.idAncEq")] : []),
          ].join(" · "),
          tech: "EQ?#",
          expert: true,
        },
        {
          label: t("bt.idDrc"),
          value: info.drcCaps ? `DR${info.drcCaps.protocolVersion}* · ${bands(info.drcCaps.bands)}` : t("common.notSupported"),
          tech: "DR?#",
          expert: true,
        },
        {
          label: t("bt.idDualBudOta"),
          value: info.fot && (info.fot.superTws ? "FOT_SUPER_TWS" : t("bt.idSingleBudOta")),
          tech: "DEV_FEATURE",
          expert: true,
        },
      );
      break;
    }
  }
  facts.push({ label: t("device.details.handshake"), value: v.verifiedLabel, expert: true });
  return facts;
}

export function DetailsPage({ session }: { session: Session }) {
  const { t } = useI18n();
  const tech = useTechNames();
  return (
    <>
      <FactList>
        {detailFacts(session, t)
          .filter((fact) => tech || !fact.expert)
          .map(({ label, value, tech: field, copy }) => (
            <FactRow key={label} label={label} value={value} tech={field} copy={copy ? value : null} />
          ))}
      </FactList>
      <div className="card list-card overflow-hidden">
        <SettingRow title={t("device.details.techTitle")} help={t("device.details.techBody")}>
          <Switch checked={tech} onChange={setTechNames} label={t("device.details.techTitle")} />
        </SettingRow>
      </div>
      {tech && session.chipset === "bluetrum" && (
        <ListCard>
          <ListRow icon={BookOpen} title={t("bt.idDocsLink")} href={BLUETRUM_DOCS_URL} />
        </ListCard>
      )}
    </>
  );
}
