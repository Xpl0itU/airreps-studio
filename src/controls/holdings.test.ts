import { describe, expect, it } from "vitest";
import type { YfySettings } from "../lib/yfy";
import type { Session } from "../session";
import { fakeStudio, hrDemo, huilianDemo, tigerBuilderDemo } from "../testing/demo";
import { holdingsOf, type Holding } from "./holdings";
import { controlItems } from "./useControlItems";

function held(session: Session): Map<string, Holding> {
  const { api } = fakeStudio(session);
  const all = controlItems(api, session).flatMap((item) => holdingsOf(api.t, item));
  expect(new Set(all.map((h) => h.id)).size).toBe(all.length);
  return new Map(all.map((h) => [h.id, h]));
}

const PAIRS = [
  ["TigerBuilder", async () => (await tigerBuilderDemo()).session],
  ["Huilian", async () => (await huilianDemo()).session],
  ["HR", async () => (await hrDemo()).session],
] as const;

describe("the plain values of the settings", () => {
  it.each(PAIRS)("have words for what %s earbuds hold, and none for what they can't hold", async (_, open) => {
    for (const [id, { now, words }] of held(await open())) {
      for (const value of now ?? []) expect(words(value), `${id} ${value}`).toBeTruthy();
      expect(words("no such value"), id).toBeNull();
      expect(words(1000), id).toBeNull();
    }
  });

  it("name a press the same in every family", async () => {
    const tb = (await tigerBuilderDemo()).session;
    tb.settings = { ...tb.settings, doubleTapL: 1, doubleTapR: 4 };
    const hl = (await huilianDemo()).session;
    hl.settings = { ...hl.settings, doubleTapLeft: "03", doubleTapRight: "01" };
    for (const session of [tb, hl]) expect(held(session).get("press.2")!.now).toEqual(["playPause", "nothing"]);
  });

  it("write only the side that changes", async () => {
    const { session } = await tigerBuilderDemo();
    const before = session.settings;
    const other = before.doubleTapL === 1 ? "next" : "playPause";
    expect(await held(session).get("press.2")!.set([other, held(session).get("press.2")!.now![1]])).toBe(true);
    const changed = (Object.keys(before) as Array<keyof YfySettings>).filter(
      (k) => k !== "raw" && session.settings[k] !== before[k],
    );
    expect(changed).toEqual(["doubleTapL"]);

    const { pressSensitivityL: left } = session.settings;
    expect(await held(session).get("pressStrength")!.set([left, 33])).toBe(true);
    expect([session.settings.pressSensitivityL, session.settings.pressSensitivityR]).toEqual([left, 33]);
  });

  it("are sent once more when asked for as they are, because the first answer got lost", async () => {
    const { session, transport } = await hrDemo();
    const before = transport.sentCommands.length;
    for (const id of ["press.hold", "pressStrength", "game"]) {
      const setting = held(session).get(id)!;
      expect(await setting.set(setting.now!), id).toBe(true);
    }
    const sent = transport.sentCommands.slice(before).filter((c) => c.includes("="));
    expect(sent.map((c) => c.slice(0, 5))).toEqual(["AT+CI", "AT+CI", "AT+CJ", "AT+CL"]);
  });

  it("put back a press Studio has no name for", async () => {
    const { session } = await tigerBuilderDemo();
    session.settings = { ...session.settings, tripleTapL: 9 };
    const press = held(session).get("press.3")!;
    expect(press.now![0]).toBe(9);
    expect(press.words(9)).toBeNull();
  });

  it("are missing where the firmware takes a change and does nothing", async () => {
    const works = held((await tigerBuilderDemo("865.8")).session);
    const ignores = held((await tigerBuilderDemo("865.10")).session);
    const gone = [...works.keys()].filter((id) => !ignores.has(id));
    expect(gone.length).toBeGreaterThan(0);
    expect(gone).not.toContain("noise");
  });

  it("ask the earbuds for the volume of their own sounds", async () => {
    const { session } = await tigerBuilderDemo();
    const volume = () => held(session).get("chimeVolume")!;
    expect(volume().now).toBeNull();
    const [level] = (await volume().read!())! as number[];
    const next = level === 3 ? 4 : 3;
    expect(await volume().set([next])).toBe(true);
    expect(await volume().read!()).toEqual([next]);
  });

  it("are not known where the earbuds did not answer", async () => {
    const { session } = await hrDemo();
    session.settings = { ...session.settings, ancMode: null, keyLeft: null, pressSensitivityLeft: null };
    const all = held(session);
    for (const id of ["noise", "press.hold", "pressStrength"]) expect(all.get(id)!.now, id).toBeNull();
  });
});
