import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { Button, RangeSlider } from "./ui";

describe("Button", () => {
  it("can keep the keyboard focus while it works", () => {
    const working = renderToStaticMarkup(<Button loading>Save</Button>);
    expect(working).toContain('aria-disabled="true"');
    // The attribute, not the ARIA one: a browser takes the focus away from such a button.
    expect(working).not.toMatch(/ disabled/);
    expect(renderToStaticMarkup(<Button disabled>Save</Button>)).toMatch(/ disabled/);
  });
});

describe("RangeSlider", () => {
  const slider = (value: number, min: number, max: number) =>
    renderToStaticMarkup(<RangeSlider label="Strength" value={value} min={min} max={max} onChange={() => {}} />);
  const place = (html: string, name: string) => new RegExp(`--${name}:([^;"]+)`).exec(html)?.[1];

  it("fills from zero when its values go below zero", () => {
    const [low, zero, high] = [-3, 0, 2].map((v) => slider(v, -6, 3));
    expect(place(zero, "from")).toBe(place(zero, "to"));
    expect(place(low, "to")).toBe(place(low, "zero"));
    expect(place(low, "from")).not.toBe(place(low, "zero"));
    expect(place(high, "from")).toBe(place(high, "zero"));
    expect(place(high, "to")).not.toBe(place(high, "zero"));
  });

  it("fills from the start otherwise", () => {
    expect(place(slider(25, 0, 100), "pct")).toBe("25%");
    expect(slider(25, 0, 100)).not.toContain("range-signed");
  });
});
