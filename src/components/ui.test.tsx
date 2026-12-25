import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { Button } from "./ui";

describe("Button", () => {
  it("can keep the keyboard focus while it works", () => {
    const working = renderToStaticMarkup(<Button loading>Save</Button>);
    expect(working).toContain('aria-disabled="true"');
    // The attribute, not the ARIA one: a browser takes the focus away from such a button.
    expect(working).not.toMatch(/ disabled/);
    expect(renderToStaticMarkup(<Button disabled>Save</Button>)).toMatch(/ disabled/);
  });
});
