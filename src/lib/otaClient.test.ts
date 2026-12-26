import { afterEach, describe, expect, it, vi } from "vitest";
import {
  STUDIO_OTA_PROXY_URL,
  buildOtaDownloadUrl,
  checkBullsuperOfficialOta,
  checkFlyccOfficialOta,
  checkStarfunOfficialOta,
  downloadOtaBinary,
} from "./otaClient";
import { saying } from "./testing/flashLines";

describe("otaClient", () => {
  const origFetch = globalThis.fetch;

  afterEach(() => {
    globalThis.fetch = origFetch;
    vi.restoreAllMocks();
  });

  it("builds safe relative download URLs and blocks external URL injection", () => {
    expect(buildOtaDownloadUrl("/download?vendor=flycc&path=a.bin")).toBe(
      `${STUDIO_OTA_PROXY_URL}/download?vendor=flycc&path=a.bin`,
    );
    expect(
      buildOtaDownloadUrl(
        "download?vendor=starfun&path=fw.up",
        "https://ota.example.test/",
      ),
    ).toBe("https://ota.example.test/download?vendor=starfun&path=fw.up");
    expect(() =>
      buildOtaDownloadUrl("https://evil.example.com/payload.bin"),
    ).toThrow(/non-relative/i);
    expect(() =>
      buildOtaDownloadUrl("http://169.254.169.254/latest/meta-data"),
    ).toThrow(/non-relative/i);
  });

  it("queries FlyCC official OTA endpoint with version and chip", async () => {
    const fetchMock = vi.fn().mockResolvedValue(
      new Response(
        JSON.stringify({
          ok: true,
          vendor: "flycc",
          project: "S605",
          chip: "AB1571AM",
          currentVersion: "V310.1.605.20",
          latestVersion: "V310.1.605.27",
          isUpdateAvailable: true,
          mode: "unified",
          files: [
            {
              role: "unified",
              filename: "V310.1.605.27_fota.bin",
              proxyPath:
                "/download?vendor=flycc&path=tws_fota_bin/AB157x/S605/AB1571AM/V310.1.605.27_fota/V310.1.605.27_fota.bin",
            },
          ],
        }),
        { status: 200, headers: { "content-type": "application/json" } },
      ),
    );
    globalThis.fetch = fetchMock as unknown as typeof fetch;

    const res = await checkFlyccOfficialOta("V310.1.605.20", "AB1571AM");
    expect(res.project).toBe("S605");
    expect(res.isUpdateAvailable).toBe(true);
    expect(res.files).toHaveLength(1);
    expect(String(fetchMock.mock.calls[0][0])).toContain(
      "/flycc/check?version=V310.1.605.20&chip=AB1571AM",
    );
  });

  it("forwards AB1562 project, company, and module parameters for multi-branch FlyCC OTA", async () => {
    const fetchMock = vi.fn().mockResolvedValue(
      new Response(
        JSON.stringify({
          ok: true,
          vendor: "flycc",
          project: "S505",
          chip: "AB1562AE",
          currentVersion: "31.6.505.109",
          latestVersion: "V310.6.505.153",
          isUpdateAvailable: true,
          mode: "dual-lr",
          files: [
            { role: "left", filename: "L.bin", proxyPath: "/download?vendor=flycc&path=L.bin" },
            { role: "right", filename: "R.bin", proxyPath: "/download?vendor=flycc&path=R.bin" },
          ],
        }),
        { status: 200, headers: { "content-type": "application/json" } },
      ),
    );
    globalThis.fetch = fetchMock as unknown as typeof fetch;

    const res = await checkFlyccOfficialOta("31.6.505.109", "AB1562AE", {
      project: "S505",
      company: "S505_cc ultra",
      module: "AB1562AE_ENC+_L",
    });
    expect(res.mode).toBe("dual-lr");
    const calledUrl = new URL(String(fetchMock.mock.calls[0][0]));
    expect(calledUrl.searchParams.get("version")).toBe("31.6.505.109");
    expect(calledUrl.searchParams.get("chip")).toBe("AB1562AE");
    expect(calledUrl.searchParams.get("project")).toBe("S505");
    expect(calledUrl.searchParams.get("company")).toBe("S505_cc ultra");
    expect(calledUrl.searchParams.get("module")).toBe("AB1562AE_ENC+_L");
  });

  it("queries StarFun and BullSuper endpoints and throws on worker error", async () => {
    const fetchMock = vi
      .fn()
      .mockResolvedValueOnce(
        new Response(
          JSON.stringify({
            ok: true,
            vendor: "starfun",
            model: "h2sultra",
            currentVersion: "2610141138",
            latestVersion: "2610150001",
            isUpdateAvailable: true,
            file: {
              filename: "2610150001.up",
              proxyPath: "/download?vendor=starfun&path=2610150001.up",
            },
          }),
          { status: 200 },
        ),
      )
      .mockResolvedValueOnce(
        new Response(
          JSON.stringify({
            ok: true,
            vendor: "bullsuper",
            deviceType: "A3G_BY_G02_SY22_EQ0",
            leftVersion: 208,
            rightVersion: 208,
            isUpdateAvailable: true,
            files: [
              {
                role: "left",
                filename: "L.bin",
                proxyPath: "/download?vendor=bullsuper&path=L.bin",
              },
              {
                role: "right",
                filename: "R.bin",
                proxyPath: "/download?vendor=bullsuper&path=R.bin",
              },
            ],
          }),
          { status: 200 },
        ),
      )
      .mockResolvedValueOnce(
        new Response(JSON.stringify({ ok: false, error: "Unknown project" }), {
          status: 400,
        }),
      );
    globalThis.fetch = fetchMock as unknown as typeof fetch;

    const sf = await checkStarfunOfficialOta(
      "h2sultra",
      "2610141138",
    );
    expect(sf.file?.filename).toBe("2610150001.up");
    // The Bluetooth address of the earbuds never leaves Studio.
    const asked = new URL(String(fetchMock.mock.calls[0][0]));
    expect([...asked.searchParams.keys()]).toEqual(["model", "version"]);

    const bs = await checkBullsuperOfficialOta("A3G_BY_G02_SY22_EQ0_V1");
    expect(bs.files).toHaveLength(2);

    await expect(checkFlyccOfficialOta("INVALID")).rejects.toEqual(
      saying("flash.online.checkFailed", "Unknown project"),
    );
  });

  it("tells a missing internet connection from a server that said no", async () => {
    const answers = (answer: () => Promise<Response>) => {
      globalThis.fetch = vi.fn(answer) as unknown as typeof fetch;
    };
    answers(() => Promise.reject(new TypeError("Failed to fetch")));
    await expect(checkBullsuperOfficialOta("V1")).rejects.toEqual(
      saying("flash.online.unreachable", "Failed to fetch"),
    );
    await expect(downloadOtaBinary("/a.bin")).rejects.toEqual(saying("flash.online.unreachable"));
    // An error page is not JSON.
    answers(async () => new Response("<html>", { status: 502 }));
    await expect(checkBullsuperOfficialOta("V1")).rejects.toEqual(
      saying("flash.online.checkFailed", "HTTP 502"),
    );
    await expect(downloadOtaBinary("/a.bin")).rejects.toEqual(
      saying("flash.online.downloadFailed", "HTTP 502"),
    );
    answers(async () => new Response('{"ok":false,"error":"slow down"}', { status: 429 }));
    await expect(checkBullsuperOfficialOta("V1")).rejects.toEqual(saying("flash.online.busy"));
  });

  it("says so when the connection breaks in the middle of a download", async () => {
    let sent = false;
    const stream = new ReadableStream<Uint8Array>({
      pull(controller) {
        if (sent) return controller.error(new TypeError("network error"));
        sent = true;
        controller.enqueue(new Uint8Array([1, 2, 3, 4]));
      },
    });
    globalThis.fetch = vi.fn(async () => new Response(stream)) as unknown as typeof fetch;
    const loaded: number[] = [];
    await expect(downloadOtaBinary("/a.bin", (bytes) => loaded.push(bytes))).rejects.toEqual(
      saying("flash.online.interrupted", "network error"),
    );
    expect(loaded).toEqual([4]);
  });

  it("streams binary downloads with accurate progress callbacks", async () => {
    const part1 = new Uint8Array([1, 2, 3, 4]);
    const part2 = new Uint8Array([5, 6, 7]);
    const stream = new ReadableStream<Uint8Array>({
      start(controller) {
        controller.enqueue(part1);
        controller.enqueue(part2);
        controller.close();
      },
    });
    globalThis.fetch = vi.fn().mockResolvedValue(
      new Response(stream, {
        status: 200,
        headers: { "content-length": "7" },
      }),
    ) as unknown as typeof fetch;

    const progress: Array<[number, number]> = [];
    const bytes = await downloadOtaBinary(
      "/download?vendor=flycc&path=test.bin",
      (loaded, total) => progress.push([loaded, total]),
    );
    expect(Array.from(bytes)).toEqual([1, 2, 3, 4, 5, 6, 7]);
    expect(progress).toEqual([
      [4, 7],
      [7, 7],
    ]);
  });
});
