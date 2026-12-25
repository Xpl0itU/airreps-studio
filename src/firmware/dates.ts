/** "3 January 2027", in the language Studio is shown in. */
export const longDate = (at: number, locale: string): string =>
  new Date(at).toLocaleDateString(locale, { day: "numeric", month: "long", year: "numeric" });
