/** The setting another section sends its owner to. Controls brings it into view once it opens. */
let wanted: string | null = null;

/** Call it right before opening the page the setting is on. */
export function showSetting(id: string | null): void {
  wanted = id;
}

export const settingToShow = () => wanted;
