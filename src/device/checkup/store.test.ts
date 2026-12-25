import { afterEach, describe, expect, it, vi } from "vitest";
import type { Session } from "../../session";
import { demoSession } from "../../testing/demoSession";
import { readFacts } from "./facts";
import { checkupOf, clearCheckup, startCheckup, updateCheckup } from "./store";

vi.mock("../../session", () => ({}));

let connections = 0;
/** A real connection of a pair with this Bluetooth address. Each call is a new connection. */
async function connected(btAddress: string): Promise<Session> {
  const { session } = await demoSession("huilian");
  const info = { ...session.info, btAddress, serial: btAddress ? "H2TEST0001" : "" };
  return { ...session, id: ++connections, kind: "webserial", info } as Session;
}
const factsOf = async (session: Session) =>
  (await readFacts(session, { headset: false, points: [], onStage: () => {} })).facts;

const PAIR = "0A:1B:2C:3D:4E:5F";

afterEach(clearCheckup);

describe("a check that outlives the connection", () => {
  it("goes on with the same pair, because many steps put the earbuds into the case", async () => {
    const before = await connected(PAIR);
    const { run } = startCheckup(before, "taps");
    updateCheckup(run, { facts: await factsOf(before), answers: [["taps", "left"]] });
    expect(checkupOf(await connected(PAIR))).toMatchObject({ run, answers: [["taps", "left"]] });
  });

  it("does not belong to another pair", async () => {
    const before = await connected(PAIR);
    const { run } = startCheckup(before, "taps");
    updateCheckup(run, { facts: await factsOf(before), answers: [["taps", "left"]] });
    expect(checkupOf(await connected("0A:1B:2C:3D:4E:60"))).toBeNull();
  });

  it("starts over with earbuds that tell nothing to know them by", async () => {
    const before = await connected("");
    const { run } = startCheckup(before, "taps");
    updateCheckup(run, { facts: await factsOf(before), answers: [["taps", "left"]] });
    expect(checkupOf(before)).not.toBeNull();
    expect(checkupOf(await connected(""))).toBeNull();
  });

  it("starts over when the connection ended during the reads", async () => {
    const before = await connected(PAIR);
    const { run } = startCheckup(before, "all");
    expect(checkupOf(await connected(PAIR))).toBeNull();
    const facts = { ...(await factsOf(before)), bothReachable: null };
    updateCheckup(run, { facts });
    expect(checkupOf(await connected(PAIR))).toBeNull();
    // A missing earbud was a real answer. Its first question is what ends the connection.
    updateCheckup(run, { facts: { ...facts, bothReachable: false } });
    expect(checkupOf(await connected(PAIR))).not.toBeNull();
  });
});
