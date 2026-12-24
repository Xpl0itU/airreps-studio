import { describe, expect, it } from "vitest";
import { senderGroup, senderKey } from "./sender";

const from = (ip: string) =>
  new Request("https://example.test/", { headers: { "CF-Connecting-IP": ip } });

describe("senderGroup", () => {
  it("counts an IPv4 address by itself", () => {
    expect(senderGroup("203.0.113.7")).toBe("203.0.113.7");
    expect(senderGroup("::ffff:203.0.113.7")).toBe("203.0.113.7");
  });

  it("counts a whole IPv6 /64 as one sender, however the address is written", () => {
    const group = "2001:db8:1:2::/64";
    expect(senderGroup("2001:db8:1:2::1")).toBe(group);
    expect(senderGroup("2001:db8:1:2:aaaa:bbbb:cccc:dddd")).toBe(group);
    expect(senderGroup("2001:0DB8:0001:0002:0:0:0:9")).toBe(group);
    expect(senderGroup("2001:db8:1:3::1")).not.toBe(group);
    expect(senderGroup("2001:db8::1")).toBe("2001:db8:0:0::/64");
    expect(senderGroup("::1")).toBe("0:0:0:0::/64");
  });
});

describe("senderKey", () => {
  it("is a hash that changes with the day and the salt and never holds the address", async () => {
    const key = await senderKey(from("2001:db8:1:2::1"), "salt", "2026-12-24");
    expect(key).toMatch(/^[0-9a-f]{32}$/);
    expect(await senderKey(from("2001:db8:1:2::ffff"), "salt", "2026-12-24")).toBe(key);
    expect(await senderKey(from("2001:db8:1:2::1"), "salt", "2026-12-25")).not.toBe(key);
    expect(await senderKey(from("2001:db8:1:2::1"), "other", "2026-12-24")).not.toBe(key);
  });
});
