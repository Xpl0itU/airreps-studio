import { useEffect, useMemo, useRef, useState } from "react";
import { FileAudio, Pause, Play, Undo2 } from "lucide-react";
import { MiniCurve } from "../components/EqGraph";
import { Button, ProgressBar, Segmented, type SegOption } from "../components/ui";
import { useI18n } from "../i18n";
import { renderReferenceLoop } from "../lib/audioBench";
import { closestPreset } from "../lib/eqMatch";
import {
  DEFAULT_ROUNDS,
  answerRound,
  createSearch,
  finalBands,
  loudnessMatchDb,
  planRound,
  type Pick,
  type RoundPlan,
  type SoundSearch,
} from "../lib/findMySound";
import {
  AbPlayer,
  AudioFileTooLongError,
  audioSupported,
  measureLoudnessDb,
  type AbSide,
} from "../lib/listeningAudio";
import { createDefaultBands, type EqBand } from "../lib/peq";
import { StudioError, textOf } from "../lib/say";
import { cx } from "../util";
import { useAskBeforeClosing } from "./dialogs";
import { GALLERY } from "./gallery";

type SourceKind = "reference" | "file";
type Phase = "setup" | "rounds" | "result";

const FLAT = createDefaultBands();

/** So long the answers rest after each one: the second tap of a double tap is not an answer. */
const REST_MS = 500;
const NOTHING_HEARD: Record<AbSide, boolean> = { a: false, b: false };

/** Closer than this in shape and the owner may as well know the ready-made sound's name. */
const ALIKE_DB = 1.5;

/** "Find my sound": ten times A or B, and a curve comes out. */
export function FindMySound({ onUse }: { onUse: (bands: EqBand[]) => void }) {
  const { t } = useI18n();
  const supported = useMemo(() => audioSupported(), []);
  const player = useRef<AbPlayer | null>(null);
  const fileRef = useRef<HTMLInputElement | null>(null);
  const refBuffer = useRef<AudioBuffer | null>(null);
  /** The clip the current session plays. */
  const activeBuffer = useRef<AudioBuffer | null>(null);
  const flatLoudness = useRef(new WeakMap<AudioBuffer, Promise<number | null>>());

  const [kind, setKind] = useState<SourceKind>("reference");
  const [fileBuffer, setFileBuffer] = useState<AudioBuffer | null>(null);
  const [fileName, setFileName] = useState<string | null>(null);
  const [error, setError] = useState<unknown>(null);
  const [loading, setLoading] = useState(false);
  const [phase, setPhase] = useState<Phase>("setup");
  const [search, setSearch] = useState<SoundSearch>(() => createSearch(DEFAULT_ROUNDS));
  const [plan, setPlan] = useState<RoundPlan | null>(null);
  const [playing, setPlaying] = useState(false);
  const [side, setSide] = useState<AbSide>("a");
  /** Which versions of this round were played: an answer is worth something after both. */
  const [heard, setHeard] = useState(NOTHING_HEARD);
  const [resting, setResting] = useState(false);
  const question = useRef<HTMLHeadingElement>(null);
  /** The rounds before this one, to go back to. */
  const [past, setPast] = useState<Array<{ search: SoundSearch; plan: RoundPlan }>>([]);

  const getPlayer = () => (player.current ??= new AbPlayer());

  useEffect(() => () => player.current?.dispose(), []);

  const asking = useAskBeforeClosing(phase === "setup" || !past.length ? null : phase === "result" ? "sound" : "answers");
  useEffect(() => {
    // `playing` stays as it was, to go on afterwards.
    if (asking) player.current?.stop();
    else if (playing) player.current?.play();
  }, [asking]);

  useEffect(() => {
    if (playing) setHeard((was) => (was[side] ? was : { ...was, [side]: true }));
  }, [playing, side, plan]);

  useEffect(() => {
    // The button that was used can't be pressed for now and would drop the keyboard focus.
    const at = document.activeElement;
    if (at === document.body || (at instanceof HTMLButtonElement && at.disabled)) question.current?.focus();
  }, [plan]);

  useEffect(() => {
    if (!resting) return;
    const timer = window.setTimeout(() => setResting(false), REST_MS);
    return () => window.clearTimeout(timer);
  }, [resting, plan]);

  const result = useMemo(() => finalBands(search), [search]);

  // Load the current round's variants (or the result vs. flat) into the two chains.
  // Loudness: start from the spectral estimate, then refine by rendering a few seconds
  // of the actual clip through each variant offline and matching K-weighted RMS.
  useEffect(() => {
    const p = player.current;
    if (!p) return;
    let pair: [EqBand[], EqBand[]] | null = null;
    if (phase === "rounds" && plan) {
      const low = createDefaultBands(plan.lowGains);
      const high = createDefaultBands(plan.highGains);
      pair = plan.aIsLow ? [low, high] : [high, low];
    } else if (phase === "result") {
      pair = [result, FLAT];
    }
    if (!pair) return;
    const [a, b] = pair;
    p.setVariant("a", a, loudnessMatchDb(a));
    p.setVariant("b", b, loudnessMatchDb(b));
    const buf = activeBuffer.current;
    if (!buf) return;
    let live = true;
    let flat = flatLoudness.current.get(buf);
    if (!flat) {
      flat = measureLoudnessDb(buf, FLAT);
      flatLoudness.current.set(buf, flat);
    }
    void Promise.all([flat, measureLoudnessDb(buf, a), measureLoudnessDb(buf, b)])
      .then(([ref, la, lb]) => {
        if (!live || ref === null || la === null || lb === null) return;
        const trim = (l: number) => Math.max(-12, Math.min(12, ref - l));
        p.setVariant("a", a, trim(la));
        p.setVariant("b", b, trim(lb));
      })
      .catch(() => undefined);
    return () => {
      live = false;
    };
  }, [phase, plan, result]);

  const sourceOptions: SegOption<SourceKind>[] = [
    { value: "reference", label: t("sound.find.sourceStudio") },
    { value: "file", label: t("sound.find.sourceFile") },
  ];

  const loadSource = async (): Promise<AudioBuffer | null> => {
    if (kind === "file") return fileBuffer;
    if (!refBuffer.current) {
      refBuffer.current = await renderReferenceLoop(2, getPlayer().context.sampleRate);
    }
    return refBuffer.current;
  };

  const togglePlay = () => {
    const p = getPlayer();
    if (p.playing) {
      p.stop();
      setPlaying(false);
    } else {
      p.play();
      setPlaying(p.playing);
    }
  };

  const choose = (s: AbSide) => {
    getPlayer().select(s);
    setSide(s);
    if (!getPlayer().playing) {
      getPlayer().play();
      setPlaying(getPlayer().playing);
    }
  };

  const start = async () => {
    setError(null);
    setLoading(true);
    try {
      const buf = await loadSource();
      if (!buf) throw new StudioError("sound.errNoAudio");
      const p = getPlayer();
      p.setBuffer(buf);
      activeBuffer.current = buf;
      setPast([]);
      showRound(createSearch(DEFAULT_ROUNDS));
      p.play();
      setPlaying(p.playing);
    } catch (e) {
      setError(e);
    } finally {
      setLoading(false);
    }
  };

  /** Shows a round from its start, or the result after the last one. */
  const showRound = (next: SoundSearch, round = planRound(next)) => {
    setSearch(next);
    setPlan(round);
    setPhase(round ? "rounds" : "result");
    setHeard(NOTHING_HEARD);
    setResting(true);
    getPlayer().select("a");
    setSide("a");
  };

  const pick = (choice: Pick) => {
    if (!plan) return;
    setPast([...past, { search, plan }]);
    showRound(answerRound(search, plan, choice));
  };

  const goBack = () => {
    const last = past.at(-1);
    if (!last) return;
    setPast(past.slice(0, -1));
    showRound(last.search, last.plan);
  };

  const again = () => {
    player.current?.stop();
    setPlaying(false);
    setPlan(null);
    setPhase("setup");
  };

  const pickFile = async (file: File) => {
    setError(null);
    setLoading(true);
    try {
      setFileBuffer(await getPlayer().decodeFile(file));
      setFileName(file.name);
    } catch (e) {
      setFileBuffer(null);
      setFileName(null);
      setError(new StudioError(e instanceof AudioFileTooLongError ? "sound.find.fileTooLong" : "sound.find.fileUnreadable"));
    } finally {
      setLoading(false);
    }
  };

  const sideButton = (s: AbSide, label: string) => {
    const on = side === s && playing;
    return (
      <button
        type="button"
        aria-pressed={on}
        onClick={() => choose(s)}
        className={cx(
          "flex min-h-28 flex-1 flex-col items-center justify-center gap-1.5 rounded-2xl border px-2 py-4 transition-colors",
          on ? "border-coral/60 bg-coral/12 text-ink" : "border-line-strong bg-raised/60 text-ink-2 hover:text-ink",
        )}
      >
        <span className="text-[24px] leading-none font-semibold">{label}</span>
        <span className="text-[12.5px] text-ink-3">{t(on ? "sound.playing" : "sound.find.tap")}</span>
      </button>
    );
  };

  const playButton = (
    <Button variant="ghost" icon={playing ? Pause : Play} className="!h-11" onClick={togglePlay}>
      {t(playing ? "common.stop" : "sound.listen")}
    </Button>
  );

  const backButton = past.length > 0 && (
    <Button variant="ghost" icon={Undo2} className="!h-11" onClick={goBack}>
      {t("sound.find.back")}
    </Button>
  );

  if (phase === "rounds" && plan) {
    const ready = heard.a && heard.b && !resting;
    return (
      <>
        <ProgressBar percent={(plan.round / search.totalRounds) * 100} label={t("sound.find.progressLabel")} />
        <p className="mt-2 text-[13px] text-ink-3">{t("sound.find.round", { n: plan.round + 1, total: search.totalRounds })}</p>
        <div className="flex flex-1 flex-col justify-center py-8">
          <h3 ref={question} tabIndex={-1} className="mb-4 text-center text-[18px] font-semibold outline-none">{t("sound.find.question")}</h3>
          <div className="flex gap-2.5">
            {sideButton("a", "A")}
            {sideButton("b", "B")}
          </div>
          <p className="mt-3 text-center text-[13px] leading-snug text-ink-3">{t(heard.a && heard.b ? "sound.find.switchHint" : "sound.find.bothHint")}</p>
        </div>
        <div className="grid grid-cols-2 gap-2">
          <Button variant="primary" className="btn-wrap !min-h-14" disabled={!ready} onClick={() => pick("a")}>
            {t("sound.find.preferA")}
          </Button>
          <Button variant="primary" className="btn-wrap !min-h-14" disabled={!ready} onClick={() => pick("b")}>
            {t("sound.find.preferB")}
          </Button>
        </div>
        <Button className="mt-2 !h-12" disabled={!ready} onClick={() => pick("same")}>
          {t("sound.find.same")}
        </Button>
        <div className="mt-1 flex flex-wrap justify-center gap-2">
          {backButton}
          {playButton}
        </div>
      </>
    );
  }

  if (phase === "result") {
    const alike = closestPreset(result, GALLERY);
    return (
      <>
        <h3 className="text-[18px] font-semibold">{t("sound.find.resultTitle")}</h3>
        <div className="well mt-3 grid place-items-center py-5">
          <MiniCurve bands={result} width={260} height={72} />
        </div>
        {alike && alike.rmsDb < ALIKE_DB && (
          <p className="mt-2 text-[13px] text-ink-3">{t("sound.find.alike", { name: t(`sound.preset.${alike.preset.id}`) })}</p>
        )}
        <div className="mt-4 flex gap-2.5">
          {sideButton("a", t("sound.find.yours"))}
          {sideButton("b", t("sound.before"))}
        </div>
        <div className="mt-2 flex justify-center">{playButton}</div>
        <Button
          variant="primary"
          className="mt-4 !h-12 w-full"
          onClick={() => {
            player.current?.stop();
            onUse(result);
          }}
        >
          {t("sound.useThis")}
        </Button>
        <div className="mt-2 flex flex-wrap justify-center gap-2">
          {backButton}
          <Button variant="ghost" className="!h-11" onClick={again}>
            {t("sound.find.again")}
          </Button>
        </div>
      </>
    );
  }

  return (
    <>
      <p className="text-[14px] leading-relaxed text-ink-2">{t("sound.find.intro")}</p>
      {!supported && <p className="notice notice-warn mt-4">{t("sound.errNoAudio")}</p>}
      <h3 className="mt-6 mb-2 text-[14px] font-medium">{t("sound.find.source")}</h3>
      <Segmented label={t("sound.find.source")} options={sourceOptions} value={kind} onChange={setKind} />
      {kind === "file" && (
        <div className="mt-3 flex flex-wrap items-center gap-3">
          <input
            ref={fileRef}
            type="file"
            accept="audio/*"
            className="hidden"
            onChange={(e) => {
              const file = e.target.files?.[0];
              e.target.value = "";
              if (file) void pickFile(file);
            }}
          />
          <Button icon={FileAudio} className="!h-11" onClick={() => fileRef.current?.click()}>
            {t("common.chooseFile")}
          </Button>
          <span className="min-w-0 flex-1 text-[13px] text-ink-3 wrap-anywhere">{fileName ?? t("sound.find.noFile")}</span>
        </div>
      )}
      {error !== null && (
        <p className="mt-3 text-[13px] leading-snug text-bad" role="alert">
          {textOf(t, error)}
        </p>
      )}
      <Button
        variant="primary"
        className="mt-6 !h-12 w-full"
        loading={loading}
        disabled={!supported || (kind === "file" && !fileBuffer)}
        onClick={() => void start()}
      >
        {t("sound.find.start")}
      </Button>
      <p className="mt-3 text-[12.5px] leading-snug text-ink-3">{t("sound.find.flatHint")}</p>
    </>
  );
}
