//! S865 stock function at 0x0823d220 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_0823d220.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped blocks per FFI
//! call, the buffer zeroing as one scoped block,
//! control flow in safe code).
//!
//! What it does (traced from the body): an 8-byte local
//! buffer is passed to the fill helper (pointers to its
//! second word and to offset 3, plus `value`); the filled
//! word is stored as a byte at the fixed address
//! 0x1420768D and logged through the trace helper, whose
//! result is returned.

#![no_std]

extern "C" {
    fn ext_081d44d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The fixed output cell the filled word's low byte
/// is stored to.
const OUTPUT_CELL: u32 = 0x1420768D;

/// Plain word read at a raw address (the local buffer
/// read-back is a plain load in the C, not volatile).
#[inline(always)]
fn read_plain_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_0823d220(_unused0: u32, _unused1: u32, value: u32, _unused3: u32) -> u32 {
    // The C's 8-byte buffer, 4-aligned here ([u32; 2]);
    // the callee fills its second word, read back with
    // the C's plain load.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // Buffer zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    // MS-G restatement (MS2 word-store form): the buffer is
    // a 4-aligned [u32; 2]; zeroing it as two word stores
    // writes exactly the same eight zero bytes.
    unsafe {
        core::ptr::write_volatile(bp as *mut u32, 0);
        core::ptr::write_volatile((bp as *mut u32).add(1), 0);
    }
    let base = bp as u32;
    unsafe { ext_081d44d4(base.wrapping_add(4), base.wrapping_add(3), value, 0) };
    let filled = read_plain_u32(base.wrapping_add(4));
    write_u8(OUTPUT_CELL, filled as u8);
    unsafe { ext_08309260(0x08339318, 0x0609D9DC, 1, filled & 0xFF) }
}
