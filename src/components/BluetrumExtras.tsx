import type { ReactNode } from "react";
import { ShieldCheck } from "lucide-react";
import type { BluetrumDeviceInfo } from "../lib/bluetrum";
import type { MessageKey } from "../i18n";
import { cx } from "../util";

/** Public RE notes for the Bluetrum protocol (shipped in the repo). */
export const BLUETRUM_DOCS_URL =
  "https://github.com/airpodsreplicas/airreps-studio/blob/main/docs/bluetrum-pro3-se.md";

/** Short, honest capability list derived from the read-only handshake. */
export function bluetrumCapabilities(
  info: BluetrumDeviceInfo,
): Array<{ key: string; labelKey: MessageKey; on: boolean; detail?: string }> {
  return [
    {
      key: "eq",
      labelKey: "bt.capEq",
      on: true,
      detail: `${info.eqCaps.protocolVersion === 1 ? "EQ1* Q27" : "EQ0* Q23"} · ${info.eqCaps.maxBands}`,
    },
    {
      key: "drc",
      labelKey: "bt.capDrc",
      on: info.drcCaps !== null,
      detail: info.drcCaps ? `${info.drcCaps.bands}` : undefined,
    },
    { key: "anc", labelKey: "bt.capAnc", on: info.ancSupported },
    { key: "aec", labelKey: "bt.capAec", on: info.aecSupported },
    { key: "fot", labelKey: "bt.idDualBudOta", on: Boolean(info.fot?.superTws) },
  ];
}

/** Subtle "live in RAM" note used by every Bluetrum write surface. */
export function RamOnlyNote({ children, className }: { children: ReactNode; className?: string }) {
  return (
    <p
      className={cx(
        "flex items-start gap-2 rounded-xl border border-bt/20 bg-bt/[0.05] px-3 py-2.5 text-[12px] leading-snug text-ink-2",
        className,
      )}
    >
      <ShieldCheck size={14} className="mt-px flex-none text-[#c4b5fd]" />
      <span>{children}</span>
    </p>
  );
}
