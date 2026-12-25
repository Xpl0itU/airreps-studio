import { useMemo } from "react";
import { Copy } from "lucide-react";
import { Button, Modal } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { decodeSound } from "../lib/eqShare";
import { padBandsToTen } from "../lib/peq";
import { isIosHost, useSession } from "../session";
import { loadSound } from "./draft";
import { setIncomingLink, useIncomingLink } from "./link";
import { copySoundLink } from "./share";
import { SharedPreview } from "./SharedPreview";
import type { Reach } from "./useSound";

const INTRO: Partial<Record<Reach, MessageKey>> = { none: "sound.incomingOffline", styles: "sound.incomingStyles" };

/** What a `#eq=` link opens. Nothing is replaced or sent before the owner says so. */
export function IncomingSound({ madeOn, reach, onUsed }: { madeOn: string | null; reach: Reach; onUsed: () => void }) {
  const { t } = useI18n();
  const { bleSupport, toast } = useSession();
  const text = useIncomingLink();
  const sound = useMemo(() => {
    try {
      return text === null ? null : decodeSound(text);
    } catch {
      return null;
    }
  }, [text]);
  const close = () => setIncomingLink(null);
  const use = () => {
    if (!sound) return;
    loadSound({ ...sound, from: "link", bands: padBandsToTen(sound.bands) });
    close();
    onUsed();
  };
  return (
    <Modal
      open={text !== null}
      onClose={close}
      title={sound ? sound.name || t("sound.incomingNoName") : t("sound.incomingBroken")}
      width={460}
      footer={
        sound ? (
          <>
            <Button className="!h-11 max-sm:flex-1" onClick={close}>
              {t("sound.keepMine")}
            </Button>
            <Button variant="primary" className="!h-11 max-sm:flex-1" onClick={use}>
              {t("sound.useThis")}
            </Button>
          </>
        ) : (
          <Button className="!h-11" onClick={close}>
            {t("common.close")}
          </Button>
        )
      }
    >
      {sound ? (
        <>
          <p className="mb-3 text-[13.5px] leading-relaxed text-ink-2">{t(INTRO[reach] ?? "sound.incoming")}</p>
          <SharedPreview sound={sound} madeOn={madeOn} />
          {isIosHost() && !bleSupport.supported && (
            <div className="notice notice-info mt-3 flex-wrap items-center">
              <span className="min-w-0 basis-52 grow">{t("sound.incomingIphone")}</span>
              <Button icon={Copy} className="!h-10" onClick={() => void copySoundLink(sound, t, toast)}>
                {t("common.copyLink")}
              </Button>
            </div>
          )}
        </>
      ) : (
        <p className="text-[14px] leading-relaxed text-ink-2">{t("sound.errBrokenCode")}</p>
      )}
    </Modal>
  );
}
