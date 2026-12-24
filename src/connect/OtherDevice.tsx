import { Share2 } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { CopyableValue } from "./BridgeSteps";
import { STUDIO_URL } from "./links";

/** The honest way out where this device can't do it: Studio's address, to open somewhere else. */
export function OtherDevice() {
  const { t } = useI18n();
  const canShare = typeof navigator !== "undefined" && typeof navigator.share === "function";
  return (
    <>
      <p className="text-[13px] leading-relaxed text-ink-2">{t("connect2.handoffBody")}</p>
      <CopyableValue
        value={STUDIO_URL}
        copyLabel={t("connect2.handoffCopy")}
        copiedLabel={t("connect2.handoffCopied")}
      />
      {canShare && (
        <Button
          size="sm"
          variant="primary"
          icon={Share2}
          className="mt-2"
          // Closing the share sheet rejects too, and the address is there to copy.
          onClick={() => void navigator.share({ url: STUDIO_URL }).catch(() => {})}
        >
          {t("connect2.handoffShare")}
        </Button>
      )}
    </>
  );
}
