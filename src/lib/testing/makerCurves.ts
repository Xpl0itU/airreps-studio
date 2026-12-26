import type { EqBand } from "../peq";

/** Peaking bands written as [frequency, gain, Q]. */
export function peaks(rows: ReadonlyArray<readonly number[]>): EqBand[] {
  return rows.map(([freq, gain, q]) => ({ freq, gain, q, type: "peaking", enabled: true }));
}

/**
 * Two tunings makers ship, read out of firmware packages in this repository: the first preset
 * of the Pro 2 V5.0 TB (S505) and of the Pro 2 V4 (S62).
 */
export const MAKER_CURVES = {
  warm: peaks([
    [40, 10, 0.5], [2000, 9, 0.7], [11000, 8, 2], [16000, 8, 1],
    [7500, 4, 2], [800, 3, 1], [2500, 3, 3], [200, -2, 1.1],
  ]),
  scooped: peaks([
    [2000, 3, 2], [100, 2, 2], [11500, 2, 3], [180, -2, 2],
    [6000, -6, 2], [8000, -6, 2], [600, -15, 0.4],
  ]),
};

/** A whole record as a maker stores it: six peaks and a high-pass (Pro 2 V5 TB, S45, preset 4). */
export const MAKER_RECORD_WITH_HIGH_PASS = Uint8Array.from(
  (
    "02000000010049000700906b0022209500d32f6a001b5480007a587f001bff7f00ff2e2f008ef7100050353c002afc38" +
    "00e4ff7f00ff05e400a5a944009667e100ac0e5700f4ff7f00ff67a500ab4b5b008b72a1000fe1640017ff7f00ff2a81" +
    "00baae7d00c5ee80002a277e00e6ff7f00ff179500170c5d008f0092005f6f630076ff7f00ff00800000ff7f00ff5380" +
    "005d597f00b032030041020049000700906b0022129500804b6a009f4d800097657f00b7ff7f00ff272200d19f080046" +
    "822c002c083200b2ff7f00ff0dda0013544600a59cd6003350580055ff7f00ff87a1004e985d00f6ab9d0056a6660064" +
    "ff7f00ff12810080de7d0091da8000c94e7e0001ff7f00ff589300f07a5f00de6e9000b9796500b4ff7f00ff00800000" +
    "ff7f00ff4c800097677f002b3d03003e"
  ).match(/../g)!,
  (byte) => parseInt(byte, 16),
);
