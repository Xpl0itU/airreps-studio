interface StudioBoot {
  /** Writes the first screen in the reader's language. Called from index.html. */
  paint(): void;
  /** The app is on screen: the start-up script stops watching. */
  mounted(): void;
  /** The app can't start: repair once, then explain. Ignored once mounted. */
  failed(reason: string): void;
  /** Fetches this page's scripts and `more` again, past the browser's cache. Never rejects. */
  refetch(more?: string[]): Promise<void>;
  /** Removes the offline worker and everything it saved. Settings stay. Never rejects. */
  forgetSavedCopy(): Promise<void>;
  /** Why earlier starts of this visit failed, for problem reports. */
  trouble: string;
}

/** Set by `boot.js`, the script inside index.html. Absent in unit tests. */
declare var studioBoot: StudioBoot | undefined;
