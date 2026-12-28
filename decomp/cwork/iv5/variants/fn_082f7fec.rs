//! S865 stock function at 0x082f7fec — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082f/app_fn_082f7fec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a record is assembled at frame + 888 from
//! the second argument's fields, its tail region is
//! cleared and stamped with a header, the first
//! argument is validated against a fixed value set,
//! and the record is submitted through two callees),
//! but what the record represents is not established,
//! so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08226b20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082358fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame offsets (mechanical): the record at +888 and
/// the stamped tail at +916...
const REC_WORD_OFF_888: usize = 888;
const REC_WORD_OFF_892: usize = 892;
const REC_WORD_OFF_896: usize = 896;
const REC_WORD_OFF_900: usize = 900;
const REC_WORD_OFF_904: usize = 904;
const TAIL_OFF_916: usize = 916;
const TAIL_HALF_OFF_920: usize = 920;
const TAIL_OFF_924: usize = 924;
/// Source field offsets (mechanical).
const SRC_WORD_OFF_4: u32 = 4;
const SRC_WORD_OFF_12: u32 = 12;
const SRC_WORD_OFF_16: u32 = 16;
const SRC_BYTE_OFF_8: u32 = 8;
const SRC_BYTE_OFF_9: u32 = 9;

/// Volatile word read at a raw address (the caller
/// struct is raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile halfword store into the frame at `off`.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

/// The first argument's accepted set: {1, 2, 4, 8}
/// through the (1 << tag) & 0x116 bit test, plus the
/// three large values — the C's exact test sequence.
fn tag_accepted(tag: u32) -> bool {
    if tag == 0x100 {
        true
    } else if tag > 0x100 {
        tag == 0x200 || tag == 0x2000
    } else if tag.wrapping_sub(1) > 7 {
        false
    } else {
        ((1u32 << tag) & 0x116) != 0
    }
}

#[no_mangle]
pub extern "C" fn fn_082f7fec(tag: u32, source: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame: the record lives at
    // frame + 888. The frame is part of the chain's
    // frame model, so it stays a raw buffer; only the
    // first 1024 bytes are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    if tag == 1 {
        // FFI call in its own scoped block.
        let early = unsafe { ext_082358fc(tag, source, fwd2, fwd3) };
        if early != 0 {
            // FFI call in its own scoped block.
            unsafe { ext_08235900(0, 0x060957A9, tag, tag) };
            return 2;
        }
    }
    // The field gathers run in the C's order.
    frame_write_u32(bp, REC_WORD_OFF_904, read_u32(source.wrapping_add(SRC_WORD_OFF_16)));
    frame_write_u32(bp, REC_WORD_OFF_900, read_u8(source.wrapping_add(SRC_BYTE_OFF_9)));
    frame_write_u32(bp, REC_WORD_OFF_896, read_u32(source.wrapping_add(SRC_WORD_OFF_12)));
    frame_write_u32(bp, REC_WORD_OFF_892, read_u32(source.wrapping_add(SRC_WORD_OFF_4)));
    frame_write_u32(bp, REC_WORD_OFF_888, read_u8(source.wrapping_add(SRC_BYTE_OFF_8)));
    // FFI calls: each is its own scoped block.
    unsafe { ext_08235900(0, 0x06097697, 6, tag) };
    unsafe { ext_082665c0(frame_addr.wrapping_add(TAIL_OFF_916 as u32), 0, 0x5C, tag) };
    frame_write_u32(bp, TAIL_OFF_916, 8);
    frame_write_u16(bp, TAIL_HALF_OFF_920, tag as u16);
    if !tag_accepted(tag) {
        return 0xFFFFFFFF;
    }
    // FFI calls: each is its own scoped block.
    unsafe { ext_08309de0(frame_addr.wrapping_add(TAIL_OFF_924 as u32), source, 0x54, 8) };
    unsafe { ext_08226b20(0xFFFFFFFF, frame_addr.wrapping_add(TAIL_OFF_916 as u32), 0x54, 8) };
    0
}
