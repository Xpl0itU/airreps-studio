import { useEffect, useMemo, useRef, useState } from "react";
import { readPlace } from "../navigation";
import { useSession } from "../session";
import { readParam, writeParam } from "./params";
import {
  decodeFirmwareText,
  numberOf,
  subjectFromToken,
  subjectOfSession,
  subjectToken,
  type Decoded,
  type Subject,
} from "./subject";

/** The pages that answer about looked-up earbuds. */
const PAGES = ["iphone", "which"];

/**
 * How long nobody has to type before Studio answers. The first digits of a number are often a
 * number of their own (`152.6.23.5`, then `152.6.23.50`), with a different answer.
 */
const PAUSE_MS = 900;

function forgetElsewhere(): void {
  const place = readPlace(window.location.search);
  if (place?.tab !== "help" || !PAGES.includes(place.section ?? "")) writeParam("for", null);
}

/** Somebody types the number of the very pair that is connected. */
const samePair = (a: Subject, b: Subject) =>
  subjectToken(a) === subjectToken(b) || (a.version !== null && a.version === b.version);

/**
 * The earbuds a page answers about: looked up by number or model, else the connected pair. What
 * was looked up is kept in the address (`&for=`), so Back, the other page and a link sent to
 * somebody all show the same ones.
 */
export function useLookup() {
  const { session } = useSession();
  const connected = useMemo(() => session && subjectOfSession(session), [session]);
  const [picked, setPicked] = useState(() => subjectFromToken(readParam("for")));
  const [number, setNumber] = useState(() => numberOf(picked));
  const [problem, setProblem] = useState<Decoded | null>(null);
  const pause = useRef<number | undefined>(undefined);
  useEffect(
    () => () => {
      window.clearTimeout(pause.current);
      forgetElsewhere();
    },
    [],
  );

  const show = (next: Subject | null, text: string, wrong: Decoded | null = null) => {
    window.clearTimeout(pause.current);
    setPicked(next);
    setNumber(text);
    setProblem(wrong);
    writeParam("for", next && subjectToken(next));
  };
  const answer = (text: string) => {
    const decoded = decodeFirmwareText(text);
    if (decoded.kind === "pair") show(decoded.subject, text);
    else show(null, text, text.trim().length < 4 ? null : decoded);
  };

  const subject = picked && !(connected && samePair(picked, connected)) ? picked : connected;
  return {
    subject,
    /** The answer is about the connected pair, not about one that was looked up. */
    live: subject !== null && subject === connected,
    /** The looked-up one. */
    picked,
    /** What stands in the number field. */
    number,
    /** Why that text has no answer. */
    problem,
    answer,
    /** Another key was pressed: answer after a pause. */
    type: (text: string) => {
      window.clearTimeout(pause.current);
      setNumber(text);
      setProblem(null);
      pause.current = window.setTimeout(() => answer(text), text.trim() ? PAUSE_MS : 0);
    },
    pick: (next: Subject) => show(next, numberOf(next)),
    clear: () => show(null, ""),
  };
}

export type Lookup = ReturnType<typeof useLookup>;
