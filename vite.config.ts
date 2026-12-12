import { defineConfig } from "vite";
import react from "@vitejs/plugin-react";
import tailwindcss from "@tailwindcss/vite";

// Base path is configurable via the VITE_BASE_PATH env var so the same
// source can deploy anywhere:
//   - local dev / upstream-style custom domain: "/" (or unset)
//   - GitHub Pages project site for the fork: "/airreps-studio/"
//     (.github/workflows/pages.yml sets this in CI)
// Asset URLs in index.html and src are relative ("./..."), so both work.
export default defineConfig({
  base: process.env.VITE_BASE_PATH || "/",
  plugins: [react(), tailwindcss()],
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
