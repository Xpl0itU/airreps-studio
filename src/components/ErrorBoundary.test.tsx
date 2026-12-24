import { describe, expect, it } from "vitest";
import { renderToStaticMarkup } from "react-dom/server";
import type { ComponentProps } from "react";
import { I18nProvider } from "../i18n";
import { ViewLoadError } from "../lazyView";
import { ErrorBoundary } from "./ErrorBoundary";

/** Server rendering has no error boundaries, so the caught error is put in by hand. */
function shown(error: Error, props: Omit<ComponentProps<typeof ErrorBoundary>, "children"> = {}) {
  const boundary = new ErrorBoundary({ children: null, ...props });
  boundary.state = ErrorBoundary.getDerivedStateFromError(error);
  const html = renderToStaticMarkup(<I18nProvider initialLocale="en">{boundary.render()}</I18nProvider>);
  const buttons = Array.from(html.matchAll(/<button[^>]*>(.*?)<\/button>/g), (m) => m[1].replace(/<[^>]*>/g, ""));
  return { html, buttons };
}

const crash = new Error("x is undefined");
const missing = new ViewLoadError(new TypeError("Failed to fetch"));

describe("ErrorBoundary", () => {
  it("offers a reload while nothing is connected", () => {
    expect(shown(missing).buttons).toEqual(["Try again", "Reload page"]);
    expect(shown(missing).html).toContain("Studio was updated while this page was open");
    expect(shown(crash).buttons).toEqual(["Try again", "Reload page", "Report this problem"]);
  });

  it("disconnects before a reload, because an open port can stay locked", () => {
    const { buttons } = shown(crash, { disconnect: async () => {} });
    expect(buttons).toContain("Disconnect and reload");
    expect(buttons).not.toContain("Reload page");
  });

  it("never offers a reload while firmware is being written", () => {
    for (const error of [crash, missing]) {
      const { buttons, html } = shown(error, { disconnect: async () => {}, updating: true });
      expect(buttons.join()).not.toMatch(/reload/i);
      expect(html).toContain("update");
    }
  });
});
