import { useEffect, useState } from "react";
import { ANC_GAIN_BOUNDS } from "../lib/dspControls";
import {
  ANC_DELTA_NVKEY_BASE,
  ancDeltaNvkey,
  encodeAncDeltaRecord,
  parseAncDeltaRecord,
  type AncDelta,
} from "../lib/ancDelta";
import { asYfy, useSession, type YfySession } from "../session";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { formatDb } from "../util";
import { DeviceSlider } from "./SidePair";

interface Props {
  session: YfySession;
}

const decibels = (v: number) => `${formatDb(v)} dB`;

const EMPTY: AncDelta = {
  slot: 0,
  sealModelVersion: 1,
  enabled: true,
  ancDeltaDb: 0,
  passthruDeltaDb: 0,
};

/**
 * PA-1 named editor for the versioned ANC delta records
 * (NVKEY 0xFC23..0xFC26; layout in src/lib/ancDelta.ts, firmware
 * side in decomp/src/rust/anc_delta.rs). Reads slot 0, edits the
 * ANC / PassThru deltas and the PA-13 seal model version, and
 * writes through the same session NVKEY write path the NVKEY
 * inspector uses (partner relay included).
 */
export function AncDeltaEditor({ session }: Props) {
  const { t } = useI18n();
  const { act } = useSession();
  const [value, setValue] = useState<AncDelta>(EMPTY);
  const [absent, setAbsent] = useState(false);
  const [saved, setSaved] = useState(false);

  useEffect(() => {
    let live = true;
    void act("nvRead", (s) => asYfy(s).yfy.readCustomNvkey(ancDeltaNvkey(0))).then((raw) => {
      if (!live) return;
      if (!raw) {
        setAbsent(true);
        return;
      }
      try {
        setValue(parseAncDeltaRecord(raw, 0));
      } catch {
        setAbsent(true);
      }
    });
    return () => {
      live = false;
    };
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [session.id]);

  const save = async () => {
    const bytes = encodeAncDeltaRecord(value);
    const res = await act(
      "nvWrite",
      (s) => asYfy(s).yfy.writeCustomNvkey(ancDeltaNvkey(value.slot), bytes, true),
      { errorTitle: t("ancDelta.failed") },
    );
    if (res?.ok) {
      setAbsent(false);
      setSaved(true);
    }
  };

  const look = { step: 0.25, ends: [t("controls2.weaker"), t("controls2.stronger")], format: decibels } as const;
  return (
    <div className="grid grid-cols-1 gap-3">
      {absent && <div className="text-[14px] text-ink-2">{t("ancDelta.absent")}</div>}
      <div className="grid grid-cols-1 gap-1">
        <div className="text-[14px] font-medium text-ink">{t("ancDelta.anc")}</div>
        <DeviceSlider
          {...look}
          label={t("ancDelta.anc")}
          stored={value.ancDeltaDb}
          min={ANC_GAIN_BOUNDS.ancMinDb}
          max={ANC_GAIN_BOUNDS.ancMaxDb}
          write={async (ancDeltaDb) => setValue((v) => ({ ...v, ancDeltaDb }))}
        />
      </div>
      <div className="grid grid-cols-1 gap-1">
        <div className="text-[14px] font-medium text-ink">{t("ancDelta.passthru")}</div>
        <DeviceSlider
          {...look}
          label={t("ancDelta.passthru")}
          stored={value.passthruDeltaDb}
          min={ANC_GAIN_BOUNDS.passthruMinDb}
          max={ANC_GAIN_BOUNDS.passthruMaxDb}
          write={async (passthruDeltaDb) => setValue((v) => ({ ...v, passthruDeltaDb }))}
        />
      </div>
      <label className="flex items-center gap-2 text-[14px] text-ink-2">
        {t("ancDelta.sealVersion")}
        <input
          type="number"
          min={0}
          max={255}
          value={value.sealModelVersion}
          onChange={(e) =>
            setValue((v) => ({
              ...v,
              sealModelVersion: Math.max(0, Math.min(255, Number(e.target.value) || 0)),
            }))
          }
          className="w-20"
        />
      </label>
      <label className="flex items-center gap-2 text-[14px] text-ink-2">
        <input
          type="checkbox"
          checked={value.enabled}
          onChange={(e) => setValue((v) => ({ ...v, enabled: e.target.checked }))}
        />
        {t("ancDelta.enabled")}
      </label>
      <div className="flex items-center gap-3">
        <Button size="sm" onClick={() => void save()}>
          {t("ancDelta.save")}
        </Button>
        {saved && (
          <span className="text-[14px] text-ink-2">
            {t("ancDelta.saved")} (NVKEY 0x{ANC_DELTA_NVKEY_BASE.toString(16).toUpperCase()})
          </span>
        )}
      </div>
    </div>
  );
}
