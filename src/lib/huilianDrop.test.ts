import { expect, it } from "vitest";
import { HuilianClient, isHuilianTimeout } from "./huilian";
import type { ByteTransport } from "./race";
import { StudioError } from "./say";

/** Earbuds that never answer, and whose link can be cut. */
function silentLink() {
  const lost = new Set<() => void>();
  const link: ByteTransport & { drop(): void } = {
    kind: "webserial",
    name: "test",
    connected: true,
    write: async () => {},
    onData: () => () => {},
    onDisconnect: (cb) => {
      lost.add(cb);
      return () => lost.delete(cb);
    },
    close: async () => {},
    drop: () => lost.forEach((cb) => cb()),
  };
  return { link, lost };
}

it("gives up on a request at once when the link drops, and not as a timeout", async () => {
  const { link, lost } = silentLink();
  const client = new HuilianClient(link);
  const answer = client.sendHex("C009", 60_000).catch((e: unknown) => e);
  await Promise.resolve();
  link.drop();
  const error = await answer;
  // A timeout reads as "these earbuds don't have that setting", which a lost link doesn't say.
  expect(error).toBeInstanceOf(StudioError);
  expect(isHuilianTimeout(error)).toBe(false);
  await client.close();
  expect(lost.size).toBe(0);
});
