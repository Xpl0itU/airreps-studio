//! S865 stock function at 0x0825a0fc — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_0825a0fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a descriptor is assembled in the frame from the constant record at 0x0830ACCA plus
//! the second argument, a validate callee runs over
//! it, a conditional second validation can stamp the
//! descriptor's tag byte to 3, and a submit callee
//! finishes), but the descriptor's role is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08259cc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259ef4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f03c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Constant record the descriptor is built from.
const RECORD: u32 = 0x0830ACCA;
/// Frame offsets (mechanical: the frame layout is the
/// chain's model): the descriptor fields at the top of
/// the zeroed range.
const DESC_WORD_OFF_996: usize = 996;
const DESC_WORD_OFF_1000: usize = 1000;
const DESC_HALF_OFF_1004: usize = 1004;
const DESC_BYTE_OFF_1006: usize = 1006;
const DESC_TAG_BYTE_OFF: usize = 1003;
/// Source record offsets.
const REC_WORD_OFF_0: usize = 0;
const REC_WORD_OFF_4: usize = 4;
const REC_HALF_OFF_8: usize = 8;
const REC_BYTE_OFF_10: usize = 10;

/// Volatile word read at a raw address (the constant
/// record is raw memory at a fixed address).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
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

/// Volatile byte store into the frame at `off`.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

#[no_mangle]
pub extern "C" fn fn_0825a0fc(fwd0: u32, tag_source: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation. Only the first 1024 bytes are
    // zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    let word0 = read_u32(RECORD.wrapping_add(REC_WORD_OFF_0 as u32));
    let word1 = read_u32(RECORD.wrapping_add(REC_WORD_OFF_4 as u32));
    frame_write_u32(bp, DESC_WORD_OFF_996, word0);
    frame_write_u32(bp, DESC_WORD_OFF_1000, word1);
    let half = read_u16(RECORD.wrapping_add(REC_HALF_OFF_8 as u32));
    let byte = read_u8(RECORD.wrapping_add(REC_BYTE_OFF_10 as u32));
    frame_write_u16(bp, DESC_HALF_OFF_1004, half as u16);
    frame_write_u8(bp, DESC_BYTE_OFF_1006, byte as u8);
    frame_write_u8(bp, DESC_TAG_BYTE_OFF, tag_source as u8);
    let mut r3v = frame_addr + 1004;
    let validated = unsafe { ext_0825f03c(word0, half, byte, r3v) };
    if validated == 1 && tag_source == 1 {
        let rechecked = unsafe { ext_08259cc0(fwd0, half, byte, r3v) };
        if rechecked == 1 {
            r3v = 3;
            frame_write_u8(bp, DESC_TAG_BYTE_OFF, 3);
        }
    }
    unsafe { ext_08259ef4(fwd0, frame_addr + 996, 0x0B, r3v) }
}
