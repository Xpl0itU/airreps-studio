import { useEffect, useState } from "react";
import { CircleCheck, Copy, Fingerprint, History, IdCard, Lock, Share2, Tag, TriangleAlert } from "lucide-react";
import { clearIdentity, identityDrift, loadIdentity } from "../lib/identityGuard";
import { asHl, asHr, asYfy, useSession, type HrSession, type HuilianSession, type Session, type YfySession } from "../session";
import { SERIAL_MAX_LEN, YFY_NVKEY } from "../lib/yfy";
import { Button, Card } from "../components/ui";
import { ProductRender } from "../components/Earbuds";
import { ChipBadge, ChipLogo } from "../components/Chipset";
import { describeSession } from "../deviceView";
import { copyText, cx, hex16 } from "../util";

const NAME_MAX = 32;
const PRINTABLE = /^[\x20-\x7e]*$/;

function decode(bytes: Uint8Array | null | undefined): string {
  if (!bytes) return "";
  let end = bytes.length;
  while (end > 0 && bytes[end - 1] === 0) end--;
  return new TextDecoder().decode(bytes.slice(0, end)).trim();
}

function CopyButton({ label, value }: { label: string; value: string }) {
  const { toast } = useSession();
  return (
    <button
      type="button"
      className="icon-btn"
      aria-label={`Copy ${label}`}
      title={`Copy ${label}`}
      onClick={async () => {
        if (await copyText(value)) toast({ tone: "info", title: `${label} copied` });
      }}
    >
      <Copy size={14} />
    </button>
  );
}

function ReadOnlyRow({ label, value, tag }: { label: string; value: string | null; tag?: string }) {
  return (
    <div className="flex items-center gap-3 py-2.5">
      <Lock size={13} className="flex-none text-ink-3" />
      <div className="min-w-0 flex-1">
        <div className="text-[12.5px] text-ink-3">
          {label} {tag && <span className="font-mono text-[11px] opacity-70">{tag}</span>}
        </div>
        <div className="truncate font-mono text-[13.5px] text-ink">{value ?? "—"}</div>
      </div>
      {value && <CopyButton label={label} value={value} />}
    </div>
  );
}

/** Chipset-agnostic “passport” with the Share QC Card entry point. */
function PassportCard({ session }: { session: Session }) {
  const { setQcOpen } = useSession();
  const v = describeSession(session);
  const b = v.battery;
  const pct = (n: number | null) => (n === null ? "—" : `${n}%`);
  return (
    <Card
      icon={IdCard}
      eyebrow="Device passport"
      title={v.modelName}
      actions={
        <Button size="sm" variant="teal" icon={Share2} onClick={() => setQcOpen(true)}>
          Share QC Card
        </Button>
      }
    >
      <div className="flex flex-col gap-5 sm:flex-row sm:items-center">
        <div className="relative mx-auto flex-none sm:mx-0">
          <ProductRender src={v.image} alt="" size={120} />
          <ChipLogo family={v.family} src={v.chipIcon} size={28} className="absolute right-0.5 bottom-2.5 ring-[3px] ring-surface" />
        </div>
        <dl className="kv min-w-0 flex-1">
          <dt>Chipset</dt>
          <dd className="flex flex-wrap items-center gap-2">
            <ChipBadge
              family={v.family}
              icon={v.chipIcon}
              label={v.chipset === "huilian" ? "Huilian" : v.chipset === "hr" ? "HR" : "TigerBuilder"}
              className="!font-sans"
            />
            <span>{v.chipLabel}</span>
          </dd>
          <dt>Firmware</dt>
          <dd>{v.firmware ?? "—"}</dd>
          {v.sdk && (
            <>
              <dt>SDK</dt>
              <dd>{v.sdk}</dd>
            </>
          )}
          {v.buildDate && (
            <>
              <dt>Built</dt>
              <dd>{v.buildDate}</dd>
            </>
          )}
          {v.mac && (
            <>
              <dt>BT address</dt>
              <dd>{v.mac}</dd>
            </>
          )}
          <dt>Battery</dt>
          <dd>
            {b.hasLR
              ? `L ${pct(b.left)} · R ${pct(b.right)} · Case ${pct(b.case)}`
              : `Primary ${pct(b.primary)} · Partner ${pct(b.partner)}`}
          </dd>
        </dl>
      </div>
      <div className="mt-4 flex items-center gap-2 text-[12.5px] text-ink-3">
        <CircleCheck size={14} className="text-ok" /> {v.verifiedLabel}
        {v.isDemo && <span className="badge badge-warn ml-1">Demo data</span>}
      </div>
    </Card>
  );
}

const utf8Length = (s: string) => new TextEncoder().encode(s).length;

function NameCard({
  current,
  onSave,
  pending,
  eyebrow,
  limitUnit = "chars",
  mismatch = false,
  altName = null,
  verified = false,
}: {
  current: string | null;
  onSave: (name: string) => Promise<boolean>;
  pending?: boolean;
  eyebrow: string;
  /** How the 1–32 limit is counted. YFY stores raw UTF-8, so it counts bytes. */
  limitUnit?: "chars" | "bytes";
  /** The earbuds hold name copies that disagree; allow re-writing the same name. */
  mismatch?: boolean;
  /** Another stored copy's value, shown while copies disagree. */
  altName?: string | null;
  /** A successful save was confirmed by reading the name back. */
  verified?: boolean;
}) {
  const [name, setName] = useState(current ?? "");
  const [savedName, setSavedName] = useState<string | null>(null);
  useEffect(() => {
    setName(current ?? "");
  }, [current]);
  const trimmed = name.trim();
  const used = limitUnit === "bytes" ? utf8Length(trimmed) : trimmed.length;
  const invalid = trimmed.length === 0 || used > NAME_MAX;
  const sameAsStored = trimmed === current;
  const blocked = invalid || (sameAsStored && !mismatch);
  const reapply = sameAsStored && mismatch;

  const save = async () => {
    const ok = await onSave(trimmed);
    setSavedName(ok ? trimmed : null);
  };

  return (
    <Card icon={Tag} eyebrow={eyebrow} title="Bluetooth Name">
      <div className="well mb-5 px-4 py-4">
        <div className="mb-2 flex items-center justify-between gap-2">
          <span className="eyebrow">Stored name</span>
          {mismatch && (
            <span className="badge badge-warn" title="Not every name copy on the earbuds matches this one.">
              Out of sync
            </span>
          )}
        </div>
        <div className="truncate text-[20px] font-medium tracking-[-0.01em]">
          {current ?? <span className="text-ink-3">Not set (firmware default)</span>}
        </div>
        {mismatch && altName && altName !== current && (
          <div className="mt-1.5 truncate text-[12.5px] text-ink-3">
            Another copy reads <span className="font-mono text-ink-2">{altName}</span>
          </div>
        )}
      </div>
      <label htmlFor="name-input" className="mb-2 flex items-center justify-between text-[13px]">
        <span className="font-medium text-ink-2">New name</span>
        <span className={cx("font-mono text-[12px] tabular-nums", used > NAME_MAX ? "text-bad" : "text-ink-3")}>
          {used}/{NAME_MAX}
          {limitUnit === "bytes" && " bytes"}
        </span>
      </label>
      <div className="flex gap-2">
        <input
          id="name-input"
          className="input"
          value={name}
          placeholder="AirPods Pro"
          maxLength={NAME_MAX + 4}
          autoComplete="off"
          aria-invalid={name.length > 0 && invalid}
          onChange={(e) => {
            setName(e.target.value);
            setSavedName(null);
          }}
          onKeyDown={(e) => {
            if (e.key === "Enter" && !blocked) void save();
          }}
        />
        <Button variant="primary" loading={pending} disabled={blocked} onClick={() => void save()}>
          {reapply ? "Reapply" : "Rename"}
        </Button>
      </div>
      {savedName !== null && !mismatch ? (
        <div className="notice notice-ok mt-4">
          <CircleCheck size={17} className="mt-0.5 flex-none" />
          <span>
            {verified ? (
              <>
                Verified on read-back: <span className="font-medium">{savedName}</span>.{" "}
              </>
            ) : (
              "Saved. "
            )}
            Forget and re-pair on your devices so they pick up the new name.
          </span>
        </div>
      ) : mismatch ? (
        <div className="notice notice-warn mt-4">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <span>
            The earbuds’ name copies don’t all match, so iPhones and Macs may still show an older name.{" "}
            {reapply ? "Reapply to write this name to every copy." : "Saving a name writes every copy."}
          </span>
        </div>
      ) : (
        <p className="mt-2 text-[12.5px] text-ink-3">
          The name your phone and computer show in Bluetooth settings.{" "}
          {limitUnit === "bytes"
            ? `1–${NAME_MAX} bytes; accented letters and emoji take 2–4 bytes each.`
            : `1–${NAME_MAX} characters.`}
        </p>
      )}
    </Card>
  );
}

/* ------------------------------------------------------------------ */
/* YFY                                                                 */
/* ------------------------------------------------------------------ */

function YfyIdentity({ session }: { session: YfySession }) {
  const { act, patchInfo, pending } = useSession();
  const [serial, setSerial] = useState("");
  const [serialResult, setSerialResult] = useState<{ serial: string; synced: boolean } | null>(null);
  const [currentName, setCurrentName] = useState<string | null>(session.info.bluetoothName);

  const sessionId = session.id;
  useEffect(() => {
    setSerial(session.info.serial ?? "");
    setSerialResult(null);
    let cancelled = false;
    session.yfy
      .readCustomNvkey(YFY_NVKEY.BT_DEVICE_NAME)
      .then((bytes) => {
        if (!cancelled) setCurrentName(decode(bytes) || session.info.bluetoothName);
      })
      .catch(() => {
        if (!cancelled) setCurrentName((prev) => prev ?? session.info.bluetoothName);
      });
    return () => {
      cancelled = true;
    };
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [sessionId]); // re-read only when a new session starts

  const { info } = session;
  const [restoreOffer, setRestoreOffer] = useState(() => loadIdentity());
  const drift = identityDrift(restoreOffer, currentName, info.serial ?? null);
  const restoreIdentity = async () => {
    if (!drift) return;
    if (drift.name && !(await saveName(drift.name))) return;
    if (drift.serial) {
      const res = await act("serial", (s) => asYfy(s).yfy.setSerial(drift.serial!), { errorTitle: "Serial restore failed" });
      if (!res) return;
      setSerial(res.serial);
      setSerialResult({ serial: res.serial, synced: res.syncedBothBuds });
      patchInfo({ serial: res.serial });
    }
    clearIdentity();
    setRestoreOffer(null);
  };
  const trimmed = serial.trim();
  const serialInvalid = trimmed.length > SERIAL_MAX_LEN || !PRINTABLE.test(serial) ? true : trimmed.length === 0;
  const serialUnchanged = trimmed === (info.serial ?? "");

  const writeSerial = async () => {
    const res = await act("serial", (s) => asYfy(s).yfy.setSerial(trimmed), { errorTitle: "Serial write failed" });
    if (res) {
      setSerialResult({ serial: res.serial, synced: res.syncedBothBuds });
      patchInfo({ serial: res.serial });
    }
  };

  const saveName = async (name: string) => {
    const ok = await act(
      "btname",
      async (s) => {
        // The backend throws when read-back fails; a plain `false` means the write itself was refused.
        const res: unknown = await asYfy(s).yfy.setBluetoothName(name);
        if (res === false) throw new Error("The earbuds didn’t accept the new name.");
        return true;
      },
      { errorTitle: "Rename failed" }
    );
    if (ok) {
      setCurrentName(name);
      patchInfo({ bluetoothName: name, nameMismatch: false });
      return true;
    }
    return false;
  };

  return (
    <div className="grid grid-cols-1 gap-6 lg:grid-cols-2">
      {drift && (
        <div className="notice notice-warn lg:col-span-2">
          <History size={17} className="mt-0.5 flex-none" />
          <div className="flex flex-1 flex-wrap items-center justify-between gap-3">
            <span>
              The last firmware update reset your buds' identity
              {drift.name && (
                <>
                  {" "}— they were called <span className="font-medium text-ink">{drift.name}</span>
                  {currentName ? <> and now show up as <span className="font-mono">{currentName}</span></> : null}
                </>
              )}
              {drift.serial && (
                <>
                  {drift.name ? "; serial was " : " — serial was "}
                  <span className="font-mono">{drift.serial}</span>
                </>
              )}
              .
            </span>
            <div className="flex gap-2">
              <Button size="sm" variant="ghost" onClick={() => { clearIdentity(); setRestoreOffer(null); }}>
                Keep new
              </Button>
              <Button size="sm" variant="primary" onClick={() => void restoreIdentity()} loading={Boolean(pending.btname || pending.serial)}>
                Restore
              </Button>
            </div>
          </div>
        </div>
      )}
      <Card icon={Fingerprint} eyebrow={`NVKEY ${hex16(YFY_NVKEY.SERIAL_MAIN)}`} title="Serial Number">
        <div className="well mb-5 flex items-center gap-3 px-4 py-4">
          <div className="min-w-0 flex-1">
            <div className="eyebrow mb-2">Current serial</div>
            <div className="font-mono text-[24px] leading-none tracking-[0.04em] break-all">{info.serial ?? "—"}</div>
          </div>
          {info.serial && <CopyButton label="Serial" value={info.serial} />}
        </div>

        <label htmlFor="serial-input" className="mb-2 flex items-center justify-between text-[13px]">
          <span className="font-medium text-ink-2">New serial</span>
          <span
            className={cx("font-mono text-[12px] tabular-nums", trimmed.length > SERIAL_MAX_LEN ? "text-bad" : "text-ink-3")}
          >
            {trimmed.length}/{SERIAL_MAX_LEN}
          </span>
        </label>
        <div className="flex gap-2">
          <input
            id="serial-input"
            className="input font-mono tracking-[0.04em]"
            value={serial}
            maxLength={SERIAL_MAX_LEN + 4}
            spellCheck={false}
            autoComplete="off"
            aria-invalid={serial.length > 0 && serialInvalid}
            onChange={(e) => {
              setSerial(e.target.value.toUpperCase());
              setSerialResult(null);
            }}
            onKeyDown={(e) => {
              if (e.key === "Enter" && !serialInvalid && !serialUnchanged) void writeSerial();
            }}
          />
          <Button
            variant="primary"
            loading={pending.serial}
            disabled={serialInvalid || serialUnchanged}
            onClick={() => void writeSerial()}
          >
            Write
          </Button>
        </div>
        <p className="mt-2 text-[12.5px] text-ink-3">
          Printable ASCII, up to {SERIAL_MAX_LEN} characters. Written to both buds over the partner relay, then
          read back to confirm.
        </p>

        {serialResult && (
          <div className="notice notice-ok mt-4">
            <CircleCheck size={17} className="mt-0.5 flex-none" />
            <div>
              <div className="font-medium">
                Verified on read-back: <span className="font-mono">{serialResult.serial}</span>
              </div>
              <div className="mt-0.5 opacity-85">
                {serialResult.synced
                  ? "Synced to the partner bud too. "
                  : "Partner bud didn’t confirm. Take both buds out and write again. "}
                On iPhone, forget the earbuds and re-pair (or reconnect) to see the new serial.
              </div>
            </div>
          </div>
        )}

        <div className="mt-5 divide-y divide-line border-t border-line">
          <ReadOnlyRow label="Left bud hardware serial" value={info.serialLeft} tag={hex16(YFY_NVKEY.SERIAL_LEFT)} />
          <ReadOnlyRow label="Right bud hardware serial" value={info.serialRight} tag={hex16(YFY_NVKEY.SERIAL_RIGHT)} />
          <ReadOnlyRow label="Model number" value={info.modelNumber} tag={hex16(YFY_NVKEY.MODEL_NUMBER)} />
        </div>

        <div className="notice notice-warn mt-5">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <span>
            Write down the original serial before you change it, so you can always restore it:{" "}
            <span className="font-mono">{info.serial ?? "—"}</span>
          </span>
        </div>
      </Card>

      <div className="grid content-start gap-6">
        <PassportCard session={session} />
        <NameCard
          current={currentName}
          onSave={saveName}
          pending={pending.btname}
          eyebrow={`NVKEY ${hex16(YFY_NVKEY.BT_DEVICE_NAME)}`}
          limitUnit="bytes"
          mismatch={info.nameMismatch === true}
          altName={info.bluetoothName}
          verified
        />
      </div>
    </div>
  );
}

/* ------------------------------------------------------------------ */
/* Huilian                                                             */
/* ------------------------------------------------------------------ */

function HuilianIdentity({ session }: { session: HuilianSession }) {
  const { act, patchHlInfo, pending } = useSession();
  const { info } = session;

  const saveName = async (name: string) => {
    const ok = await act(
      "hlName",
      async (s) => {
        await asHl(s).hl.setBluetoothName(name);
        return true;
      },
      { errorTitle: "Rename failed" }
    );
    if (ok) {
      patchHlInfo({ bluetoothName: name });
      return true;
    }
    return false;
  };

  const caps: Array<[string, boolean]> = [
    ["ANC", info.supportsAnc],
    ["Adaptive", info.supportsAdaptive],
    ["Spatial Audio", info.supportsSpatial],
    ["Custom EQ", info.supportsEq],
  ];

  return (
    <div className="grid grid-cols-1 gap-6 lg:grid-cols-2">
      <Card icon={Fingerprint} eyebrow="StarFun · command 0x51" title="Serial Number">
        <div className="well mb-5 flex items-center gap-3 px-4 py-4">
          <div className="min-w-0 flex-1">
            <div className="eyebrow mb-2">Current serial</div>
            <div className="font-mono text-[24px] leading-none tracking-[0.04em] break-all">{info.serial || "—"}</div>
          </div>
          {info.serial && <CopyButton label="Serial" value={info.serial} />}
        </div>
        <p className="text-[12.5px] leading-relaxed text-ink-3">
          Huilian firmware reports the serial read-only over StarFun. It’s shown here and on your QC card.
        </p>
        <div className="mt-4 divide-y divide-line border-t border-line">
          <ReadOnlyRow label="Chip" value={info.chipModel || null} tag="0x03" />
          <ReadOnlyRow label="Product model" value={info.productModel || null} tag="0x04" />
          <ReadOnlyRow label="Firmware" value={info.firmwareVersion || null} tag="0x05" />
          <ReadOnlyRow label="Bluetooth address" value={info.btAddress || null} tag="0x06" />
          <ReadOnlyRow label="Product type" value={info.productType ? `0x${info.productType}` : null} tag="0x08" />
        </div>
        <div className="mt-4 flex flex-wrap gap-1.5">
          {caps.map(([label, on]) => (
            <span key={label} className={cx("badge", on ? "badge-ok" : "")}>
              {on ? <CircleCheck size={12} /> : null}
              {label}
              {!on && <span className="opacity-70">n/a</span>}
            </span>
          ))}
        </div>
      </Card>

      <div className="grid content-start gap-6">
        <PassportCard session={session} />
        <NameCard
          current={info.bluetoothName || null}
          onSave={saveName}
          pending={pending.hlName}
          eyebrow="StarFun · command 0x64"
        />
      </div>
    </div>
  );
}

/* ------------------------------------------------------------------ */
/* HR (BullSuper AT+SN / AT+SNL / AT+SNR)                              */
/* ------------------------------------------------------------------ */

function HrIdentity({ session }: { session: HrSession }) {
  const { act, patchHrInfo, pending } = useSession();
  const { info } = session;
  const [sn, setSn] = useState(info.serial);
  const [snL, setSnL] = useState(info.serialLeft);
  const [snR, setSnR] = useState(info.serialRight);
  const [savedTag, setSavedTag] = useState<string | null>(null);

  useEffect(() => {
    setSavedTag(null);
  }, [session.id]);

  useEffect(() => {
    setSn(info.serial);
    setSnL(info.serialLeft);
    setSnR(info.serialRight);
  }, [session.id, info.serial, info.serialLeft, info.serialRight]);

  const valid = (v: string) => v.trim().length > 0 && v.trim().length <= SERIAL_MAX_LEN && PRINTABLE.test(v);

  const writeCaseSn = async () => {
    const res = await act("hrSn", (s) => asHr(s).hr.setSerial(sn.trim()), { errorTitle: "Case serial write failed" });
    if (res) {
      patchHrInfo({ serial: res });
      setSavedTag(`Case serial updated: ${res}`);
    }
  };
  const writeLeftSn = async () => {
    const res = await act("hrSnL", (s) => asHr(s).hr.setSerialLeft(snL.trim()), { errorTitle: "Left serial write failed" });
    if (res) {
      patchHrInfo({ serialLeft: res });
      setSavedTag(`Left bud serial updated: ${res}`);
    }
  };
  const writeRightSn = async () => {
    const res = await act("hrSnR", (s) => asHr(s).hr.setSerialRight(snR.trim()), { errorTitle: "Right serial write failed" });
    if (res) {
      patchHrInfo({ serialRight: res });
      setSavedTag(`Right bud serial updated: ${res}`);
    }
  };

  const saveName = async (name: string) => {
    const ok = await act(
      "hrName",
      async (s) => {
        await asHr(s).hr.setBluetoothName(name);
        return true;
      },
      { errorTitle: "Rename failed" }
    );
    if (ok) {
      patchHrInfo({ bluetoothName: name });
      return true;
    }
    return false;
  };

  return (
    <div className="grid grid-cols-1 gap-6 lg:grid-cols-2">
      <Card icon={Fingerprint} eyebrow="BullSuper AT · SN / SNL / SNR" title="Serial Numbers">
        <div className="well mb-5 flex items-center gap-3 px-4 py-4">
          <div className="min-w-0 flex-1">
            <div className="eyebrow mb-2">Current case serial</div>
            <div className="font-mono text-[24px] leading-none tracking-[0.04em] break-all">{info.serial || "—"}</div>
          </div>
          {info.serial && <CopyButton label="Serial" value={info.serial} />}
        </div>

        <div className="grid gap-4">
          <div>
            <label htmlFor="hr-sn" className="mb-1.5 flex items-center justify-between text-[13px]">
              <span className="font-medium text-ink-2">Case serial (AT+SN=)</span>
              <span className="font-mono text-[12px] text-ink-3">{sn.trim().length}/{SERIAL_MAX_LEN}</span>
            </label>
            <div className="flex gap-2">
              <input
                id="hr-sn"
                className="input font-mono tracking-[0.04em]"
                value={sn}
                maxLength={SERIAL_MAX_LEN}
                spellCheck={false}
                autoComplete="off"
                aria-invalid={sn.length > 0 && !valid(sn)}
                onChange={(e) => {
                  setSn(e.target.value.toUpperCase());
                  setSavedTag(null);
                }}
                onKeyDown={(e) => {
                  if (e.key === "Enter" && valid(sn) && sn.trim() !== info.serial) void writeCaseSn();
                }}
              />
              <Button variant="primary" loading={pending.hrSn} disabled={!valid(sn) || sn.trim() === info.serial} onClick={() => void writeCaseSn()}>
                Write
              </Button>
            </div>
          </div>

          <div>
            <label htmlFor="hr-snl" className="mb-1.5 flex items-center justify-between text-[13px]">
              <span className="font-medium text-ink-2">Left bud serial (AT+SNL=)</span>
              <span className="font-mono text-[12px] text-ink-3">{snL.trim().length}/{SERIAL_MAX_LEN}</span>
            </label>
            <div className="flex gap-2">
              <input
                id="hr-snl"
                className="input font-mono tracking-[0.04em]"
                value={snL}
                maxLength={SERIAL_MAX_LEN}
                spellCheck={false}
                autoComplete="off"
                aria-invalid={snL.length > 0 && !valid(snL)}
                onChange={(e) => {
                  setSnL(e.target.value.toUpperCase());
                  setSavedTag(null);
                }}
                onKeyDown={(e) => {
                  if (e.key === "Enter" && valid(snL) && snL.trim() !== info.serialLeft) void writeLeftSn();
                }}
              />
              <Button variant="secondary" loading={pending.hrSnL} disabled={!valid(snL) || snL.trim() === info.serialLeft} onClick={() => void writeLeftSn()}>
                Write
              </Button>
            </div>
          </div>

          <div>
            <label htmlFor="hr-snr" className="mb-1.5 flex items-center justify-between text-[13px]">
              <span className="font-medium text-ink-2">Right bud serial (AT+SNR=)</span>
              <span className="font-mono text-[12px] text-ink-3">{snR.trim().length}/{SERIAL_MAX_LEN}</span>
            </label>
            <div className="flex gap-2">
              <input
                id="hr-snr"
                className="input font-mono tracking-[0.04em]"
                value={snR}
                maxLength={SERIAL_MAX_LEN}
                spellCheck={false}
                autoComplete="off"
                aria-invalid={snR.length > 0 && !valid(snR)}
                onChange={(e) => {
                  setSnR(e.target.value.toUpperCase());
                  setSavedTag(null);
                }}
                onKeyDown={(e) => {
                  if (e.key === "Enter" && valid(snR) && snR.trim() !== info.serialRight) void writeRightSn();
                }}
              />
              <Button variant="secondary" loading={pending.hrSnR} disabled={!valid(snR) || snR.trim() === info.serialRight} onClick={() => void writeRightSn()}>
                Write
              </Button>
            </div>
          </div>
        </div>

        {savedTag && (
          <div className="notice notice-ok mt-4">
            <CircleCheck size={17} className="mt-0.5 flex-none" />
            <span>{savedTag}. Re-pair on iOS to refresh the displayed serial.</span>
          </div>
        )}
      </Card>

      <div className="grid content-start gap-6">
        <PassportCard session={session} />
        <NameCard
          current={info.bluetoothName || null}
          onSave={saveName}
          pending={pending.hrName}
          eyebrow="BullSuper AT · AT+CA="
        />
      </div>
    </div>
  );
}

export function IdentityTab() {
  const { session } = useSession();
  if (!session) return null;
  if (session.chipset === "huilian") return <HuilianIdentity session={session} />;
  if (session.chipset === "hr") return <HrIdentity session={session} />;
  return <YfyIdentity session={session} />;
}
