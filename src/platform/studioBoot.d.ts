interface StudioBoot {
  /** Writes the first screen in the reader's language. Called from index.html. */
  paint(): void;
  /** The app is on screen: the start-up script stops watching. */
  mounted(): void;
  /** Nothing of the app is on screen: repairs a start that failed, explains a later crash. */
  crashed(reason: string): void;
  /** Fetches `failed` again, and those of this page's scripts that the browser has not stored well. Never rejects. */
  refetch(failed: string[]): Promise<void>;
  /** Removes the offline worker and everything it saved. Settings stay. Resolves to whether that worked. */
  forgetSavedCopy(): Promise<boolean>;
  /** Only with `?reset=1`: the app starts after this, because the page may be loaded again. */
  resetting?: Promise<void>;
  /** Why earlier starts of this visit failed, for problem reports. */
  trouble: string;
}

/** Set by `boot.js`, the script inside index.html. Absent in unit tests. */
declare var studioBoot: StudioBoot | undefined;
