import { ArrowLeftRight, Check, FileDown, MessageCircleQuestion, RotateCw, Send, TriangleAlert, Volume2 } from "lucide-react";
import { useEffect, type ReactNode } from "react";
import { Button, Card } from "../../components/ui";
import { useI18n, type MessageKey } from "../../i18n";
import { isTwoDevicesBuild } from "../../lib/testBuild";
import { ROUND_IDS, devicesNow, productIdText, type DeviceState, type Player, type Round } from "../../lib/twoDevices";
import { keepScreenAwake } from "../../lib/wakeLock";
import { openReport } from "../../report/store";
import { asYfy, useSession, type YfySession } from "../../session";
import { Choice } from "./Choice";
import { saveBytes } from "./dumpFiles";
import { clockTime } from "./measurement";
import {
  HEARD,
  askTwoDevices,
  chooseRound,
  hasOtherSwitches,
  measured,
  meetTwoDevices,
  sayHeard,
  sendRoundAgain,
  useTwoDevices,
  type Heard,
} from "./twoDevicesStore";

/** Only for earbuds with the one test build that measures this. Nobody else sees any of it. */
export function TwoDevicesPanel() {
  const { session } = useSession();
  if (session?.chipset !== "yfy" || !isTwoDevicesBuild(session.info.firmwareVersion)) return null;
  return <TwoDevicesTest key={session.id} session={asYfy(session)} />;
}

const ROUND_TEXT: Record<Round, { title: MessageKey; help: MessageKey }> = {
  1: { title: "lab.two.round1", help: "lab.two.round1Help" },
  2: { title: "lab.two.round2", help: "lab.two.round2Help" },
  3: { title: "lab.two.round3", help: "lab.two.round3Help" },
  4: { title: "lab.two.round4", help: "lab.two.round4Help" },
};
const HEARD_TEXT: Record<Heard, MessageKey> = {
  good: "lab.two.heard.good",
  noPause: "lab.two.heard.noPause",
  late: "lab.two.heard.late",
  silent: "lab.two.heard.silent",
  oneSide: "lab.two.heard.oneSide",
};
const PLAYER_TEXT: Record<Player, MessageKey> = {
  playing: "lab.two.playing",
  paused: "lab.two.paused",
  stopped: "lab.two.stopped",
  unknown: "lab.two.unknown",
};

function TwoDevicesTest({ session }: { session: YfySession }) {
  const { act } = useSession();
  const { t } = useI18n();
  const { round, sending, listening } = useTwoDevices(session);
  const running = round !== null;

  // Without a toast when nothing comes back: nobody has asked for anything yet.
  useEffect(() => {
    if (listening) void meetTwoDevices(session).catch(() => {});
  }, [session, listening]);
  // The connection ends when the screen goes off, and the lines with it.
  useEffect(() => (running ? keepScreenAwake() : undefined), [running]);

  return (
    <Card icon={ArrowLeftRight} title={t("lab.two.title")} tech="0x2100 · 0F 21 / 0D 44" bodyClassName="wrap-buttons">
      <p className="max-w-[72ch] text-[13.5px] leading-relaxed text-ink-2">{t("lab.two.intro")}</p>
      <div className="mt-5 grid grid-cols-1 gap-x-10 gap-y-6 lg:grid-cols-2">
        <div className="grid min-w-0 grid-cols-1 content-start gap-6">
          <Part title={t("lab.two.choose")} help={t("lab.two.chooseHelp")}>
            <div role="radiogroup" aria-label={t("lab.two.choose")} className="grid gap-2">
              {ROUND_IDS.map((id) => (
                <Choice
                  key={id}
                  type="radio"
                  name="two-devices-round"
                  title={t(ROUND_TEXT[id].title)}
                  checked={(sending ?? round) === id}
                  onChange={() => void act("twoRound", () => chooseRound(session, id))}
                >
                  {t(ROUND_TEXT[id].help)}
                </Choice>
              ))}
            </div>
          </Part>
          <Part title={t("lab.two.steps")}>
            <ol className="grid gap-2.5 text-[13.5px] leading-relaxed text-ink-2">
              {[
                t("lab.two.step1"),
                t("lab.two.step2"),
                t("lab.two.step3"),
                t("lab.two.step4"),
                t("lab.two.step5", { button: t("lab.nod.ask") }),
              ].map((step, i) => (
                <li key={i} className="flex gap-3">
                  <span aria-hidden className="w-4 flex-none text-end font-mono text-ink-3 tabular">
                    {i + 1}
                  </span>
                  <span className="min-w-0">{step}</span>
                </li>
              ))}
            </ol>
          </Part>
        </div>
        <div className="grid min-w-0 grid-cols-1 content-start gap-6">
          <HeardButtons session={session} />
          <Says session={session} />
          <Recorded session={session} />
        </div>
      </div>
    </Card>
  );
}

function Part({ title, help, children }: { title: string; help?: string; children: ReactNode }) {
  return (
    <section className="grid min-w-0 grid-cols-1 gap-3">
      <div>
        <h3 className="text-[15px] font-medium text-ink">{title}</h3>
        {help && <p className="mt-1 text-[13px] leading-relaxed text-ink-3">{help}</p>}
      </div>
      {children}
    </section>
  );
}

function HeardButtons({ session }: { session: YfySession }) {
  const { act, pending } = useSession();
  const { t } = useI18n();
  const { heard } = useTwoDevices(session);
  return (
    <Part title={t("lab.two.heard")} help={t("lab.two.heardHelp", { button: t(HEARD_TEXT.oneSide) })}>
      <div className="grid grid-cols-1 gap-2 sm:grid-cols-2">
        {(Object.keys(HEARD) as Heard[]).map((what) => (
          <Button
            key={what}
            data-heard={what}
            className={what === "oneSide" ? "min-h-11 sm:col-span-2" : "min-h-11"}
            loading={pending[`two.${what}`]}
            onClick={() => void act(`two.${what}`, () => sayHeard(session, what))}
          >
            {t(HEARD_TEXT[what])}
          </Button>
        ))}
      </div>
      {/* Always there, so that nothing below it moves under the finger. */}
      <p role="status" className="flex min-h-5 gap-2 text-[13px] leading-5 text-ink-2">
        {heard && (
          <>
            <Check size={15} aria-hidden className="mt-0.5 flex-none text-ok" />
            <span className="min-w-0">
              {t("lab.two.noted", { time: clockTime(heard.at), what: t(HEARD_TEXT[heard.what]) })}
            </span>
          </>
        )}
      </p>
    </Part>
  );
}

function Notice({ tone, children }: { tone: "warn" | "bad"; children: ReactNode }) {
  return (
    <p className={`notice notice-${tone}`}>
      <TriangleAlert size={17} aria-hidden className="mt-0.5 flex-none" />
      <span className="min-w-0">{children}</span>
    </p>
  );
}

function Says({ session }: { session: YfySession }) {
  const { act, pending } = useSession();
  const { t } = useI18n();
  const now = useTwoDevices(session);
  const { last, round, apart, sentAgain, products } = now;
  const others = hasOtherSwitches(now);
  const again = t("lab.two.again");
  const device = (n: number) => (n ? t("lab.two.device", { n }) : t("lab.two.noDevice"));
  const onOff = (on: boolean) => t(on ? "controls2.on" : "common.off");
  return (
    <div className="well grid grid-cols-1 gap-3 p-4">
      <div className="flex flex-wrap items-baseline justify-between gap-x-4">
        <h3 className="text-[14px] font-medium text-ink">{t("lab.two.says")}</h3>
        {last && <span className="font-mono text-[12px] text-ink-3 tabular">{clockTime(last.at)}</span>}
      </div>
      <div aria-live="polite" className="grid gap-2 empty:hidden">
        {apart && <Notice tone="bad">{t("lab.two.apart", { button: t(HEARD_TEXT.oneSide) })}</Notice>}
        {others && round && <Notice tone="warn">{t("lab.two.others", { round, button: again })}</Notice>}
        {!others && sentAgain && round && (
          <Notice tone="warn">{t("lab.two.sentAgain", { round, time: clockTime(sentAgain) })}</Notice>
        )}
      </div>
      {last ? (
        <dl className="grid gap-2 text-[13.5px] leading-snug">
          {devicesNow(last.line).map((state, i) =>
            state.connected ? (
              <DeviceRow
                key={i}
                name={device(i + 1)}
                productId={products[i]}
                state={state}
                heard={last.line.hasSound === i + 1}
              />
            ) : null,
          )}
          <Row name={t("lab.two.sound")}>{device(last.line.hasSound)}</Row>
          <Row name={t("lab.two.otherEarbud")}>{device(last.line.otherFollows)}</Row>
          <Row name={t("lab.two.changeA")}>{onOff(last.line.switches.a)}</Row>
          <Row name={t("lab.two.changeB")}>{onOff(last.line.switches.b)}</Row>
        </dl>
      ) : (
        <p className="text-[13.5px] text-ink-2">{t("lab.nod.none")}</p>
      )}
      <div className="flex flex-wrap gap-2.5">
        <Button
          icon={MessageCircleQuestion}
          className="min-h-10 grow"
          loading={pending.twoAsk}
          onClick={() => void act("twoAsk", () => askTwoDevices(session))}
        >
          {t("lab.nod.ask")}
        </Button>
        {round && (
          <Button
            icon={RotateCw}
            className="min-h-10 grow"
            loading={pending.twoAgain}
            onClick={() => void act("twoAgain", () => sendRoundAgain(session))}
          >
            {again}
          </Button>
        )}
      </div>
    </div>
  );
}

function Row({ name, children }: { name: ReactNode; children: ReactNode }) {
  return (
    <div className="flex flex-wrap justify-between gap-x-4">
      <dt className="text-ink-3">{name}</dt>
      <dd className="text-ink">{children}</dd>
    </div>
  );
}

function DeviceRow({ name, productId, state, heard }: { name: string; productId: number; state: DeviceState; heard: boolean }) {
  const { t } = useI18n();
  const words = [t(PLAYER_TEXT[state.player]), state.open && t("lab.two.open"), state.waits && t("lab.two.waits")];
  return (
    <Row
      name={
        <span className="inline-flex flex-wrap items-center gap-x-2">
          {name}
          {productId > 0 && <span className="font-mono text-[12px]">{productIdText(productId)}</span>}
          {heard && <Volume2 size={15} aria-hidden className="text-teal" />}
        </span>
      }
    >
      {words.filter(Boolean).join(", ")}
    </Row>
  );
}

function Recorded({ session }: { session: YfySession }) {
  const { t } = useI18n();
  const { lines, lost, rounds } = useTwoDevices(session);
  const list = rounds.join(", ");
  const save = () => {
    const file = measured();
    if (!file) return;
    const stamp = new Date().toISOString().slice(0, 16).replace(/[-:]/g, "").replace("T", "-");
    saveBytes(new TextEncoder().encode(file.text), `airreps-two-devices-${stamp}.txt`);
  };
  return (
    <Part title={t("lab.two.recorded")} help={t("lab.two.recordedHelp")}>
      <p data-two-lines={lines} className="text-[13.5px] text-ink-2 tabular">
        {t("lab.two.count", { n: lines, lost, rounds: list || t("lab.two.noRound") })}
      </p>
      <div className="flex flex-wrap gap-2.5">
        <Button icon={FileDown} className="min-h-10 grow" disabled={!lines} onClick={save}>
          {t("lab.two.save")}
        </Button>
        <Button
          variant="primary"
          icon={Send}
          className="min-h-10 grow"
          disabled={!lines}
          onClick={() =>
            openReport({ source: "two-devices", category: "sound", description: t("lab.two.report", { rounds: list || t("lab.two.noRound") }) })
          }
        >
          {t("lab.two.send")}
        </Button>
      </div>
    </Part>
  );
}
