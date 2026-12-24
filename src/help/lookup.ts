import { useEffect, useState } from "react";
import { readPlace } from "../navigation";
import { readParam, writeParam } from "./params";
import { numberOf, subjectFromToken, subjectToken, type Decoded, type Subject } from "./subject";

/** The pages that answer about looked-up earbuds. */
const PAGES = ["iphone", "which"];

function forgetElsewhere(): void {
  const place = readPlace(window.location.search);
  if (place?.tab !== "help" || !PAGES.includes(place.section ?? "")) writeParam("for", null);
}

/**
 * Earbuds looked up by number or model. They are kept in the address (`&for=`), so Back, the
 * other page and a link sent to somebody all show the same ones.
 */
export function useLookup() {
  const [subject, setSubject] = useState(() => subjectFromToken(readParam("for")));
  const [number, setNumber] = useState(() => numberOf(subject));
  useEffect(() => forgetElsewhere, []);
  const show = (next: Subject | null, text: string) => {
    setSubject(next);
    setNumber(text);
    writeParam("for", next && subjectToken(next));
  };
  return {
    subject,
    /** What stands in the number field. */
    number,
    type: (text: string, decoded: Decoded) => show(decoded.kind === "pair" ? decoded.subject : null, text),
    pick: (next: Subject) => show(next, numberOf(next)),
  };
}
