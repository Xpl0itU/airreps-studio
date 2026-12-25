import { reportLog } from "../report/sessionLog";

const text = (e: unknown) => (e instanceof Error ? e.message : String(e));

/** A part of Studio could not be fetched: offline, or replaced by a newer version. */
export class ViewLoadError extends Error {
  constructor(cause: unknown) {
    super(`Could not load a part of Studio: ${text(cause)}`);
    this.name = "ViewLoadError";
  }
}

/** Pauses before a failed download is tried again by itself. */
const RETRY_AFTER_MS = [1000, 4000];

/** Runs an `import()`, and again after a pause when it fails. */
export async function fetchPart<T>(load: () => Promise<T>): Promise<T> {
  for (let attempt = 0; ; attempt++) {
    try {
      return await load();
    } catch (e) {
      if (attempt === RETRY_AFTER_MS.length) {
        reportLog.error("part.load", text(e));
        throw new ViewLoadError(e);
      }
      await new Promise((done) => setTimeout(done, RETRY_AFTER_MS[attempt]));
      // If the browser stored a wrong answer under the file's name, every import gets that
      // again. Chromium names the file in the message.
      const file = /https?:\S+\.js/.exec(text(e))?.[0];
      await globalThis.studioBoot?.refetch(file ? [file] : []);
    }
  }
}
