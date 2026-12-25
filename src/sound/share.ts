import { encodeSound, type SharedSound } from "../lib/eqShare";
import type { Toast } from "../session";
import { copyText } from "../util";
import { linkFor } from "./link";
import type { Translate } from "./titles";

type ShowToast = (toast: Omit<Toast, "id">) => void;

const linkTo = ({ name, bands, onTop, madeOn }: SharedSound) => linkFor(encodeSound({ name, bands, onTop, madeOn }));

export async function copySoundLink(sound: SharedSound, t: Translate, toast: ShowToast): Promise<void> {
  const ok = await copyText(linkTo(sound));
  toast(ok ? { tone: "success", title: t("sound.linkCopied"), body: t("sound.linkCopiedBody") } : { tone: "warning", title: t("sound.copyFailed") });
}

/** The phone's own share sheet, or the clipboard where there is none. */
export async function shareSound(sound: SharedSound, t: Translate, toast: ShowToast): Promise<void> {
  if (navigator.share) {
    try {
      await navigator.share({ title: sound.name, text: t("sound.shareText", { name: sound.name }), url: linkTo(sound) });
      return;
    } catch (e) {
      // Closing the share sheet is an answer too.
      if ((e as Error).name === "AbortError") return;
    }
  }
  await copySoundLink(sound, t, toast);
}
