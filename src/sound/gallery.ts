import { CURATED_PRESETS, createDefaultBands, type EqBand, type PresetId } from "../lib/peq";

export interface GallerySound {
  id: PresetId;
  gains: readonly number[];
  bands: EqBand[];
}

export const GALLERY: readonly GallerySound[] = CURATED_PRESETS.map((p) => ({ ...p, bands: createDefaultBands(p.gains) }));

/** The six the page starts with; the rest is one tap away. */
export const FEATURED: readonly GallerySound[] = (
  ["airpods-target", "bass-boost", "vocal", "v-shape", "treble-smooth", "flat"] as const
).map((id) => GALLERY.find((g) => g.id === id)!);

export const gallerySound = (id: string | null) => GALLERY.find((g) => g.id === id);
