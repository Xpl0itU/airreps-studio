import { useMemo, useRef } from "react";
import { Bluetooth } from "lucide-react";
import { ModelIcon } from "../components/Chipset";
import { Button, Card, ListCard, ListRow, Subpage } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { SUPPORTED_MODELS, type AirRepsModelSpec } from "../lib/models";
import { isIosHost, useSession } from "../session";
import { cx } from "../util";
import { IosAnswer } from "./IosAnswer";
import { useLookup } from "./lookup";
import { ComputerStep, NumberInput, makerName, useOpenGoal } from "./parts";
import { subjectOfModel, subjectOfSession, type Subject } from "./subject";
import { WhereToFindHint } from "./WhereToFind";

const GROUPS: Array<{ category: AirRepsModelSpec["category"]; title: MessageKey }> = [
  { category: "max", title: "help.check.group.max" },
  { category: "pro", title: "help.check.group.pro" },
  { category: "standard", title: "help.check.group.standard" },
];

function ModelList({ picked, onPick }: { picked: Subject | null; onPick: (s: Subject) => void }) {
  const { t } = useI18n();
  return (
    <div className="grid gap-4">
      {GROUPS.map(({ category, title }) => (
        <section key={category}>
          <h3 className="mb-2 px-1 text-[13px] font-medium text-ink-3">{t(title)}</h3>
          <ListCard>
            {SUPPORTED_MODELS.filter((m) => m.category === category).map((m) => (
              <ListRow
                key={m.id}
                title={
                  <span className="flex items-center gap-3">
                    <ModelIcon glyph={m.iconSvg} family={m.chipset} size={34} />
                    <span className="min-w-0">
                      <span className="block">{m.name}</span>
                      <span className="mt-1 block text-[13px] font-normal text-ink-3">{makerName(t, m.chipset)}</span>
                    </span>
                  </span>
                }
                trailing={
                  <span
                    aria-hidden
                    className={cx("dot", picked?.models.some((p) => p.id === m.id) ? "bg-coral" : "opacity-0")}
                  />
                }
                onClick={() => onPick(subjectOfModel(m))}
              />
            ))}
          </ListCard>
        </section>
      ))}
    </div>
  );
}

function ConnectOffer() {
  const { t } = useI18n();
  const openGoal = useOpenGoal();
  // Whoever reads this on the iPhone that refuses the earbuds gets no further on it.
  if (isIosHost()) {
    return (
      <Card>
        <ComputerStep hint={t("help.next.computerBody")} />
      </Card>
    );
  }
  return (
    <Card>
      <p className="mb-3.5 text-[14px] leading-relaxed text-ink-2">{t("help.next.connectBody")}</p>
      <Button variant="primary" icon={Bluetooth} onClick={() => openGoal("pair")}>
        {t("help.next.connect")}
      </Button>
    </Card>
  );
}

/** "Will my earbuds work with iOS 26 and 27?": a number, a model or the connected pair in, one answer out. */
export function CheckPage() {
  const { session, goUp } = useSession();
  const { t } = useI18n();
  const lookup = useLookup();
  const connected = useMemo(() => session && subjectOfSession(session), [session]);
  const subject = lookup.subject ?? connected;
  const answer = useRef<HTMLDivElement>(null);

  const pick = (s: Subject) => {
    lookup.pick(s);
    // The list is below the answer on phones.
    answer.current?.scrollIntoView({ block: "nearest" });
  };

  return (
    <Subpage title={t("help.check.title")} intro={t("help.check.intro")} onBack={goUp}>
      <div className="grid items-start gap-4 lg:grid-cols-[minmax(0,5fr)_minmax(0,6fr)] lg:grid-rows-[auto_1fr] lg:gap-6">
        <Card>
          <NumberInput value={lookup.number} example="152.6.23.50" onChange={lookup.type} />
          <WhereToFindHint />
        </Card>
        <div ref={answer} className="scroll-mt-20 lg:sticky lg:top-[88px] lg:col-start-2 lg:row-span-2 lg:row-start-1">
          {subject ? (
            <IosAnswer subject={subject} live={subject === connected} onPick={pick} />
          ) : (
            <ConnectOffer />
          )}
        </div>
        <div>
          <h2 className="mb-3 px-1 text-[16px] font-semibold tracking-[-0.015em]">
            {t(subject ? "help.check.other" : "help.check.pick")}
          </h2>
          <ModelList picked={lookup.subject} onPick={pick} />
        </div>
      </div>
    </Subpage>
  );
}
