/**
 * Browser shim for the single node:crypto call the emulator uses:
 *   createHash("sha256").update(bytes).digest("hex")
 * (emulator/fotaPackage.ts — package header SHA-256).
 *
 * esbuild aliases node:crypto → this file for the UI bundle only
 * (see emulator/README.md). Node/test code keeps using the real thing.
 * The SHA-256 below is a compact standard implementation, pinned by
 * NIST test vectors in nodeCryptoShim.test.ts.
 */

const K = new Uint32Array([
  0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
  0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
  0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
  0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
  0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
  0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
  0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
  0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
]);

export function sha256Hex(data: Uint8Array): string {
  // Same SHA-256, restructured for speed (Task BE): complete blocks are
  // hashed in place (only the padded tail is copied), rotations are
  // inlined, and the state is kept in signed-int32 discipline (| 0 on
  // sums) instead of coercing every intermediate with >>> 0. Output is
  // unchanged — pinned by the NIST vectors in nodeCryptoShim.test.ts
  // and differentially checked against node:crypto.
  let h0 = 0x6a09e667 | 0, h1 = 0xbb67ae85 | 0, h2 = 0x3c6ef372 | 0, h3 = 0xa54ff53a | 0;
  let h4 = 0x510e527f | 0, h5 = 0x9b05688c | 0, h6 = 0x1f83d9ab | 0, h7 = 0x5be0cd19 | 0;

  const w = new Int32Array(64);
  const len = data.length;
  const fullEnd = len - (len % 64); // bytes hashed in place

  const block = (src: Uint8Array, off: number): void => {
    for (let i = 0; i < 16; i++) {
      const o = off + i * 4;
      w[i] = (src[o] << 24) | (src[o + 1] << 16) | (src[o + 2] << 8) | src[o + 3];
    }
    for (let i = 16; i < 64; i++) {
      const x = w[i - 15], y = w[i - 2];
      const s0 = ((x >>> 7) | (x << 25)) ^ ((x >>> 18) | (x << 14)) ^ (x >>> 3);
      const s1 = ((y >>> 17) | (y << 15)) ^ ((y >>> 19) | (y << 13)) ^ (y >>> 10);
      w[i] = (w[i - 16] + s0 + w[i - 7] + s1) | 0;
    }
    let a = h0, b = h1, c = h2, d = h3, e = h4, f = h5, g = h6, h = h7;
    for (let i = 0; i < 64; i++) {
      const s1 = ((e >>> 6) | (e << 26)) ^ ((e >>> 11) | (e << 21)) ^ ((e >>> 25) | (e << 7));
      const ch = (e & f) ^ (~e & g);
      const t1 = (h + s1 + ch + K[i] + w[i]) | 0;
      const s0 = ((a >>> 2) | (a << 30)) ^ ((a >>> 13) | (a << 19)) ^ ((a >>> 22) | (a << 10));
      const maj = (a & b) ^ (a & c) ^ (b & c);
      const t2 = (s0 + maj) | 0;
      h = g; g = f; f = e; e = (d + t1) | 0;
      d = c; c = b; b = a; a = (t1 + t2) | 0;
    }
    h0 = (h0 + a) | 0; h1 = (h1 + b) | 0; h2 = (h2 + c) | 0; h3 = (h3 + d) | 0;
    h4 = (h4 + e) | 0; h5 = (h5 + f) | 0; h6 = (h6 + g) | 0; h7 = (h7 + h) | 0;
  };

  for (let off = 0; off < fullEnd; off += 64) block(data, off);
  // Tail: remaining bytes + 0x80 + zeros + 64-bit big-endian bit
  // length, in one or two final blocks (the standard padding).
  const rem = len - fullEnd;
  const tailLen = rem + 9 <= 64 ? 64 : 128;
  const tail = new Uint8Array(tailLen);
  tail.set(data.subarray(fullEnd));
  tail[rem] = 0x80;
  const bitLen = len * 8;
  const tv = new DataView(tail.buffer);
  tv.setUint32(tailLen - 4, bitLen >>> 0, false);
  tv.setUint32(tailLen - 8, Math.floor(bitLen / 0x100000000), false);
  for (let off = 0; off < tailLen; off += 64) block(tail, off);

  return [h0, h1, h2, h3, h4, h5, h6, h7]
    .map((x) => (x >>> 0).toString(16).padStart(8, "0"))
    .join("");
}

/** Minimal createHash compatible with the emulator's one call pattern. */
export function createHash(algorithm: string): {
  update(data: Uint8Array): { digest(encoding: string): string };
} {
  if (algorithm !== "sha256") throw new Error(`shim only supports sha256, got ${algorithm}`);
  return {
    update(data: Uint8Array) {
      return {
        digest(encoding: string): string {
          if (encoding !== "hex") throw new Error(`shim only supports hex digest, got ${encoding}`);
          return sha256Hex(data);
        },
      };
    },
  };
}
