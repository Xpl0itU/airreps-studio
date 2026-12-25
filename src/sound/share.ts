import { encodeSound, type SharedSound } from "../lib/eqShare";
import type { Toast } from "../session";
import { copyText } from "../util";
import { linkFor } from "./link";
import type { Translate } from "./titles";

type ShowToast = (toast: Omit<Toast, "id">) => void;

export async function copyLink(url: string, t: Translate, toast: ShowToast): Promise<void> {
  const ok = await copyText(url);
  toast(ok ? { tone: "success", title: t("common.linkCopied"), body: t("sound.linkCopiedBody") } : { tone: "warning", title: t("sound.copyFailed") });
}

/** The phone's own share sheet, or the clipboard where there is none. */
export async function shareLink(link: { title: string; text: string; url: string }, t: Translate, toast: ShowToast): Promise<void> {
  if (navigator.share) {
    try {
      await navigator.share(link);
      return;
    } catch (e) {
      // Closing the share sheet is an answer too.
      if ((e as Error).name === "AbortError") return;
    }
  }
  await copyLink(link.url, t, toast);
}

const linkTo = ({ name, bands, onTop, madeOn }: SharedSound) => linkFor(encodeSound({ name, bands, onTop, madeOn }));

export const copySoundLink = (sound: SharedSound, t: Translate, toast: ShowToast) => copyLink(linkTo(sound), t, toast);

export const shareSound = (sound: SharedSound, t: Translate, toast: ShowToast) =>
  shareLink({ title: sound.name, text: t("sound.shareText", { name: sound.name }), url: linkTo(sound) }, t, toast);
