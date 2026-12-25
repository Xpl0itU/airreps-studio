import { Link2 } from "lucide-react";
import { Button, type IconType } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { copyText, cx } from "../util";
import { isTouchScreen } from "./page";

/** Hands a link to the share sheet of a phone, or copies it where there is none. */
export function ShareButton({
  link,
  label,
  variant = "secondary",
  icon = Link2,
  className,
}: {
  link: string;
  label: string;
  variant?: "primary" | "secondary" | "ghost";
  icon?: IconType;
  className?: string;
}) {
  const { toast } = useSession();
  const { t } = useI18n();
  const share = async () => {
    // On computers the share sheet is a detour: people there want the link in their chat.
    if (navigator.share && isTouchScreen()) {
      try {
        await navigator.share({ url: link });
        return;
      } catch (e) {
        if (e instanceof DOMException && e.name === "AbortError") return;
      }
    }
    if (await copyText(link)) toast({ tone: "success", title: t("help.share.copied"), body: t("help.share.copiedBody") });
    else toast({ tone: "warning", title: t("help.share.failed"), body: t("help.share.failedBody", { link }) });
  };
  return (
    <Button variant={variant} icon={icon} className={cx("btn-wrap", className)} onClick={() => void share()}>
      {label}
    </Button>
  );
}
