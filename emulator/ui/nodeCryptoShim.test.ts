/** NIST SHA-256 test vectors for the browser node:crypto shim. */
import { describe, expect, it } from "vitest";
import { createHash, sha256Hex } from "./nodeCryptoShim";

const enc = new TextEncoder();

describe("nodeCryptoShim — SHA-256 (NIST vectors)", () => {
  it("empty message", () => {
    expect(sha256Hex(new Uint8Array(0))).toBe(
      "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855",
    );
  });
  it('"abc"', () => {
    expect(sha256Hex(enc.encode("abc"))).toBe(
      "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
    );
  });
  it("56-byte two-block message", () => {
    expect(sha256Hex(enc.encode("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"))).toBe(
      "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1",
    );
  });
  it("1,000,000 × 'a'", () => {
    expect(sha256Hex(new Uint8Array(1_000_000).fill(0x61))).toBe(
      "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0",
    );
  });
  it("createHash chain matches the direct function and rejects other algorithms", () => {
    expect(createHash("sha256").update(enc.encode("abc")).digest("hex")).toBe(sha256Hex(enc.encode("abc")));
    expect(() => createHash("md5")).toThrow(/only supports sha256/);
  });
});
