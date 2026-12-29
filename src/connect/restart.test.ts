import { expect, it } from "vitest";
import type { Session } from "../session";
import { DemoTransport } from "../lib/demo/airoha";
import { RaceClient } from "../lib/race";
import { YfyDevice } from "../lib/yfy";
import { isHeySiriDrop } from "./restart";

it("knows a drop that the earbuds make after Hey Siri was switched", async () => {
  const race = new RaceClient(new DemoTransport("705.59"));
  const yfy = new YfyDevice(race);
  await yfy.handshakeAndRead();
  const lost = { chipset: "yfy", yfy } as unknown as Session;
  expect(isHeySiriDrop(lost)).toBe(false);
  await yfy.setGameMode(true);
  expect(isHeySiriDrop(lost)).toBe(false);
  const read = yfy.readSettings.bind(yfy);
  yfy.readSettings = async () => null;
  await expect(yfy.setHeySiri(true)).rejects.toThrow();
  // Not confirmed: Studio must not say that it is saved.
  expect(isHeySiriDrop(lost)).toBe(false);
  yfy.readSettings = read;
  await yfy.setHeySiri(true);
  expect(isHeySiriDrop(lost)).toBe(true);
  // Much later it is a real one.
  expect(isHeySiriDrop(lost, Date.now() + 5_000)).toBe(false);
  // Switched back at once, and gone before that was confirmed.
  yfy.readSettings = async () => null;
  await expect(yfy.setHeySiri(false)).rejects.toThrow();
  expect(isHeySiriDrop(lost)).toBe(false);
  expect(isHeySiriDrop({ chipset: "hr" } as Session)).toBe(false);
  await race.close();
});
