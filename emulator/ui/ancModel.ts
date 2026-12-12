/**
 * ANC audition MODEL — not firmware DSP output.
 *
 * Real ANC does not process the music stream: the buds' HiFi DSP generates
 * anti-noise that cancels ambient sound acoustically at the eardrum. Nothing
 * here runs firmware code or the DSP. This is a simple, configurable
 * frequency-dependent attenuation model of what ANC *does to the sound that
 * reaches the ear*, provided so the maintainer can audition the *shape* of
 * the effect in the emulator UI:
 *
 *   - a feedforward/feedback-style attenuation plateau at low frequencies
 *     (default 25 dB up to 100 Hz),
 *   - a log-linear taper to ~0 dB by the cutoff (default 3 kHz),
 *   - an optional slight bass-presence shelf for ANC-on (some firmwares
 *     re-voice the low end when ANC engages; default +1 dB, can be 0).
 *
 * The deep, measurement-driven ANC work (modelled environments, metrics)
 * lives in the separate ANC test lab — this panel is a listening sketch.
 */

export interface AncModelOptions {
  /** Attenuation plateau in dB (positive number = amount removed). */
  maxAttenuationDb: number;
  /** Full attenuation at and below this frequency (Hz). */
  plateauHz: number;
  /** Attenuation reaches 0 dB at and above this frequency (Hz). */
  cutoffHz: number;
  /** Bass-presence shelf in dB (can be negative or 0). */
  bassShelfDb: number;
  /** Shelf corner frequency (Hz); the shelf fades out above ~4× this. */
  bassShelfHz: number;
  /** ANC on/off. Off = 0 dB at every frequency. */
  enabled: boolean;
}

export const DEFAULT_ANC_MODEL: AncModelOptions = {
  maxAttenuationDb: 25,
  plateauHz: 100,
  cutoffHz: 3000,
  bassShelfDb: 1.0,
  bassShelfHz: 150,
  enabled: true,
};

/**
 * Modelled gain in dB at `freqHz` (negative = attenuated).
 * Piecewise: plateau below plateauHz, log-linear taper to the cutoff,
 * flat 0 above it; plus a smooth low shelf that fades with (f/shelfHz)^2.
 */
export function ancGainDb(freqHz: number, opts: AncModelOptions = DEFAULT_ANC_MODEL): number {
  if (!opts.enabled || freqHz <= 0) return 0;
  let atten: number;
  if (freqHz <= opts.plateauHz) {
    atten = opts.maxAttenuationDb;
  } else if (freqHz >= opts.cutoffHz) {
    atten = 0;
  } else {
    const t = (Math.log(opts.cutoffHz) - Math.log(freqHz)) /
      (Math.log(opts.cutoffHz) - Math.log(opts.plateauHz));
    atten = opts.maxAttenuationDb * t;
  }
  const shelf = opts.bassShelfDb / (1 + (freqHz / opts.bassShelfHz) ** 2);
  return -atten + shelf;
}

/** Frequencies of the peaking-biquad chain used to render the model in WebAudio. */
export const AUDITION_BAND_FREQS = [31, 62, 125, 250, 500, 1000, 2000, 4000, 8000, 16000] as const;

export interface AuditionBand { freq: number; gainDb: number }

/** Per-band gains (dB) approximating ancGainDb() with a 10-band peaking EQ. */
export function auditionBandGains(opts: AncModelOptions = DEFAULT_ANC_MODEL): AuditionBand[] {
  return AUDITION_BAND_FREQS.map((freq) => ({ freq, gainDb: ancGainDb(freq, opts) }));
}

/**
 * Encode interleaved 16-bit PCM WAV (canonical 44-byte header).
 * Pure function of the channel data — unit-tested without any audio device.
 */
export function encodeWavPcm16(channels: Float32Array[], sampleRate: number): Uint8Array {
  const numCh = channels.length;
  const frames = numCh > 0 ? channels[0].length : 0;
  const dataSize = frames * numCh * 2;
  const out = new Uint8Array(44 + dataSize);
  const dv = new DataView(out.buffer);
  const writeAscii = (off: number, s: string) => {
    for (let i = 0; i < s.length; i++) out[off + i] = s.charCodeAt(i);
  };
  writeAscii(0, "RIFF");
  dv.setUint32(4, 36 + dataSize, true);
  writeAscii(8, "WAVE");
  writeAscii(12, "fmt ");
  dv.setUint32(16, 16, true);
  dv.setUint16(20, 1, true); // PCM
  dv.setUint16(22, numCh, true);
  dv.setUint32(24, sampleRate, true);
  dv.setUint32(28, sampleRate * numCh * 2, true);
  dv.setUint16(32, numCh * 2, true);
  dv.setUint16(34, 16, true);
  writeAscii(36, "data");
  dv.setUint32(40, dataSize, true);
  let pos = 44;
  for (let i = 0; i < frames; i++) {
    for (let c = 0; c < numCh; c++) {
      const s = Math.max(-1, Math.min(1, channels[c][i]));
      dv.setInt16(pos, Math.round(s < 0 ? s * 0x8000 : s * 0x7fff), true);
      pos += 2;
    }
  }
  return out;
}
