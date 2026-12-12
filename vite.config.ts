import { defineConfig } from "vite";
import react from "@vitejs/plugin-react";
import tailwindcss from "@tailwindcss/vite";

export default defineConfig({
  base: "./",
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
