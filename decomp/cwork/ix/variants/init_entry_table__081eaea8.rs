//! S865 stock function at 0x081eaea8 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/radio/081e/radio_fn_081eaea8.c`, restated to the
//! Task IX idiom standard v2: the fixed table is modelled
//! as a `#[repr(C)]` entry struct (layout proven by the
//! shipped port's own access pattern: stride 0x1C, a u16
//! written at +4 and a u32 written at +16) and walked with
//! a slice iterator instead of a raw countdown over pointer
//! arithmetic. Behaviour transcribed statement by statement
//! from the shipped port; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IX / adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One entry of the fixed table at 0x1423095C. Only the two
/// fields this function writes are named; the rest of the
/// 0x1C-byte stride is padding whose role is unestablished.
#[repr(C)]
struct TableEntry {
    _head: [u8; 4],
    halfword_at_4: u16,
    _mid: [u8; 10],
    word_at_16: u32,
    _tail: [u8; 8],
}

const TABLE_BASE: u32 = 0x1423095C;
const ENTRY_STRIDE: u32 = 0x1C;
// The C counts down from 5 and the loop body first
// decrements, so exactly four entries are processed.
const ENTRY_COUNT: usize = 4;

#[no_mangle]
pub extern "C" fn init_entry_table__081eaea8(ctx: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut ret = unsafe { ext_08309260(0x08338DD8, 0x0601F30B, 0, ctx) };
    // The table extent is the proven 4 entries; forming the
    // slice is the one raw operation, field access below is
    // ordinary struct access.
    let entries = unsafe {
        core::slice::from_raw_parts_mut(TABLE_BASE as *mut TableEntry, ENTRY_COUNT)
    };
    for entry in entries.iter_mut() {
        let entry_addr = entry as *mut TableEntry as u32;
        unsafe {
            ext_082665c0(entry_addr, 0, ENTRY_STRIDE, ctx);
            ret = ext_082665c0(entry_addr + 8, 0, 6, ctx);
            core::ptr::write_volatile(&mut entry.halfword_at_4, 0xFFFF);
            core::ptr::write_volatile(&mut entry.word_at_16, 0);
        }
    }
    ret
}
