import { useEffect, useMemo, useRef, useState } from "react";
import { Binary, Copy, FlaskConical, TriangleAlert } from "lucide-react";
import { Button, Card, Segmented, Switch } from "../../components/ui";
import { useI18n } from "../../i18n";
import { fromHex, toHex } from "../../lib/race";
import { YFY_SETTING_ID, isIdentityNvkey } from "../../lib/yfy";
import { asYfy, useSession, type YfySession } from "../../session";
import { copyText, cx, hex16, parseNvkeyId } from "../../util";
import { MAKER_KEYS } from "../qcCardContent";
import { HexDump } from "./HexDump";
import {
  QUICK_KEYS,
  filledUp,
  identityWriteGate,
  lengthNeeded,
  nvkeyCautionKey,
  nvkeyWriteOutcome,
  type NvkeyRead,
} from "./nvkey";

type Mode = "hex" | "ascii";

/** "Press again" needs a second look. The second click of a double click is none. */
const CONFIRM_AFTER_MS = 700;

export function NvkeyInspector() {
  const { session } = useSession();
  const { t } = useI18n();
  return (
    <Card icon={Binary} eyebrow="RACE 0x0A00 / 0x0A01" title={t("lab.nvkeyTitle")}>
      <p className="text-[13.5px] leading-relaxed text-ink-2">{t("lab.nvkeyDesc")}</p>
      {session?.chipset === "yfy" ? (
        // Everything typed and read belongs to one connection: the next pair starts empty.
        <Inspector key={session.id} session={session} />
      ) : (
        <p className="notice notice-info mt-4">
          {session ? t("lab.nvkeyAirohaOnly", { maker: t(MAKER_KEYS[session.chipset]) }) : t("lab.nvkeyConnectFirst")}
        </p>
      )}
    </Card>
  );
}

function Inspector({ session }: { session: YfySession }) {
  const { act, pending, toast } = useSession();
  const { t } = useI18n();
  const [keyText, setKeyText] = useState("0xFC06");
  const [read, setRead] = useState<(NvkeyRead & { bytes: Uint8Array }) | null>(null);
  const [mode, setMode] = useState<Mode>("hex");
  const [edit, setEdit] = useState("");
  /** `edit` came from a read. It belongs to that key only, unlike what somebody typed. */
  const [fromRead, setFromRead] = useState(false);
  const [relay, setRelay] = useState(true);
  const [armed, setArmed] = useState(false);
  const [typedKey, setTypedKey] = useState("");
  const armTimer = useRef<number | null>(null);
  const armedAt = useRef(0);

  const key = parseNvkeyId(keyText);
  const keyName = hex16(key ?? 0);
  const cautionKey = nvkeyCautionKey(key);
  const identityKey = isIdentityNvkey(key);
  // Identity keys start with relay off: one write must not change both buds by default.
  useEffect(() => {
    setRelay(!identityKey);
    setTypedKey("");
  }, [key, identityKey]);
  useEffect(() => () => {
    if (armTimer.current !== null) window.clearTimeout(armTimer.current);
  }, []);

  const editBytes = useMemo(() => parseValue(edit, mode), [edit, mode]);
  const newLength = editBytes?.length ?? 0;
  const gate = identityWriteGate({ sessionId: session.id, key, lastRead: read, newLength, typed: typedKey });
  const blocked = key === null || newLength === 0 || !gate.cleared;
  const needed = lengthNeeded(key, editBytes, session.info.firmwareVersion);

  const retarget = (text: string) => {
    if (parseNvkeyId(text) !== key) {
      // The confirmation and the value that was read are for one key.
      setArmed(false);
      if (fromRead) setEdit("");
    }
    setKeyText(text);
  };

  const doRead = async (k: number) => {
    retarget(hex16(k));
    const bytes = await act("nvRead", (s) => asYfy(s).yfy.readCustomNvkey(k), {
      errorTitle: t("lab.readFailed", { key: hex16(k) }),
      raw: true,
    });
    if (bytes === undefined) return;
    const b = bytes ?? new Uint8Array(0);
    setRead({ sessionId: session.id, key: k, length: b.length, bytes: b });
    setEdit(mode === "hex" ? toHex(b) : new TextDecoder().decode(b));
    setFromRead(true);
  };

  const doWrite = async () => {
    if (blocked || key === null || !editBytes) return;
    if (!armed) {
      setArmed(true);
      armedAt.current = performance.now();
      armTimer.current = window.setTimeout(() => setArmed(false), 3500);
      return;
    }
    if (performance.now() - armedAt.current < CONFIRM_AFTER_MS) return;
    setArmed(false);
    const res = await act("nvWrite", (s) => asYfy(s).yfy.writeCustomNvkey(key, editBytes, relay), {
      errorTitle: t("lab.writeFailed", { key: keyName }),
      raw: true,
    });
    if (!res) return;
    if (!res.ok) {
      toast({ tone: "error", title: t("lab.nvkeyRejected", { key: keyName }) });
      return;
    }
    const outcome = nvkeyWriteOutcome(res.partner);
    toast({ tone: outcome.tone, title: t("lab.wroteBytes", { n: editBytes.length, key: keyName }), body: t(outcome.body) });
    setTypedKey("");
    void doRead(key);
  };

  const switchMode = (m: Mode) => {
    if (m === mode) return;
    if (m === "ascii" && editBytes) setEdit(new TextDecoder().decode(editBytes));
    if (m === "hex") setEdit(toHex(new TextEncoder().encode(edit)));
    setMode(m);
  };

  return (
    <>
      <div className="mt-4 flex flex-wrap gap-1.5">
        {QUICK_KEYS.map((q) => (
          <button
            key={q.key}
            type="button"
            className={cx("chip min-h-10 transition-colors hover:border-line-strong sm:min-h-0", read?.key === q.key && "!border-teal/50 !text-ink")}
            onClick={() => void doRead(q.key)}
          >
            {hex16(q.key)} {q.label && <b>{t(q.label)}</b>}
          </button>
        ))}
      </div>

      <form
        className="mt-4 flex gap-2"
        onSubmit={(e) => {
          e.preventDefault();
          if (key !== null) void doRead(key);
        }}
      >
        <input
          className="input !w-[130px] font-mono"
          value={keyText}
          aria-label={t("lab.keyLabel")}
          aria-invalid={key === null || undefined}
          autoCapitalize="none"
          spellCheck={false}
          onChange={(e) => retarget(e.target.value)}
        />
        <Button type="submit" loading={pending.nvRead} disabled={key === null}>
          {t("common.read")}
        </Button>
      </form>

      {cautionKey && (
        <div className="notice notice-warn mt-4">
          <TriangleAlert size={15} className="mt-0.5 flex-none" />
          <span>{t(cautionKey)}</span>
        </div>
      )}

      {read && (
        <div className="well mt-4">
          <div className="flex items-center justify-between border-b border-line py-1 ps-3 pe-1">
            <span className="font-mono text-[12px] text-ink-2">
              {hex16(read.key)} · {t("lab.bytesCount", { n: read.length })}
            </span>
            <button
              type="button"
              className="icon-btn"
              aria-label={t("common.copy")}
              onClick={async () => {
                if (await copyText(toHex(read.bytes))) toast({ tone: "info", title: t("lab.hexCopied") });
              }}
            >
              <Copy size={14} />
            </button>
          </div>
          <HexDump bytes={read.bytes} />
        </div>
      )}

      <div className="divider my-5" />

      <div className="mb-2.5 flex flex-wrap items-center justify-between gap-3">
        <h3 className="text-[13.5px] font-medium">{t("lab.writeValue")}</h3>
        <Segmented
          label={t("lab.writeValue")}
          className="w-[160px]"
          options={[
            { value: "hex", label: "Hex" },
            { value: "ascii", label: "ASCII" },
          ]}
          value={mode}
          onChange={switchMode}
        />
      </div>
      <textarea
        className="input font-mono !text-[13px]"
        rows={3}
        spellCheck={false}
        value={edit}
        aria-label={t("lab.writeValue")}
        aria-invalid={!editBytes || undefined}
        placeholder={mode === "hex" ? "01 00 ff" : undefined}
        onChange={(e) => {
          setEdit(e.target.value);
          setFromRead(false);
          setArmed(false);
        }}
      />
      <p className={cx("mt-1.5 text-[12.5px]", editBytes ? "text-ink-3" : "text-bad")}>
        {editBytes ? t("lab.bytesCount", { n: newLength }) : t("lab.hexInvalid")}
      </p>

      {needed !== null && editBytes && (
        <div className="notice notice-warn mt-3" data-too-short>
          <TriangleAlert size={15} className="mt-0.5 flex-none" />
          <div>
            <p>{t("lab.identityTooShort", { key: keyName, n: needed })}</p>
            <Button
              size="sm"
              className="mt-2"
              onClick={() => {
                const full = filledUp(editBytes, needed);
                setEdit(mode === "hex" ? toHex(full) : new TextDecoder().decode(full));
                setFromRead(false);
                setArmed(false);
              }}
            >
              {t("lab.identityFill")}
            </Button>
          </div>
        </div>
      )}

      {gate.needsRead && (
        <p className="mt-3 text-[13px] text-warn" data-identity-needs-read>
          {t("lab.identityReadFirst", { key: keyName })}
        </p>
      )}
      {gate.needsTyped && (
        <label className="mt-3 block text-[13px] text-ink-2" data-identity-typed>
          {t("lab.identityLengthChange", { from: read?.length ?? 0, to: newLength, key: keyName })}
          <input
            className="input mt-1.5 !w-[160px] font-mono"
            value={typedKey}
            autoCapitalize="none"
            spellCheck={false}
            aria-label={t("lab.identityTypeKey", { key: keyName })}
            placeholder={keyName}
            onChange={(e) => {
              setTypedKey(e.target.value);
              setArmed(false);
            }}
          />
        </label>
      )}

      <div className="mt-4 flex flex-wrap items-center gap-3">
        <label className="flex min-w-[200px] flex-1 items-center gap-3 text-[13.5px] text-ink-2">
          <Switch label={t("lab.relayPartner")} checked={relay} onChange={setRelay} />
          {t("lab.relayPartner")}
        </label>
        <Button
          variant={armed ? "danger" : "secondary"}
          icon={armed ? TriangleAlert : undefined}
          loading={pending.nvWrite}
          disabled={blocked}
          onClick={() => void doWrite()}
        >
          {armed ? t("lab.clickAgainWrite", { key: keyName }) : t("common.write")}
        </Button>
      </div>

      {/865\.10/.test(session.info.firmwareVersion ?? "") && <UnexplainedKeys raw={session.settings.extendedFlagsRaw} />}
    </>
  );
}

/** What 865.10 added and nobody has explained yet. */
function UnexplainedKeys({ raw }: { raw: number }) {
  const { t } = useI18n();
  return (
    <div className="notice notice-info mt-5">
      <FlaskConical size={16} className="mt-0.5 flex-none" />
      <div>
        <p className="font-medium">{t("lab.liveTransTitle")}</p>
        <p className="mt-0.5 opacity-85">
          {t("lab.liveTransBody", {
            settingId: YFY_SETTING_ID.EXTENDED_FLAGS,
            hex: `0x${raw.toString(16).toUpperCase().padStart(2, "0")}`,
          })}
        </p>
      </div>
    </div>
  );
}

/** The bytes to write, or null when the hex is not complete. */
function parseValue(text: string, mode: Mode): Uint8Array | null {
  if (mode === "ascii") return new TextEncoder().encode(text);
  const hex = text.replace(/^0x/i, "");
  if (/[^0-9a-f\s]/i.test(hex)) return null;
  try {
    return fromHex(hex);
  } catch {
    return null;
  }
}
