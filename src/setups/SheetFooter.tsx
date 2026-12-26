import type { ReactNode } from "react";

/**
 * The buttons of the sheet: always in reach, however long the list above them is. The negative
 * offsets undo the padding of the sheet, which a sticky element would stop at.
 */
export function SheetFooter({ children }: { children: ReactNode }) {
  return (
    <div className="sheet-footer sticky -bottom-5 -mx-6 mt-auto -mb-5 border-t border-line bg-[#181818] px-6 py-4">{children}</div>
  );
}
