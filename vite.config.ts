import { defineConfig } from "vite";
import react from "@vitejs/plugin-react";
import tailwindcss from "@tailwindcss/vite";
import { readFileSync } from "node:fs";

const pkg = JSON.parse(
  readFileSync(new URL("./package.json", import.meta.url), "utf8"),
) as { version: string };

// Base path is configurable via the VITE_BASE_PATH env var so the same
// source can deploy anywhere:
//   - local dev / upstream-style custom domain: "/" (or unset)
//   - GitHub Pages project site for the fork: "/airreps-studio/"
//     (.github/workflows/pages.yml sets this in CI)
// Asset URLs in index.html and src are relative ("./..."), so both work.
export default defineConfig({
  base: process.env.VITE_BASE_PATH || "/",
  plugins: [react(), tailwindcss()],
  // Stamped into problem reports so maintainers know the exact build.
  define: {
    __APP_VERSION__: JSON.stringify(pkg.version),
    __APP_COMMIT__: JSON.stringify(process.env.GITHUB_SHA?.slice(0, 7) ?? null),
  },
  build: {
    rollupOptions: {
      output: {
        manualChunks(id) {
          if (id.includes("node_modules")) {
            if (id.includes("lucide-react")) return "vendor-icons";
            if (
              id.includes("/react/") ||
              id.includes("/react-dom/") ||
              id.includes("/scheduler/")
            ) {
              return "vendor-react";
            }
            return "vendor";
          }
        },
      },
    },
  },
  server: {
    // A full page reload while the earbuds are connected orphans the Bluetooth RFCOMM
    // port inside Chromium (only a browser restart frees it). Never reload for files
    // the app doesn't import: tsc build info, tests, build output.
    watch: {
      ignored: ["**/*.tsbuildinfo", "**/*.test.ts", "**/dist/**"],
    },
  },
});
