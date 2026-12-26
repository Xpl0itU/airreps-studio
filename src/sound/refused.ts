import type { Toast } from "../session";
import type { Translate } from "./titles";

/** Says that the browser did not store what the owner wanted to keep or change in a list of their own. */
export const refusedToast = (t: Translate): Omit<Toast, "id"> => ({
  tone: "warning",
  title: t("sound.refused"),
  body: t("sound.refusedBody"),
});
