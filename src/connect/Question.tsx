import { useEffect, useRef, type ReactNode } from "react";

/** Something only the owner can tell. It takes the focus from the button that led to it. */
export function Question({ title, body, children }: { title: string; body?: string; children: ReactNode }) {
  const heading = useRef<HTMLHeadingElement>(null);
  useEffect(() => heading.current?.focus({ preventScroll: true }), []);
  return (
    <section className="studio-question">
      <h2 ref={heading} tabIndex={-1}>
        {title}
      </h2>
      {body && <p>{body}</p>}
      {children}
    </section>
  );
}
