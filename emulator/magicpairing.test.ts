/**
 * MagicPairing reference-model tests (emulator/magicpairing.ts).
 *
 * The SIV and CMAC implementations are validated against the published
 * RFC 5297 Appendix A and RFC 4493 test vectors — the same constructions
 * the upstream v1.5.0 firmware patch implements in C (siv_crypto.c) with no
 * tests of its own. The KDF / RPA / NV-record tests pin the patch-specific
 * behaviour documented in docs/icloud-connect-analysis.md.
 */
import { describe, expect, it } from "vitest";
import {
  aes128Cmac,
  aes128Ecb,
  applyDeleteKeys,
  aesSivDecrypt,
  aesSivDecryptNoAd,
  aesSivEncrypt,
  aesSivEncryptNoAd,
  deriveBleRpa,
  kdf1Ratchet,
  kdf2SivKey,
  kdf3LinkKey,
  mpNvRecordLooksValid,
  parseMpNvRecord,
  serializeMpNvRecord,
  MP_CASE_ENABLED,
  MP_CASE_INIT,
  MP_CASE_VOLUME_DEFAULT,
  MP_NV_MAGIC,
  MP_NV_RECORD_SIZE,
  MP_PROV_HAS_HINT,
  MP_PROV_HAS_KEY,
  MP_PROV_MASK,
  type MpNvRecord,
} from "./magicpairing";

const hex = (s: string) => new Uint8Array(Buffer.from(s.replace(/\s+/g, ""), "hex"));
const toHex = (b: Uint8Array) => Buffer.from(b).toString("hex");

describe("AES-128-CMAC (RFC 4493)", () => {
  const key = hex("2b7e151628aed2a6abf7158809cf4f3c");
  it("matches the RFC 4493 example vectors", () => {
    expect(toHex(aes128Cmac(key, hex("")))).toBe("bb1d6929e95937287fa37d129b756746");
    expect(toHex(aes128Cmac(key, hex("6bc1bee22e409f96e93d7e117393172a")))).toBe(
      "070a16b46b4d4144f79bdd9dd04a287c",
    );
    expect(
      toHex(
        aes128Cmac(
          key,
          hex(
            "6bc1bee22e409f96e93d7e117393172a" +
              "ae2d8a571e03ac9c9eb76fac45af8e51" +
              "30c81c46a35ce411",
          ),
        ),
      ),
    ).toBe("dfa66747de9ae63030ca32611497c827");
    expect(
      toHex(
        aes128Cmac(
          key,
          hex(
            "6bc1bee22e409f96e93d7e117393172a" +
              "ae2d8a571e03ac9c9eb76fac45af8e51" +
              "30c81c46a35ce411e5fbc1191a0a52ef" +
              "f69f2445df4f9b17ad2b417be66c3710",
          ),
        ),
      ),
    ).toBe("51f0bebf7e3b9d92fc49741779363cfe");
  });
});

describe("AES-SIV (RFC 5297)", () => {
  it("matches Appendix A.1 (deterministic AE, one AD, 14-byte plaintext)", () => {
    const key = hex(
      "fffefdfcfbfaf9f8f7f6f5f4f3f2f1f0" + "f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff",
    );
    const ad = [hex("101112131415161718191a1b1c1d1e1f2021222324252627")];
    const pt = hex("112233445566778899aabbccddee");
    const out = aesSivEncrypt(key, ad, pt);
    expect(toHex(out)).toBe(
      "85632d07c6e8f37f950acd320a2ecc93" + "40c02b9690c4dc04daef7f6afe5c",
    );
    expect(aesSivDecrypt(key, ad, out)).toEqual(pt);
  });

  it("matches Appendix A.2 (nonce-based AE, two AD + nonce, 47-byte plaintext)", () => {
    const key = hex(
      "7f7e7d7c7b7a79787776757473727170" + "404142434445464748494a4b4c4d4e4f",
    );
    const ad = [
      hex(
        "00112233445566778899aabbccddeeff" +
          "deaddadadeaddadaffeeddccbbaa9988" +
          "7766554433221100",
      ),
      hex("102030405060708090a0"),
      hex("09f911029d74e35bd84156c5635688c0"),
    ];
    // Note: the RFC A.2 plaintext is lowercase "this is some plaintext…".
    const pt = new TextEncoder().encode("this is some plaintext to encrypt using SIV-AES");
    const out = aesSivEncrypt(key, ad, pt);
    expect(toHex(out)).toBe(
      "7bdb6e3b432667eb06f4d14bff2fbd0f" +
        "cb900f2fddbe404326601965c889bf17" +
        "dba77ceb094fa663b7a3f748ba8af829" +
        "ea64ad544a272e9c485b62a3fd5c0d",
    );
    expect(aesSivDecrypt(key, ad, out)).toEqual(pt);
  });

  it("rejects tampered ciphertext in the zero-AD configuration the patch uses", () => {
    const sivKey = kdf2SivKey(hex("00112233445566778899aabbccddeeff"));
    const pt = new Uint8Array(38); // Msg2 plaintext size in magicpairing.c
    for (let i = 0; i < pt.length; i++) pt[i] = i * 7 + 1;
    const out = aesSivEncryptNoAd(sivKey, pt);
    expect(out.length).toBe(54); // 16-byte SIV + 38-byte plaintext (Msg2 TLV length)
    expect(aesSivDecryptNoAd(sivKey, out)).toEqual(pt);
    const tampered = new Uint8Array(out);
    tampered[20] ^= 0x01;
    expect(aesSivDecryptNoAd(sivKey, tampered)).toBeNull();
  });

  it("zero-AD SIV differs from SIV with an AD component (configuration is load-bearing)", () => {
    const sivKey = kdf2SivKey(hex("ffeeddccbbaa99887766554433221100"));
    const pt = hex("112233445566778899aabbccddee00112233");
    const noAd = aesSivEncryptNoAd(sivKey, pt);
    const withAd = aesSivEncrypt(sivKey, [hex("00")], pt);
    expect(toHex(noAd)).not.toBe(toHex(withAd));
  });
});

describe("MagicPairing KDFs (siv_crypto.c semantics)", () => {
  const accKey = hex("2b7e151628aed2a6abf7158809cf4f3c");

  it("KDF1 with 0 steps is the identity; steps iterate AES(key, 0)", () => {
    expect(kdf1Ratchet(accKey, 0)).toEqual(accKey);
    const one = aes128Ecb(accKey, new Uint8Array(16));
    expect(kdf1Ratchet(accKey, 1)).toEqual(one);
    expect(kdf1Ratchet(accKey, 2)).toEqual(aes128Ecb(one, new Uint8Array(16)));
  });

  it("KDF2 derives the SIV key from the two documented constant strings", () => {
    const sivKey = kdf2SivKey(accKey);
    expect(sivKey.length).toBe(32);
    expect(sivKey.subarray(0, 16)).toEqual(
      aes128Ecb(accKey, new TextEncoder().encode("bt_aessivauthent")),
    );
    expect(sivKey.subarray(16, 32)).toEqual(
      aes128Ecb(accKey, new TextEncoder().encode("bt_aessivencrypt")),
    );
  });

  it("KDF3 combines both rands (changing either changes the link key)", () => {
    const rand2 = hex("000102030405060708090a0b0c0d0e0f");
    const remote = hex("f0e1d2c3b4a5968778695a4b3c2d1e0f");
    const lk = kdf3LinkKey(rand2, remote);
    expect(lk.length).toBe(16);
    expect(kdf3LinkKey(rand2, remote)).toEqual(lk);
    const other = new Uint8Array(remote);
    other[0] ^= 1;
    expect(kdf3LinkKey(rand2, other)).not.toEqual(lk);
  });

  it("models a full Msg1→Msg3 key schedule: ratchet, SIV round-trip, link key", () => {
    // Accessory starts at ratchet 1; host asks for ratchet 3.
    const stored = hex("0f0e0d0c0b0a09080706050403020100");
    const workKey = kdf1Ratchet(stored, 2);
    const sivKey = kdf2SivKey(workKey);
    const accRand = hex("a0a1a2a3a4a5a6a7a8a9aaabacadaeaf");
    const hostRand1 = hex("b0b1b2b3b4b5b6b7b8b9babbbcbdbebf");
    const msg2Pt = new Uint8Array(38);
    msg2Pt.set(accRand, 0);
    msg2Pt.set(hostRand1, 16);
    msg2Pt.set(hex("665544332211"), 32); // BD_ADDR byte-reversed, as in the C code
    const msg2 = aesSivEncryptNoAd(sivKey, msg2Pt);
    expect(aesSivDecryptNoAd(sivKey, msg2)).toEqual(msg2Pt);
    // A host still on the pre-ratchet key must fail verification.
    expect(aesSivDecryptNoAd(kdf2SivKey(stored), msg2)).toBeNull();
  });
});

describe("BLE RPA derivation (ah with the patch's byte order)", () => {
  it("produces a resolvable private address: prand in the clear with 01 top bits", () => {
    const irk = hex("00112233445566778899aabbccddeeff");
    const rpa = deriveBleRpa(irk, hex("a1b2c3"));
    expect(rpa.length).toBe(6);
    // Last three bytes are the prand, byte-reversed, top bits forced to 01.
    expect(rpa[5] & 0xc0).toBe(0x40);
    expect(rpa[5]).toBe((0xa1 & 0x3f) | 0x40);
    expect(rpa[4]).toBe(0xb2);
    expect(rpa[3]).toBe(0xc3);
    // First three bytes are the ah() hash — deterministic for fixed inputs.
    expect(deriveBleRpa(irk, hex("a1b2c3"))).toEqual(rpa);
    expect(deriveBleRpa(irk, hex("a1b2c4"))).not.toEqual(rpa);
  });
});

describe("NVKEY 0xFC20 record codec (mp_nv_record_t)", () => {
  const sample: MpNvRecord = {
    magic: MP_NV_MAGIC,
    hasCloudKeys: true,
    hasFcCloud: false,
    provisionedMask: 0,
    caseToneInit: false,
    caseToneEnabled: false,
    accRatchet: 7,
    accIrk: hex("100f0e0d0c0b0a090807060504030201"),
    accEncKey: hex("201f1e1d1c1b1a191817161514131211"),
    accKey: hex("302f2e2d2c2b2a292827262524232221"),
    accHint: hex("403f3e3d3c3b3a393837363534333231"),
    fcCloudIrkWire: new Uint8Array(16),
    masterCloudAddr: hex("665544332211"),
    caseToneVolume: 0,
  };

  it("serialises to exactly 100 bytes with the documented field offsets", () => {
    const bytes = serializeMpNvRecord(sample);
    expect(bytes.length).toBe(MP_NV_RECORD_SIZE);
    expect(bytes.subarray(0, 4)).toEqual(hex("414d5031")); // 'AMP1' little-endian
    expect(bytes[4]).toBe(1);
    expect(bytes[8]).toBe(7); // ratchet u32 LE
    expect(bytes.subarray(12, 28)).toEqual(sample.accIrk);
    expect(bytes.subarray(28, 44)).toEqual(sample.accEncKey);
    expect(bytes.subarray(44, 60)).toEqual(sample.accKey);
    expect(bytes.subarray(60, 76)).toEqual(sample.accHint);
    expect(bytes.subarray(92, 98)).toEqual(sample.masterCloudAddr);
    expect(bytes[98]).toBe(0);
    expect(bytes[99]).toBe(0);
  });

  it("round-trips through parse", () => {
    const parsed = parseMpNvRecord(serializeMpNvRecord(sample));
    expect(parsed).toEqual(sample);
    expect(mpNvRecordLooksValid(parsed)).toBe(true);
  });

  describe("reserved bytes 6–7 / pad[0] — firmware state (JX finding F10)", () => {
    it("round-trips provisioned-mask + case-tone state byte-identically", () => {
      const stateful: MpNvRecord = {
        ...sample,
        provisionedMask: MP_PROV_MASK, // both halves held (design P1)
        caseToneInit: true,
        caseToneEnabled: true,
        caseToneVolume: 42,
      };
      const bytes = serializeMpNvRecord(stateful);
      expect(bytes[6]).toBe(MP_PROV_MASK);
      expect(bytes[7]).toBe(MP_CASE_INIT | MP_CASE_ENABLED);
      expect(bytes[98]).toBe(42);
      const parsed = parseMpNvRecord(bytes);
      expect(parsed).toEqual(stateful);
      expect(serializeMpNvRecord(parsed)).toEqual(bytes);
    });

    it("parses the fields as the C reads them", () => {
      // Assemble a raw record the way the firmware would store it:
      // key half only, case-tone initialised but disabled, volume 100.
      const bytes = serializeMpNvRecord(sample);
      bytes[6] = MP_PROV_HAS_KEY;
      bytes[7] = MP_CASE_INIT;
      bytes[98] = MP_CASE_VOLUME_DEFAULT;
      const parsed = parseMpNvRecord(bytes);
      expect(parsed.provisionedMask).toBe(MP_PROV_HAS_KEY);
      expect(parsed.provisionedMask & MP_PROV_HAS_HINT).toBe(0);
      // mp_prov_sync(): the derived summary needs BOTH bits — a record
      // claiming has_cloud_keys with only the key bit is mid-provisioning.
      expect(parsed.provisionedMask === MP_PROV_MASK).toBe(false);
      expect(parsed.caseToneInit).toBe(true);
      expect(parsed.caseToneEnabled).toBe(false);
      expect(parsed.caseToneVolume).toBe(MP_CASE_VOLUME_DEFAULT);
      // And the raw bytes survive a parse → serialise cycle untouched.
      expect(serializeMpNvRecord(parsed)).toEqual(bytes);
    });

    it("preserves an out-of-range volume byte raw (the C clamps at read)", () => {
      const bytes = serializeMpNvRecord(sample);
      bytes[98] = 150; // e.g. synced from a partner on other firmware
      const parsed = parseMpNvRecord(bytes);
      expect(parsed.caseToneVolume).toBe(150);
      expect(serializeMpNvRecord(parsed)).toEqual(bytes);
    });

    it("DeleteKeys clears the provisioning bits but keeps case-tone state", () => {
      const stateful: MpNvRecord = {
        ...sample,
        provisionedMask: MP_PROV_MASK,
        caseToneInit: true,
        caseToneEnabled: false,
        caseToneVolume: 42,
      };
      const after = applyDeleteKeys(stateful, () => new Uint8Array(16).fill(0x5a));
      expect(after.provisionedMask).toBe(0);
      expect(after.caseToneInit).toBe(true);
      expect(after.caseToneEnabled).toBe(false);
      expect(after.caseToneVolume).toBe(42);
      const bytes = serializeMpNvRecord(after);
      expect(bytes[6]).toBe(0);
      expect(bytes[7]).toBe(MP_CASE_INIT);
      expect(bytes[98]).toBe(42);
    });
  });

  it("rejects wrong sizes and flags an all-zero-identity record invalid", () => {
    expect(() => parseMpNvRecord(new Uint8Array(99))).toThrow(/100 bytes/);
    const zeroed: MpNvRecord = {
      ...sample,
      accIrk: new Uint8Array(16),
      accEncKey: new Uint8Array(16),
    };
    expect(mpNvRecordLooksValid(zeroed)).toBe(false);
  });

  describe("DeleteKeys (AACP 0x0032) — fixed semantics (F3)", () => {
    // Deterministic stand-in for the firmware RNG: each call returns the
    // next counter-filled block, so regenerated keys are predictable and
    // guaranteed different from the provisioned ones.
    const makeRng = () => {
      let ctr = 0xa0;
      return () => {
        const b = new Uint8Array(16);
        b.fill(ctr);
        ctr += 0x11;
        return b;
      };
    };
    const provisioned: MpNvRecord = {
      ...sample,
      hasFcCloud: true,
      fcCloudIrkWire: hex("504f4e4d4c4b4a494847464544434241"),
    };

    it("drops the cloud keys AND the BLE identity (the F3 fix)", () => {
      const after = applyDeleteKeys(provisioned, makeRng());
      // Cloud/session state gone, exactly as the shipped build did:
      expect(after.hasCloudKeys).toBe(false);
      expect(after.accRatchet).toBe(1);
      expect(after.accKey).toEqual(new Uint8Array(16));
      expect(after.accHint).toEqual(new Uint8Array(16));
      // The fix: fc-cloud material and the host address are gone too —
      // the shipped build left all three in place.
      expect(after.hasFcCloud).toBe(false);
      expect(after.fcCloudIrkWire).toEqual(new Uint8Array(16));
      expect(after.masterCloudAddr).toEqual(new Uint8Array(6));
      // The fix: identity keys are fresh, non-zero and different, so the
      // record still passes the firmware's own boot validity check but
      // no longer resolves to the pre-forget identity.
      expect(after.accIrk).not.toEqual(provisioned.accIrk);
      expect(after.accEncKey).not.toEqual(provisioned.accEncKey);
      expect(after.accIrk.some((v) => v !== 0)).toBe(true);
      expect(after.accEncKey.some((v) => v !== 0)).toBe(true);
      expect(mpNvRecordLooksValid(after)).toBe(true);
      // Serialised form: only magic, ratchet=1 and the two fresh keys
      // are non-zero anywhere in the 100-byte record.
      const bytes = serializeMpNvRecord(after);
      expect(bytes.length).toBe(MP_NV_RECORD_SIZE);
      expect(bytes.subarray(44, 92).every((v) => v === 0)).toBe(true);
      expect(bytes.subarray(92, 100).every((v) => v === 0)).toBe(true);
    });

    it("does not mutate the input record", () => {
      const before = serializeMpNvRecord(provisioned);
      applyDeleteKeys(provisioned, makeRng());
      expect(serializeMpNvRecord(provisioned)).toEqual(before);
    });

    it("mirrors mp_gen_nonzero_16: an all-zero RNG block is retried", () => {
      let calls = 0;
      const rng = () => {
        calls++;
        return calls === 1 ? new Uint8Array(16) : new Uint8Array(16).fill(0x5a);
      };
      const after = applyDeleteKeys(provisioned, rng);
      expect(after.accIrk.every((v) => v === 0x5a)).toBe(true);
    });
  });
});
