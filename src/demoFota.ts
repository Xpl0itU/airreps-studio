/**
 * Builds a synthetic, structurally valid AB1571AM FOTA package for Demo mode,
 * so the whole flash → verify → commit flow can be tried without real firmware.
 * Layout mirrors the format parsed by `parseFotaPackage()` (SHA-256 header + TLVs at 0x100).
 */
export async function buildDemoFotaPackage(payloadKb = 48): Promise<File> {
  const size = 0x1000 + payloadKb * 1024;
  const pkg = new Uint8Array(size).fill(0xff);
  const dv = new DataView(pkg.buffer);
  const enc = new TextEncoder();
  let off = 0x100;

  const tlv = (type: number, value: Uint8Array) => {
    dv.setUint16(off, type, true);
    dv.setUint16(off + 2, value.length, true);
    pkg.set(value, off + 4);
    off += 4 + value.length;
  };

  const basic = new Uint8Array(10);
  basic[0] = 2;
  tlv(0x0011, basic);
  tlv(0x0013, enc.encode("V310.1.865.10.PATCH-DEMO"));

  const movers = new Uint8Array(4 + 2 * 12);
  const mdv = new DataView(movers.buffer);
  mdv.setUint32(0, 2, true);
  mdv.setUint32(4, 0x1000, true);
  mdv.setUint32(8, (payloadKb / 2) * 1024, true);
  mdv.setUint32(12, 0x0802_8000, true);
  mdv.setUint32(16, 0x1000 + (payloadKb / 2) * 1024, true);
  mdv.setUint32(20, (payloadKb / 2) * 1024, true);
  mdv.setUint32(24, 0x0830_0000, true);
  tlv(0x0012, movers);

  const regions = new Uint8Array(4);
  new DataView(regions.buffer).setUint32(0, 2, true);
  tlv(0x0014, regions);
  tlv(0x0020, enc.encode("AB1571AM_Earbuds"));
  tlv(0x0021, enc.encode("ab157x_evk"));

  // Deterministic pseudo-random body so every page is written.
  let seed = 0x5ca9be;
  for (let i = 0x1000; i < size; i++) {
    seed = (seed * 1103515245 + 12345) >>> 0;
    pkg[i] = (seed >>> 16) & 0xff;
  }

  const hash = new Uint8Array(await crypto.subtle.digest("SHA-256", pkg.slice(0x100)));
  pkg.set(hash, 0);
  return new File([pkg], "V310.1.865.10.PATCH-DEMO_fota.bin", { type: "application/octet-stream" });
}
