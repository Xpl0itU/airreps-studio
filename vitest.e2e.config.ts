import { defineConfig } from "vitest/config";

/** `npm run test:e2e`: browser tests against the built app. Build first. */
export default defineConfig({
  test: {
    include: ["e2e/**/*.e2e.ts"],
    testTimeout: 60_000,
    hookTimeout: 60_000,
    fileParallelism: false,
  },
});
