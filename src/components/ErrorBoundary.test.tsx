import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { renderToStaticMarkup } from "react-dom/server";
import type { ComponentProps } from "react";
import { I18nProvider } from "../i18n";
import { ViewLoadError } from "../platform/fetchPart";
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
  beforeEach(() => void vi.stubGlobal("navigator", { onLine: true, language: "en" }));
  afterEach(() => void vi.unstubAllGlobals());

  it("offers a reload while nothing is connected", () => {
    expect(shown(missing).buttons).toEqual(["Try again", "Reload page"]);
    expect(shown(missing).html).toContain("updated while this page was open");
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

  it("offers no reload without internet: that would lose the page", () => {
    vi.stubGlobal("navigator", { onLine: false, language: "en" });
    expect(shown(missing).buttons).toEqual(["Try again"]);
    expect(shown(missing).html).toContain("You are offline");
    expect(shown(crash).buttons).toContain("Reload page");
  });

  it("doesn't send anyone to another section when all of the page is gone", () => {
    const { html, buttons } = shown(crash, { wholePage: true });
    expect(html).toContain("Studio stopped working");
    expect(html).not.toContain("section stopped");
    expect(html).not.toContain("another section");
    expect(buttons).toContain("Report this problem");
  });

  it("shows nothing for a dialog that is closed", () => {
    const onClose = () => {};
    expect(shown(missing, { dialog: { open: false, onClose } }).html).toBe("");
    const { html, buttons } = shown(missing, { dialog: { open: true, onClose } });
    expect(html).toContain('role="dialog"');
    expect(buttons).toContain("Try again");
  });

  it("knows no other section to go to from a dialog", () => {
    const { html, buttons } = shown(crash, { dialog: { open: true, onClose: () => {} } });
    expect(html).not.toContain("another section");
    // The report form is a dialog itself.
    expect(buttons).not.toContain("Report this problem");
  });

  it("says that a silent server may still answer", () => {
    const { html } = shown(new ViewLoadError("no answer", new Promise(() => {})));
    expect(html).toContain("There is no answer");
    expect(html).not.toContain("updated while this page was open");
  });
});
