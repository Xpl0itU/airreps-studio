import { defineConfig } from "vitest/config";

/** `npm run test:e2e`: browser tests against the built app. Build first. */
export default defineConfig({
  test: {
    include: ["e2e/**/*.e2e.ts"],
    testTimeout: 60_000,
    hookTimeout: 60_000,
    // A busy computer needs more than the usual second to show an answer of the demo earbuds.
    expect: { poll: { timeout: 10_000 } },
    fileParallelism: false,
  },
});
