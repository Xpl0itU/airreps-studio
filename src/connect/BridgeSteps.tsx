import { useState } from "react";
import { Check, Copy } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { BRIDGE_VERSION, LOCAL_BRIDGE_INSTALL_CMD } from "../lib/bridge";

/** A selectable monospace value with a copy button (Bridge command, Brave flag address, link). */
export function CopyableValue({
  value,
  copyLabel,
  copiedLabel,
}: {
  value: string;
  copyLabel: string;
  copiedLabel: string;
}) {
  const [copied, setCopied] = useState(false);
  const copy = async () => {
    try {
      await navigator.clipboard.writeText(value);
      setCopied(true);
      window.setTimeout(() => setCopied(false), 2000);
    } catch {
      // Clipboard blocked: the value is selectable, so it can still be copied by hand.
    }
  };
  return (
    <div className="mt-2 flex flex-wrap items-start gap-2">
      <code
        dir="ltr"
        className="min-w-0 flex-1 basis-[240px] rounded-lg border border-white/10 bg-black/35 px-2.5 py-2 font-mono text-[11.5px] break-all whitespace-pre-wrap text-ink select-all"
      >
        {value}
      </code>
      <Button size="sm" variant="secondary" icon={copied ? Check : Copy} onClick={() => void copy()}>
        {copied ? copiedLabel : copyLabel}
      </Button>
    </div>
  );
}

function BridgeCommand() {
  const { t } = useI18n();
  return (
    <CopyableValue
      value={LOCAL_BRIDGE_INSTALL_CMD}
      copyLabel={t("connect.copyCmd")}
      copiedLabel={t("connect.copiedCmd")}
    />
  );
}

/** The exact steps to start the macOS Bridge, including the Terminal command. */
export function BridgeSetupSteps() {
  const { t } = useI18n();
  return (
    <ol className="mt-2.5 list-decimal space-y-2 ps-5 text-[13px] leading-relaxed text-ink-2">
      <li>{t("guide.bridgeStep1")}</li>
      <li>
        {t("guide.bridgeStep2")}
        <BridgeCommand />
      </li>
      <li>{t("guide.bridgeStep3")}</li>
      <li>{t("guide.bridgeStep4")}</li>
    </ol>
  );
}

/** The running Bridge is an old version: how to replace it, with the new command. */
export function BridgeUpdateSteps({ version }: { version: string }) {
  const { t } = useI18n();
  return (
    <div className="mt-2.5 text-[13px] leading-relaxed text-ink-2">
      <p>{t("guide.bridgeOutdated", { version, latest: BRIDGE_VERSION })}</p>
      <p className="mt-1.5">{t("guide.bridgeUpdateStep")}</p>
      <BridgeCommand />
    </div>
  );
}
