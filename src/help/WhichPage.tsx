import { useMemo } from "react";
import { AppWindow, HardDriveDownload, MonitorSmartphone, Smartphone } from "lucide-react";
import { CHIP_THEME } from "../components/Chipset";
import { Card, ListCard, ListRow, Subpage } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { deriveCapabilities, type CapabilityId } from "../lib/capabilities";
import type { CommunityFirmwareEntry } from "../lib/models";
import { useSession } from "../session";
import { cx } from "../util";
import { SESSION_CHIPSET, buildName, buildsFor, heldBackFor, isFallback } from "./builds";
import { iosVerdict } from "./iosPairing";
import { verdictTitle } from "./IosAnswer";
import { useLookup } from "./lookup";
import { NumberInput, SubjectHead, Ticks, makerName } from "./parts";
import { numberOf, subjectOfSession, type Subject } from "./subject";

const CAN: Partial<Record<CapabilityId, MessageKey>> = {
  noise: "help.can.noise",
  gestures: "help.can.gestures",
  eq: "help.can.eq",
  popup: "help.can.popup",
  findMe: "help.can.findMe",
  firmware: "help.can.firmware",
};

/** What Studio can do with these earbuds. When the number fits two models: with either of them. */
function abilities({ maker, models }: Subject): MessageKey[] {
  const chipset = SESSION_CHIPSET[maker];
  const perModel = models.map((model) =>
    deriveCapabilities({ chipset, model }).flatMap((c) => (c.available && CAN[c.id] ? [c.id] : [])),
  );
  const [first = [], ...rest] = perModel;
  return first
    .filter((id) => rest.every((ids) => ids.includes(id)))
    .map((id) => (id === "eq" && maker === "huilian" ? "help.can.eqSome" : CAN[id]!));
}

type BuildState = "recommended" | "experimental" | "test" | "held";
const STATE: Record<BuildState, { cls: string; key: MessageKey }> = {
  recommended: { cls: "badge-ok", key: "help.badge.recommended" },
  experimental: { cls: "badge-warn", key: "help.badge.experimental" },
  test: { cls: "badge-warn", key: "help.badge.test" },
  held: { cls: "", key: "help.badge.held" },
};

function stateOf(f: CommunityFirmwareEntry): BuildState | null {
  if (f.tester) return "test";
  if (f.experimental) return "experimental";
  return f.recommended ? "recommended" : null;
}

/** Community builds, finished ones first. The same pack for two product codes counts once. */
function buildLines(s: Subject): Array<{ name: string; state: BuildState | null }> {
  const offered = buildsFor(s).filter((f) => !isFallback(f));
  const rank = (state: BuildState | null) => ["recommended", null, "experimental", "test", "held"].indexOf(state);
  const lines = [
    ...offered.map((f) => ({ name: buildName(f), state: stateOf(f) })),
    ...heldBackFor(s).map((f) => ({ name: buildName(f), state: "held" as const })),
  ];
  return lines
    .filter((l, i) => lines.findIndex((o) => o.name === l.name && o.state === l.state) === i)
    .sort((a, b) => rank(a.state) - rank(b.state));
}

function Builds({ subject }: { subject: Subject }) {
  const { t } = useI18n();
  const lines = buildLines(subject);
  if (lines.length === 0) {
    return <p className="text-[13.5px] leading-snug text-ink-3">{t("help.which.noBuilds")}</p>;
  }
  return (
    <>
      <ul className="grid gap-2.5">
        {lines.map(({ name, state }) => (
          <li key={name + state} className="flex flex-wrap items-center justify-between gap-x-3 gap-y-1 text-[14px]">
            <span className="min-w-0">{name}</span>
            {state && <span className={cx("badge", STATE[state].cls)}>{t(STATE[state].key)}</span>}
          </li>
        ))}
      </ul>
      {lines.some((l) => l.state === "held") && (
        <p className="mt-3 text-[13px] leading-snug text-ink-3">{t("help.which.heldBody")}</p>
      )}
    </>
  );
}

function Result({ subject, live }: { subject: Subject; live: boolean }) {
  const { setTab } = useSession();
  const { t } = useI18n();
  const can = abilities(subject);
  const maker = makerName(t, subject.maker);
  // Bluetrum has no phone app of its own.
  const app = subject.maker === "bluetrum" ? null : CHIP_THEME[subject.maker].app;
  return (
    <div className="grid gap-3 sm:gap-4" aria-live="polite">
      <Card>
        <SubjectHead subject={subject} over={t(live ? "help.which.connected" : "help.which.you")} />
        <p className="mt-4 text-[14px] leading-relaxed text-ink-2">
          {app ? t("help.which.madeByApp", { maker, app }) : t("help.which.madeBy", { maker })}{" "}
          {!live && numberOf(subject) && t("help.which.sure")}
        </p>
        <div className="divider my-5" />
        {can.length > 0 ? (
          <>
            <h2 className="mb-3 text-[14px] font-medium">{t("help.which.can")}</h2>
            <Ticks items={can.map((key) => t(key))} />
          </>
        ) : (
          <p className="text-[14px] leading-relaxed text-ink-2">{t("help.which.cantSay")}</p>
        )}
      </Card>
      <ListCard>
        <ListRow
          icon={Smartphone}
          title={t("help.which.ios")}
          sub={t(verdictTitle(iosVerdict(subject)))}
          onClick={() => setTab("help", "iphone")}
        />
        <ListRow
          icon={HardDriveDownload}
          title={t("help.which.builds")}
          sub={t("help.which.buildsSub")}
          onClick={() => setTab("firmware")}
        />
        <div className="pt-1 pe-4 pb-4 ps-[63px]">
          <Builds subject={subject} />
        </div>
      </ListCard>
    </div>
  );
}

function WhereToFind() {
  const { t } = useI18n();
  return (
    <section>
      <h2 className="mb-3 px-1 text-[16px] font-semibold tracking-[-0.015em]">{t("help.where.title")}</h2>
      <ListCard>
        <ListRow icon={MonitorSmartphone} title={t("help.where.studio")} sub={t("help.where.studioBody")} />
        <ListRow
          icon={AppWindow}
          title={t("help.where.app")}
          sub={t("help.where.appBody", { example: "31.6.505.190" })}
        />
        <ListRow icon={Smartphone} title={t("help.where.iphone")} sub={t("help.where.iphoneBody")} />
      </ListCard>
    </section>
  );
}

/** "Which AirReps do I have?": a firmware number in, model, maker and what is possible out. */
export function WhichPage() {
  const { session, goUp } = useSession();
  const { t } = useI18n();
  const lookup = useLookup();
  const connected = useMemo(() => session && subjectOfSession(session), [session]);
  const subject = lookup.subject ?? connected;
  return (
    <Subpage title={t("help.which.title")} intro={t("help.which.intro")} onBack={goUp}>
      <div className="grid items-start gap-4 lg:grid-cols-[minmax(0,5fr)_minmax(0,6fr)] lg:grid-rows-[auto_1fr] lg:gap-6">
        <Card>
          <NumberInput value={lookup.number} example="310.1.865.10" onChange={lookup.type} />
        </Card>
        {subject && (
          <div className="lg:col-start-2 lg:row-span-2 lg:row-start-1">
            <Result subject={subject} live={subject === connected} />
          </div>
        )}
        <WhereToFind />
      </div>
    </Subpage>
  );
}
