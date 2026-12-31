//! S865 stock function at 0x081f7560 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f7560.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped frame helpers with
//! named offsets, the frame zeroing as one scoped block).
//!
//! What it does (traced from the body): packs a record into
//! the top of the chain's 2048-byte frame model: five fields
//! are gathered from the stack-passed argument area at
//! frame + 1024 and above (reads transcribed verbatim, as
//! in the C) into frame words +988..+1008, the constant 2
//! goes to +1000, and `stored_word` to +984; then the
//! submit helper is called with the first three arguments
//! forwarded and a literal 1 in the fourth slot.
//! OZ Phase 1-C (gate failure, asm exit form CLEAN): in
//! stock the record is built at the function's own sp, so
//! it IS the callee's stack-argument block — 0x081F7474
//! reads the seven words back from its stack slots. The
//! port therefore passes the seven record words as the
//! callee's stack arguments (AAPCS slots 5..11); calling
//! with register arguments only left the callee reading
//! the candidate's unrelated stack top.

#![no_std]

extern "C" {
    fn ext_081f7474(
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
        _: u32,
    ) -> u32;
}

// Frame offsets of the gathered fields: the destination
// word in the record area (+984..+1008) and the source in
// the stack-passed argument area (+1024 and above). The
// frame layout is the chain's model, so the names stay
// mechanical.
const DST_WORD_984: usize = 984;
const DST_WORD_988: usize = 988;
const DST_WORD_992: usize = 992;
const DST_WORD_996: usize = 996;
const DST_WORD_1000: usize = 1000;
const DST_WORD_1004: usize = 1004;
const DST_WORD_1008: usize = 1008;
const SRC_BYTE_1024: usize = 1024;
const SRC_BYTE_1028: usize = 1028;
const SRC_HALF_1032: usize = 1032;
const SRC_BYTE_1036: usize = 1036;
const SRC_BYTE_1040: usize = 1040;

/// Volatile byte read from the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_read_u8(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off) as *const u8) as u32 }
}

/// Volatile halfword read from the frame at `off`.
#[inline(always)]
fn frame_read_u16(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off) as *const u16) as u32 }
}

/// Volatile word store into the frame at `off`.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn pack_frame_record__081f7560(
    fwd0: u32,
    fwd1: u32,
    fwd2: u32,
    stored_word: u32,
) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]).
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let w1008 = frame_read_u8(bp, SRC_BYTE_1040);
    frame_write_u32(bp, DST_WORD_1008, w1008);
    let w1004 = frame_read_u8(bp, SRC_BYTE_1036);
    frame_write_u32(bp, DST_WORD_1004, w1004);
    frame_write_u32(bp, DST_WORD_1000, 2);
    let w996 = frame_read_u16(bp, SRC_HALF_1032);
    frame_write_u32(bp, DST_WORD_996, w996);
    let w992 = frame_read_u8(bp, SRC_BYTE_1028);
    frame_write_u32(bp, DST_WORD_992, w992);
    frame_write_u32(bp, DST_WORD_984, stored_word);
    let w988 = frame_read_u8(bp, SRC_BYTE_1024);
    frame_write_u32(bp, DST_WORD_988, w988);
    // The record words go to the callee as its stack
    // arguments, in stock order (record +0 first).
    unsafe {
        ext_081f7474(
            fwd0, fwd1, fwd2, 1, stored_word, w988, w992, w996, 2, w1004, w1008,
        )
    }
}
