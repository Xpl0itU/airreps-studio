import { useI18n } from "../i18n";
import type { Said } from "../lib/say";

/**
 * A sentence with numbers that keep changing. They stand in elements of their own, which a page
 * translator leaves alone. Otherwise it translates the whole sentence again with every number.
 */
export function CountingText({ text: { key, params } }: { text: Said["text"] }) {
  const { t, locale } = useI18n();
  const parts = t(key).split(/\{(\w+)\}/);
  // Another sentence gets new elements: a translator has moved the words of this one elsewhere,
  // where React can neither change nor remove them.
  return (
    <span key={`${locale} ${key}`}>
      {parts.map((part, i) =>
        i % 2 === 0 ? (
          part
        ) : (
          <span key={i} translate="no">
            {params?.[part]}
          </span>
        ),
      )}
    </span>
  );
}
