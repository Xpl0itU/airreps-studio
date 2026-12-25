import { createHash } from "node:crypto";
import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { fakeSocket, splitBytes, type FakeSocket } from "./testSocket";

const connectMock = vi.hoisted(() => vi.fn());
vi.mock("cloudflare:sockets", () => ({ connect: connectMock }));

import worker from "./index";

const ORIGIN = "https://studio.airpodsreplicas.com";
const IP = "43.138.251.38";
const LEFT_PATH =
  "/profile/upload/2025/07/17/A5G_BY_G23_M03_EQ2_012_20250715_L_FotaPackage_20250717190956A050.bin";
const RIGHT_PATH =
  "/profile/upload/2025/07/17/A5G_BY_G23_M03_EQ2_012_20250715_R_FotaPackage_20250717190947A049.bin";

/** Byte-for-byte shape of the live /upgrade answer (chunked, empty reason phrase). */
function upgradeReply(host = IP): string {
  const json = JSON.stringify({
    msg: "操作成功",
    code: 0,
    data: {
      rightVersion: "012",
      rightUrl: `http://${host}${RIGHT_PATH}`,
      gray: "",
      leftVersion: "012",
      leftRul: `http://${host}${LEFT_PATH}`,
      remark: "更新说明：优化了一些bug。",
    },
  });
  const len = new TextEncoder().encode(json).byteLength;
  return (
    "HTTP/1.1 200 \r\nContent-Type: application/json\r\nTransfer-Encoding: chunked\r\n" +
    "Date: Tue, 15 Dec 2026 03:53:27 GMT\r\nConnection: close\r\n\r\n" +
    `${len.toString(16)}\r\n${json}\r\n0\r\n\r\n`
  );
}

const BLOCK_302 =
  "HTTP/1.1 302 Found\r\nLocation: https://dnspod.qcloud.com/static/webblock.html?d=bs-ota.airpodsreplicas.com\r\n" +
  "Content-Length: 0\r\nConnection: close\r\n\r\n";

function serve(...fakes: FakeSocket[]) {
  for (const f of fakes) connectMock.mockImplementationOnce(() => f.socket);
}

/** A limiter binding that allows `limit` calls per key and remembers the keys. */
function fakeLimiter(limit: number) {
  const calls = new Map<string, number>();
  return {
    calls,
    limit: async ({ key }: { key: string }) => {
      calls.set(key, (calls.get(key) ?? 0) + 1);
      return { success: calls.get(key)! <= limit };
    },
  };
}

/** `caches.default` in memory. Like the real one it only keeps answers to GET requests. */
function fakeCache() {
  const entries = new Map<string, Response>();
  return {
    entries,
    match: async (request: Request) => entries.get(request.url)?.clone(),
    put: async (request: Request, response: Response) => {
      if (request.method !== "GET") throw new TypeError("only GET can be cached");
      entries.set(request.url, response);
    },
  };
}

function makeEnv(limit = 1000) {
  return {
    CHECK_LIMITER: fakeLimiter(limit),
    DOWNLOAD_LIMITER: fakeLimiter(limit),
    STARFUN_USER: "studio",
    STARFUN_PASS: "not-a-real-password",
  };
}

let env: ReturnType<typeof makeEnv>;
let cache: ReturnType<typeof fakeCache>;
let fetchSpy: ReturnType<typeof vi.fn>;

async function call(path: string, init: RequestInit = {}) {
  const headers = new Headers(init.headers);
  headers.set("Origin", ORIGIN);
  const pending: Promise<unknown>[] = [];
  const response = await worker.fetch(
    new Request(`https://ota.airpodsreplicas.com${path}`, { ...init, headers }),
    env as never,
    { waitUntil: (p: Promise<unknown>) => pending.push(p) } as unknown as ExecutionContext,
  );
  await Promise.all(pending);
  return response;
}

beforeEach(() => {
  connectMock.mockReset();
  env = makeEnv();
  cache = fakeCache();
  vi.stubGlobal("caches", { default: cache });
  vi.spyOn(console, "log").mockImplementation(() => {});
  fetchSpy = vi.fn(async () => new Response("unexpected fetch", { status: 599 }));
  vi.stubGlobal("fetch", fetchSpy);
  // Workers global; a pass-through is enough to observe what the handler streams.
  vi.stubGlobal(
    "FixedLengthStream",
    class extends TransformStream<Uint8Array, Uint8Array> {
      constructor(readonly expectedLength: number) {
        super();
      }
    },
  );
});

afterEach(() => {
  vi.unstubAllGlobals();
  vi.restoreAllMocks();
  vi.useRealTimers();
});

describe("/bullsuper/check over the socket", () => {
  it("returns left/right proxy files from the IP-addressed server", async () => {
    const fake = fakeSocket(splitBytes(upgradeReply(), 37));
    serve(fake);
    const res = await call("/bullsuper/check?otaVersion=VER=A5G_BY_G23_M03_EQ2_011");
    const body = (await res.json()) as Record<string, unknown>;

    expect(res.status).toBe(200);
    expect(body).toMatchObject({
      ok: true,
      vendor: "bullsuper",
      deviceType: "A5G_BY_G23_M03_EQ2",
      currentVersion: 11,
      leftVersion: 12,
      rightVersion: 12,
      isUpdateAvailable: true,
      files: [
        { role: "left", filename: LEFT_PATH.split("/").pop(), proxyPath: `/download?vendor=bullsuper&path=${encodeURIComponent(LEFT_PATH)}` },
        { role: "right", filename: RIGHT_PATH.split("/").pop(), proxyPath: `/download?vendor=bullsuper&path=${encodeURIComponent(RIGHT_PATH)}` },
      ],
    });
    expect(connectMock).toHaveBeenCalledWith({ hostname: IP, port: 80 });
    expect(fake.written()).toMatch(
      /^GET \/upgrade\?deviceType=A5G_BY_G23_M03_EQ2&gray= HTTP\/1\.1\r\nHost: 43\.138\.251\.38\r\n/,
    );
    expect(fake.written()).toContain("\r\nConnection: close\r\n");
    expect(fetchSpy).not.toHaveBeenCalled();
  });

  it("still accepts URLs that name the old alias host in upstream JSON", async () => {
    serve(fakeSocket([upgradeReply("bs-ota.airpodsreplicas.com")]));
    const body = (await (await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_011")).json()) as {
      files: unknown[];
    };
    expect(body.files).toHaveLength(2);
  });

  it("refuses an upstream 302 instead of following it", async () => {
    serve(fakeSocket([BLOCK_302]));
    const res = await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_011");
    expect(res.status).toBe(502);
    expect(await res.json()).toMatchObject({ ok: false, error: "BullSuper server returned HTTP 302" });
    expect(connectMock).toHaveBeenCalledTimes(1);
  });

  it("reports parser failures as a 502", async () => {
    serve(fakeSocket(["not http at all\r\n\r\n"]));
    const res = await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_011");
    expect(res.status).toBe(502);
    expect(((await res.json()) as { error: string }).error).toMatch(/^BullSuper check failed: Malformed/);
  });

  it("rejects bad input without opening a socket", async () => {
    const res = await call("/bullsuper/check?otaVersion=A5G_BY");
    expect(res.status).toBe(400);
    expect(connectMock).not.toHaveBeenCalled();
  });
});

describe("/download?vendor=bullsuper over the socket", () => {
  const firmware = new Uint8Array(4096).map((_, i) => (i * 31 + 7) & 0xff);
  const sha = (b: Uint8Array) => createHash("sha256").update(b).digest("hex");
  const head = (status: string, extra: string) =>
    `HTTP/1.1 ${status}\r\nAccept-Ranges: bytes\r\nContent-Type: application/octet-stream\r\n${extra}\r\n`;

  it("streams the full file with its Content-Length", async () => {
    const fake = fakeSocket([head("200 ", `Content-Length: ${firmware.length}\r\n`), ...splitBytes(firmware, 1000)]);
    serve(fake);
    const res = await call(`/download?vendor=bullsuper&path=${encodeURIComponent(LEFT_PATH)}`);
    const got = new Uint8Array(await res.arrayBuffer());

    expect(res.status).toBe(200);
    expect(res.headers.get("content-length")).toBe(String(firmware.length));
    expect(res.headers.get("accept-ranges")).toBe("bytes");
    expect(res.headers.get("content-disposition")).toBe(
      `attachment; filename="${LEFT_PATH.split("/").pop()}"`,
    );
    expect(res.headers.get("access-control-allow-origin")).toBe(ORIGIN);
    expect(sha(got)).toBe(sha(firmware));
    expect(fake.written()).toMatch(new RegExp(`^GET ${LEFT_PATH} HTTP/1\\.1\\r\\nHost: 43\\.138\\.251\\.38\\r\\n`));
    expect(fake.written()).not.toContain("Range:");
    expect(fetchSpy).not.toHaveBeenCalled();
  });

  it("passes Range through and returns 206 with Content-Range", async () => {
    const part = firmware.slice(100, 1100);
    const fake = fakeSocket([
      head("206 ", `Content-Range: bytes 100-1099/${firmware.length}\r\nContent-Length: 1000\r\n`),
      part,
    ]);
    serve(fake);
    const res = await call(`/download?vendor=bullsuper&path=${encodeURIComponent(LEFT_PATH)}`, {
      headers: { Range: "bytes=100-1099" },
    });
    expect(fake.written()).toContain("\r\nRange: bytes=100-1099\r\n");
    expect(res.status).toBe(206);
    expect(res.headers.get("content-range")).toBe(`bytes 100-1099/${firmware.length}`);
    expect(res.headers.get("content-length")).toBe("1000");
    expect(sha(new Uint8Array(await res.arrayBuffer()))).toBe(sha(part));
  });

  it("answers HEAD without a body", async () => {
    serve(fakeSocket([head("200 ", `Content-Length: ${firmware.length}\r\n`)], { hang: true }));
    const res = await call(`/download?vendor=bullsuper&path=${encodeURIComponent(LEFT_PATH)}`, {
      method: "HEAD",
    });
    expect(res.status).toBe(200);
    expect(res.body).toBeNull();
  });

  it("refuses upstream redirects", async () => {
    serve(fakeSocket([BLOCK_302]));
    const res = await call(`/download?vendor=bullsuper&path=${encodeURIComponent(LEFT_PATH)}`);
    expect(res.status).toBe(502);
    expect(await res.json()).toMatchObject({ error: "Upstream redirects are not permitted" });
  });

  it("maps upstream 404 to 404", async () => {
    serve(fakeSocket(["HTTP/1.1 404 \r\nContent-Length: 0\r\n\r\n"]));
    const res = await call(`/download?vendor=bullsuper&path=${encodeURIComponent(LEFT_PATH)}`);
    expect(res.status).toBe(404);
  });

  it("refuses files over the firmware size cap", async () => {
    serve(fakeSocket([head("200 ", `Content-Length: ${64 * 1024 * 1024}\r\n`)], { hang: true }));
    const res = await call(`/download?vendor=bullsuper&path=${encodeURIComponent(LEFT_PATH)}`);
    expect(res.status).toBe(502);
    expect(((await res.json()) as { error: string }).error).toMatch(/exceeds size limit/);
  });

  it("rejects paths outside /profile/upload/ and non-firmware files without connecting", async () => {
    for (const path of [
      "/etc/passwd.bin",
      "/profile/upload/../../x.bin",
      "/profile/upload/2025/a.txt",
      "/profile/upload/a.bin?x=1",
      "//evil.example/profile/upload/a.bin",
      "/profile/upload/a\r\nHost: evil/b.bin",
    ]) {
      const res = await call(`/download?vendor=bullsuper&path=${encodeURIComponent(path)}`);
      expect(res.status, path).toBe(400);
    }
    expect(connectMock).not.toHaveBeenCalled();
  });

  it("keeps fetch for the other vendors", async () => {
    fetchSpy.mockResolvedValueOnce(
      new Response(new Uint8Array([1, 2, 3]), { status: 200, headers: { "Content-Length": "3" } }),
    );
    const res = await call(
      `/download?vendor=flycc&path=${encodeURIComponent("/tws_fota_bin/S505/AB1562AE/x/x_left_FotaPackage.bin")}`,
    );
    expect(res.status).toBe(200);
    expect(fetchSpy).toHaveBeenCalledTimes(1);
    expect(String(fetchSpy.mock.calls[0][0])).toMatch(/^http:\/\/twsfota\.198509\.xyz\//);
    expect(connectMock).not.toHaveBeenCalled();
  });
});

/** A StarFun server that knows one firmware. `tokens` are the logins it still accepts. */
function serveStarfun(tokens: Set<string>) {
  const seen = { logins: 0, updateUrls: [] as URL[] };
  fetchSpy.mockImplementation(async (input: string, init?: RequestInit) => {
    const url = new URL(input);
    if (url.pathname === "/api/v1/authentication/user") {
      seen.logins += 1;
      const tokenId = `token-${seen.logins}`;
      tokens.add(tokenId);
      return Response.json({ tokenId });
    }
    seen.updateUrls.push(url);
    if (!tokens.has(new Headers(init?.headers).get("Authorization") ?? "")) {
      return new Response("expired", { status: 401 });
    }
    return Response.json({
      version: "2.0.0",
      url: "https://ota.starfun.fun/api/data/update/h2s/h2s_2.0.0.bin",
      comment: "fixes",
    });
  });
  return seen;
}

describe("/starfun/check", () => {
  // The login lives as long as the worker instance, so every test starts after the last one ended.
  let clock = Date.parse("2026-12-24T10:00:00Z");
  beforeEach(() => {
    clock += 60 * 60_000;
    vi.useFakeTimers({ toFake: ["Date"], now: clock });
  });

  it("never sends an earbud address to the vendor, and still answers old site versions", async () => {
    const seen = serveStarfun(new Set());
    const paths = [
      "/starfun/check?model=h2s&version=1.0.0&mac=02%3A00%3A5E%3A10%3A20%3A30",
      "/starfun/check?model=h2s&version=1.0.1&mac=not+an+address%21",
      "/starfun/check?model=h2s&version=1.0.2",
    ];
    for (const path of paths) {
      const res = await call(path);
      expect(res.status).toBe(200);
      expect(await res.json()).toMatchObject({ ok: true, latestVersion: "2.0.0", isUpdateAvailable: true });
    }
    expect(seen.updateUrls).toHaveLength(3);
    for (const url of seen.updateUrls) {
      expect(url.searchParams.get("deviceid")).toBe("00:00:00:00:00:00");
      expect(url.href).not.toMatch(/5E|address/i);
    }
  });

  it("logs in once for many checks, and once more when the login is old", async () => {
    const seen = serveStarfun(new Set());
    await call("/starfun/check?model=h2s&version=1.0.0");
    await call("/starfun/check?model=h2s&version=1.0.1");
    expect(seen.logins).toBe(1);
    vi.setSystemTime(clock + 11 * 60_000);
    await call("/starfun/check?model=h2s&version=1.0.2");
    expect(seen.logins).toBe(2);
  });

  it("logs in again when the server refuses the kept login, but only once", async () => {
    const tokens = new Set<string>();
    const seen = serveStarfun(tokens);
    await call("/starfun/check?model=h2s&version=1.0.0");
    tokens.clear();
    expect((await call("/starfun/check?model=h2s&version=1.0.1")).status).toBe(200);
    expect(seen.logins).toBe(2);

    fetchSpy.mockImplementation(async (input: string) =>
      input.includes("authentication")
        ? Response.json({ tokenId: "refused" })
        : new Response("no", { status: 401 }),
    );
    fetchSpy.mockClear();
    expect((await call("/starfun/check?model=h2s&version=1.0.2")).status).toBe(502);
    expect(fetchSpy).toHaveBeenCalledTimes(3);
  });
});

describe("kept check answers", () => {
  it("asks the vendor once for the same question, and never keeps a failure", async () => {
    serve(fakeSocket([upgradeReply()]));
    const first = await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_011");
    const second = await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_011&cachebust=1");
    expect(await second.json()).toEqual(await first.json());
    expect(second.headers.get("Access-Control-Allow-Origin")).toBe(ORIGIN);
    expect(connectMock).toHaveBeenCalledTimes(1);

    serve(fakeSocket([BLOCK_302]));
    expect((await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_009")).status).toBe(502);
    serve(fakeSocket([upgradeReply()]));
    expect((await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_009")).status).toBe(200);
  });

  it("still answers when the cache is down", async () => {
    vi.spyOn(console, "warn").mockImplementation(() => {});
    const down = async () => {
      throw new Error("cache down");
    };
    vi.stubGlobal("caches", { default: { match: down, put: down } });
    serve(fakeSocket([upgradeReply()]));
    expect((await call("/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_011")).status).toBe(200);
  });

  it("does not keep firmware files", async () => {
    fetchSpy.mockResolvedValue(new Response("firmware", { status: 200 }));
    const res = await call(`/download?vendor=starfun&path=${encodeURIComponent("/api/data/update/h2s/a.bin")}`);
    expect(await res.text()).toBe("firmware");
    expect(cache.entries.size).toBe(0);
  });
});

describe("rate limits", () => {
  const CHECK = "/bullsuper/check?otaVersion=A5G_BY_G23_M03_EQ2_011";
  const DOWNLOAD = `/download?vendor=starfun&path=${encodeURIComponent("/api/data/update/h2s/a.bin")}`;
  const from = (ip: string) => ({ headers: { "CF-Connecting-IP": ip } });

  it("stops one sender with a plain answer, and lets others through", async () => {
    env = makeEnv(2);
    connectMock.mockImplementation(() => fakeSocket([upgradeReply()]).socket);
    expect((await call(CHECK, from("2001:db8:1:2::1"))).status).toBe(200);
    expect((await call(CHECK, from("2001:db8:1:2::2"))).status).toBe(200);

    const refused = await call(CHECK, from("2001:db8:1:2::3"));
    expect(refused.status).toBe(429);
    expect(refused.headers.get("Retry-After")).toBe("60");
    expect(refused.headers.get("Access-Control-Expose-Headers")).toContain("Retry-After");
    expect(refused.headers.get("Access-Control-Allow-Origin")).toBe(ORIGIN);
    expect(await refused.json()).toMatchObject({ ok: false, code: "rate_limited" });

    expect((await call(CHECK, from("2001:db8:1:3::1"))).status).toBe(200);
    for (const key of env.CHECK_LIMITER.calls.keys()) expect(key).toMatch(/^[0-9a-f]{32}$/);
  });

  it("counts downloads apart from checks, and never the health page", async () => {
    env = makeEnv(1);
    fetchSpy.mockImplementation(async () => new Response("firmware", { status: 200 }));
    serve(fakeSocket([upgradeReply()]));
    expect((await call(CHECK, from("203.0.113.7"))).status).toBe(200);
    expect((await call(DOWNLOAD, from("203.0.113.7"))).status).toBe(200);
    expect((await call(DOWNLOAD, from("203.0.113.7"))).status).toBe(429);
    for (let i = 0; i < 3; i++) expect((await call("/health", from("203.0.113.7"))).status).toBe(200);
  });

  it("lets everyone through when the limiter is down", async () => {
    vi.spyOn(console, "warn").mockImplementation(() => {});
    env.DOWNLOAD_LIMITER.limit = async () => {
      throw new Error("limiter down");
    };
    fetchSpy.mockResolvedValue(new Response("firmware", { status: 200 }));
    expect((await call(DOWNLOAD)).status).toBe(200);
  });
});

describe("what the log keeps", () => {
  it("one line per request, without address, query string or path", async () => {
    const log = vi.mocked(console.log);
    fetchSpy.mockResolvedValue(new Response("firmware", { status: 200 }));
    const ip = { headers: { "CF-Connecting-IP": "203.0.113.7" } };
    await call(`/download?vendor=starfun&path=${encodeURIComponent("/api/data/update/h2s/a.bin")}`, ip);
    await call("/download?vendor=someone%40example.test&path=x", ip);
    await call("/private/02:00:5E:10:20:30", ip);
    const lines = log.mock.calls.map(([line]) => JSON.parse(line as string) as Record<string, unknown>);
    expect(lines).toMatchObject([
      { event: "request", route: "download", vendor: "starfun", status: 200 },
      { event: "request", route: "download", vendor: null, status: 400 },
      { event: "request", route: "other", vendor: null, status: 404 },
    ]);
    for (const line of lines) {
      expect(Object.keys(line).sort()).toEqual(["event", "kept", "ms", "route", "status", "vendor"]);
    }
  });
});
