import type { ComponentProps } from "react";
import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { BudGlyph } from "./Earbuds";
import { Button, RangeSlider, SettingRow, Switch } from "./ui";

describe("BudGlyph", () => {
  it("takes the left earbud from the right half of the pair, which is drawn from the inner side", () => {
    const shown = (side: "L" | "R") => /(\d+%) 50% \/ 200%/.exec(renderToStaticMarkup(<BudGlyph side={side} />))?.[1];
    expect(shown("L")).toBe("100%");
    expect(shown("R")).toBe("0%");
  });
});

describe("Button", () => {
  it("can keep the keyboard focus while it works", () => {
    const working = renderToStaticMarkup(<Button loading>Save</Button>);
    expect(working).toContain('aria-disabled="true"');
    // The attribute, not the ARIA one: a browser takes the focus away from such a button.
    expect(working).not.toMatch(/ disabled/);
    expect(renderToStaticMarkup(<Button disabled>Save</Button>)).toMatch(/ disabled/);
  });
});

describe("SettingRow", () => {
  const row = (props: Partial<ComponentProps<typeof SettingRow>>) =>
    renderToStaticMarkup(
      <SettingRow title="Fine level" help="Wear both earbuds." badge="Saved" {...props}>
        {props.children ?? <Switch label="Fine level" checked onChange={() => {}} />}
      </SettingRow>,
    );
  /** What the attribute of the first element that has it points to. */
  const target = (html: string, attribute: string) => {
    const id = new RegExp(`${attribute}="([^"]+)"`).exec(html)?.[1];
    return id && new RegExp(`id="${id}"[^>]*>([^<]*)<`).exec(html)?.[1];
  };

  it("explains its switch to screen readers", () => {
    const html = row({});
    expect(html).toMatch(/<button[^>]* aria-describedby=/);
    expect(target(html, "aria-describedby")).toBe("Wear both earbuds.");
    expect(html).not.toContain('role="group"');
    expect(row({ help: undefined })).not.toContain("aria-describedby");
  });

  it("gives its title and help to several controls together", () => {
    const html = row({ group: true, children: "sliders" });
    expect(html).toContain('role="group"');
    expect(target(html, "aria-labelledby")).toBe("Fine level");
    expect(target(html, "aria-describedby")).toBe("Wear both earbuds.");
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
