import { Share2 } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { CopyableValue } from "./BridgeSteps";
import { useStudioLink } from "./links";

/** The honest way out where this device can't do it: Studio's address, to open somewhere else. */
export function OtherDevice({
  why,
}: {
  /** In place of the usual reason. */
  why?: string;
}) {
  const { t } = useI18n();
  const link = useStudioLink();
  const canShare = typeof navigator !== "undefined" && typeof navigator.share === "function";
  return (
    <>
      <p className="text-[13px] leading-relaxed text-ink-2">{why ?? t("connect2.handoffBody")}</p>
      <CopyableValue
        value={link}
        copyLabel={t("common.copyLink")}
        copiedLabel={t("common.linkCopied")}
      />
      {canShare && (
        <Button
          size="sm"
          variant="primary"
          icon={Share2}
          className="mt-2"
          // Closing the share sheet rejects too, and the address is there to copy.
          onClick={() => void navigator.share({ url: link }).catch(() => {})}
        >
          {t("sound.shareLink")}
        </Button>
      )}
    </>
  );
}
