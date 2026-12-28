//! S865 stock function at 0x0829cbf8 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0829/app_fn_0829cbf8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: partial (mechanics, from the shipped
//! port) — obtains a buffer, appends a two-byte tail
//! (2, then the index byte) at its length end, fetches
//! a word through a per-index table slot's double
//! indirection, stores it unaligned at end + 4, and
//! submits the buffer carrying that word.

#![no_std]

extern "C" {
    fn ext_081fd370(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0829b5b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082b00e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d11a0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Per-index table base; the slot stride is 0x54.
const SLOT_TABLE: u32 = 0x14242404;
const SLOT_STRIDE: u32 = 0x54;
/// The inner pointer is at slot + 256, the word at
/// inner + 8.
const SLOT_INNER_256: u32 = 256;
const INNER_WORD_8: u32 = 8;
// Tail offsets past the buffer end.
const TAIL_BYTE_1: u32 = 1;
const TAIL_WORD_4: u32 = 4;

/// Volatile halfword read at a raw address (the
/// obtained buffer is a raw address of unprovable
/// extent).
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile unaligned word store at a raw address
/// (`end` derives from the header length, so the word
/// store is unaligned-capable, as in the C).
#[inline(always)]
fn write_u32_unaligned(addr: u32, value: u32) {
    unsafe { core::ptr::write_unaligned(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn build_and_send_message__0829cbf8(index: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    let buf = unsafe { ext_0829b5b2(0xFF, 3, 8, ctx) };
    if buf == 0 {
        return 0;
    }
    let h = read_u16(buf) as u32;
    let end = buf.wrapping_add(h);
    unsafe { ext_081fd370(0, 0x0605D75B, 0, ctx) };
    unsafe { ext_082b00e8(index, 0x0605D75B, 0, ctx) };
    write_u8(end, 2);
    write_u8(end.wrapping_add(TAIL_BYTE_1), index as u8);
    // The word field is fetched through a per-index
    // table slot: *( *(slot + 256) + 8 ).
    let slot = SLOT_STRIDE.wrapping_mul(index).wrapping_add(SLOT_TABLE);
    let inner = read_u32(slot.wrapping_add(SLOT_INNER_256));
    let w = read_u32(inner.wrapping_add(INNER_WORD_8));
    write_u32_unaligned(end.wrapping_add(TAIL_WORD_4), w);
    unsafe { ext_082d11a0(buf, 0, 0, w) };
    1
}
