//! S865 stock function at 0x08271cdc — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_08271cdc.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped frame helpers with
//! named offsets, the frame zeroing as one scoped block).
//!
//! What it does (traced from the body; the port's original
//! name evidence): builds a record in the chain's frame
//! model at frame + 1000 — the four argument words, then
//! the tag halfword 0x200E at +1008 with the tail bytes
//! +1010..+1014 zeroed — notifies two helpers, sends the
//! record through the send helper, parks its result in
//! the record's second word, notifies the last helper,
//! and returns the parked result.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Frame offsets of the record at frame + 1000 and its
// fields (the chain's frame model, so the names stay
// mechanical).
const WORD_1000: usize = 1000;
const WORD_1004: usize = 1004;
const WORD_1008: usize = 1008;
const WORD_1012: usize = 1012;
const HALF_1008: usize = 1008;
/// First tail byte offset; the five tail bytes are
/// 1010..=1014, computed arithmetically (JU §1c form).
const TAIL_FIRST: usize = 1010;
/// Send argument: the record address + 8.
const SEND_OFF_8: u32 = 0x08;

/// Volatile word read from the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_read_u32(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off) as *const u32) }
}

/// Volatile word store into the frame at `off`.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile halfword store into the frame at `off`.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

/// Volatile unaligned word store into the frame at
/// `off` (the tail run at 1010 is 2-aligned only).
#[inline(always)]
fn frame_write_u32_unaligned(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_unaligned(bp.add(off) as *mut u32, value) }
}

/// Volatile byte store into the frame at `off`.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

#[no_mangle]
pub extern "C" fn build_and_send_record__08271cdc(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 1000
    // is built in place and its address reaches callees.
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
    let frame_addr = bp as u32;
    frame_write_u32(bp, WORD_1000, word0);
    frame_write_u32(bp, WORD_1004, word1);
    frame_write_u32(bp, WORD_1008, word2);
    frame_write_u32(bp, WORD_1012, word3);
    unsafe { ext_082832d0(word0, word1, word2, word3) };
    unsafe { ext_081fc2e4(0x0830F803, 0x0604A4C4, 0, word3) };
    frame_write_u16(bp, HALF_1008, 0x200E);
    // Merged tail zeroing (MS2): bytes 1010..=1014 are
    // zeroed as a halfword at 1010, a halfword at 1012
    // and the byte at 1014 — the same zero bytes.
    frame_write_u32_unaligned(bp, TAIL_FIRST, 0);
    frame_write_u8(bp, TAIL_FIRST + 4, 0);
    let sent = unsafe {
        ext_0826bfb0(
            frame_addr.wrapping_add(WORD_1000 as u32).wrapping_add(SEND_OFF_8),
            0,
            0x08272405,
            0x200E,
        )
    };
    frame_write_u32(bp, WORD_1004, sent);
    unsafe { ext_082832ec(sent, 0, 0x08272405, 0x200E) };
    frame_read_u32(bp, WORD_1004)
}
