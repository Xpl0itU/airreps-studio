import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { translate } from "../i18n";
import { BluetrumClient } from "./bluetrum";
import { DemoTransport } from "./demo/airoha";
import { HuilianDemoTransport } from "./demo/huilian";
import { HrClient } from "./hr";
import { HuilianClient, isHuilianTimeout, type HuilianEvent } from "./huilian";
import { RaceClient } from "./race";
import { noReply, reasonOf } from "./say";
import { YFY_NVKEY, YfyDevice } from "./yfy";

beforeEach(() => void vi.useFakeTimers());
afterEach(() => void vi.useRealTimers());

/** Runs a request to its end, whatever it waits for. */
async function ended<T>(request: Promise<T>): Promise<T | Error> {
  const result = request.catch((e: Error) => e);
  await vi.advanceTimersByTimeAsync(30_000);
  return result;
}

const silent = () => ({
  kind: "demo" as const,
  name: "silent",
  connected: true,
  write: async () => {},
  onData: () => () => {},
  onDisconnect: () => () => {},
  close: async () => {},
});

describe("a request without an answer", () => {
  it("is explained in plain words, and the log keeps the technical ones", async () => {
    const errors = [
      await ended(new RaceClient(silent()).request(new Uint8Array([0x05, 0x5a, 0x02, 0, 0, 0x0d]), () => true, 40)),
      await ended(new HuilianClient(silent()).sendHex("C009", 40)),
      await ended(new HrClient(silent()).sendAt("AT+CB", "CB=", 40)),
      await ended(new BluetrumClient(silent()).request(new Uint8Array([1]), "ANC", () => null, 40)),
    ];
    for (const e of errors) {
      expect((e as Error).message).toMatch(/timed? ?out/i);
      for (const language of ["en", "zh"] as const) {
        const t = (key: Parameters<typeof translate>[1], params?: Parameters<typeof translate>[2]) => translate(language, key, params);
        expect(reasonOf(t, e)).toBe(translate(language, "session.noAnswer"));
        expect(reasonOf(t, e)).not.toMatch(/0x|AT\+|RACE|time/i);
        // What nobody wrote a text for stays in the log.
        expect(reasonOf(t, new Error("NVKEY 0x1234 status 3"))).toBe(translate(language, "session.unfinished"));
      }
    }
    expect(isHuilianTimeout(errors[1])).toBe(true);
    expect(isHuilianTimeout(noReply("RACE response timed out after 40ms"))).toBe(false);
  });
});

describe("a lost answer on TigerBuilder earbuds", () => {
  it("leaves the version out, and it can be read again on the same connection", async () => {
    const transport = new DemoTransport("705.59-ultra");
    const yfy = new YfyDevice(new RaceClient(transport));
    transport.silentNvkeyReads.add(YFY_NVKEY.FW_VERSION);
    const first = await ended(yfy.handshakeAndRead());
    expect(first).toMatchObject({ info: { firmwareVersion: null, appleModeOff: undefined } });
    transport.silentNvkeyReads.clear();
    // With what else is only read for some versions.
    expect(await ended(yfy.readFirmwareAgain())).toMatchObject({
      firmwareVersion: expect.stringMatching(/705\.59/),
      appleModeOff: expect.any(Boolean),
    });
  });
});

describe("a lost answer on Huilian earbuds", () => {
  /** Earbuds whose answer to `command` is always lost. `arrives`: the change itself is not. */
  async function losing(command: number, arrives: boolean) {
    const transport = new HuilianDemoTransport();
    const client = new HuilianClient(transport);
    await ended(client.handshakeAndRead());
    const events: HuilianEvent[] = [];
    client.onEvent((e) => events.push(e));
    const write = transport.write.bind(transport);
    transport.write = async (data) => {
      if (data[1] === command && arrives) transport.setState(command - 0x10, data.slice(3));
      return data[1] === command ? undefined : write(data);
    };
    return { transport, client, events };
  }
  const CHANGES: Array<[string, number, (c: HuilianClient) => Promise<void>]> = [
    ["noise control", 0x69, (c) => c.setNoiseMode("adaptive")],
    ["Spatial Audio", 0x68, (c) => c.setSpatialMode("fixed")],
    ["a sound preset", 0x66, (c) => c.setAudioPreset(3)],
    ["a long press on the left", 0x6a, (c) => c.setLongPress("L", "03")],
    ["a double tap on the left", 0x6c, (c) => c.setDoubleTap("L", "04")],
    ["a switch", 0x87, (c) => c.setLoudSoundReduction(true)],
  ];

  it.each(CHANGES)("is asked for again after %s", async (_name, command, change) => {
    const done = await losing(command, true);
    done.transport.setState(command - 0x10, new Uint8Array([command === 0x87 ? 0 : 1]));
    expect(await ended(change(done.client))).toBeUndefined();
    expect(done.events).toEqual([]);

    const lost = await losing(command, false);
    lost.transport.setState(command - 0x10, new Uint8Array([command === 0x87 ? 0 : 0x02]));
    expect(await ended(change(lost.client))).toBeInstanceOf(Error);
    // The page goes back to what the earbuds really hold.
    expect(lost.events).toHaveLength(1);

    const dead = await losing(command, true);
    dead.transport.silentCommands.add(command - 0x10);
    expect(isHuilianTimeout(await ended(change(dead.client)))).toBe(true);
    expect(dead.events).toEqual([]);
  });

  it("tells what hearing help holds, or that nobody knows", async () => {
    const { client, transport } = await losing(0x82, false);
    const before = (await ended(client.readHearing())) as NonNullable<Awaited<ReturnType<HuilianClient["readHearing"]>>>;
    const wanted = { ...before, enable: !before.enable };
    expect(await ended(client.writeHearing(wanted))).toEqual(before);
    transport.silentCommands.add(0x72);
    expect(await ended(client.writeHearing(wanted))).toBeNull();
    transport.write = async () => {
      throw new Error("error writing data");
    };
    expect(await ended(client.writeHearing(wanted))).toBeInstanceOf(Error);
  });
});
