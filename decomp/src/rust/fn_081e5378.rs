//! S865 stock function at 0x081e5378 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081e5378.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a lookup callee resolves an object from a
//! two-word frame key; the object's counter fields at
//! +16/+20 are advanced, its fields are packed into
//! frame bytes at +1004..+1012, its tail word is
//! published to 0x14230344, and a one-shot flag at
//! 0x14230341 gates a final callee), but the object's
//! role is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_081dd958(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08305498(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Published tail word and one-shot flag cells.
const TAIL_CELL: u32 = 0x14230344;
const FLAG_CELL: u32 = 0x14230341;
/// Frame offsets: the two key words and the packed
/// byte area.
const KEY_WORD_OFF_992: usize = 992;
const KEY_WORD_OFF_996: usize = 996;
const PACK_BYTE_OFF_1004: usize = 1004;
const PACK_BYTE_OFF_1005: usize = 1005;
const PACK_BYTE_OFF_1006: usize = 1006;
const PACK_BYTE_OFF_1007: usize = 1007;
const PACK_BYTE_OFF_1008: usize = 1008;
const PACK_BYTE_OFF_1009: usize = 1009;
const PACK_BYTE_OFF_1010: usize = 1010;
const PACK_HALF_OFF_1012: usize = 1012;
/// Object offsets (mechanical): the counter words, the
/// tail word, and the words whose low bytes are packed.
const OBJ_WORD_OFF_0: u32 = 0;
const OBJ_WORD_OFF_4: u32 = 4;
const OBJ_WORD_OFF_8: u32 = 8;
const OBJ_WORD_OFF_12: u32 = 12;
const OBJ_WORD_OFF_16: u32 = 16;
const OBJ_WORD_OFF_20: u32 = 20;
const OBJ_WORD_OFF_24: u32 = 24;
const OBJ_WORD_OFF_32: u32 = 32;

/// Volatile word read at a raw address (the resolved
/// object is raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile byte store into the frame at `off`.
#[inline(always)]
fn frame_write_u8(bp: *mut u8, off: usize, value: u8) {
    unsafe { core::ptr::write_volatile(bp.add(off), value) }
}

/// Volatile halfword store into the frame at `off`.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

/// The low byte of the object word at `off`, as the
/// C's byte_from reads it.
#[inline(always)]
fn object_byte(object: u32, off: u32) -> u8 {
    read_u32(object.wrapping_add(off)) as u8
}

#[no_mangle]
pub extern "C" fn fn_081e5378(key0: u32, key1: u32, fwd2: u32, fwd3: u32) -> u32 {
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
    frame_write_u32(bp, KEY_WORD_OFF_992, key0);
    frame_write_u32(bp, KEY_WORD_OFF_996, key1);
    let object = unsafe { ext_08305498(frame_addr + KEY_WORD_OFF_992 as u32, key1, fwd2, fwd3) };
    let field_at_20 = read_u32(object.wrapping_add(OBJ_WORD_OFF_20));
    write_u32(object.wrapping_add(OBJ_WORD_OFF_20), field_at_20.wrapping_add(0x76C));
    let field_at_16 = read_u32(object.wrapping_add(OBJ_WORD_OFF_16));
    let derived = field_at_20.wrapping_sub(0x78);
    write_u32(object.wrapping_add(OBJ_WORD_OFF_16), field_at_16.wrapping_add(1));
    if derived > 0x7F {
        return 0;
    }
    frame_write_u8(bp, PACK_BYTE_OFF_1010, field_at_20.wrapping_add(0x788) as u8);
    frame_write_u8(bp, PACK_BYTE_OFF_1008, field_at_16.wrapping_add(1) as u8);
    frame_write_u8(bp, PACK_BYTE_OFF_1007, object_byte(object, OBJ_WORD_OFF_12));
    frame_write_u8(bp, PACK_BYTE_OFF_1006, object_byte(object, OBJ_WORD_OFF_8));
    frame_write_u8(bp, PACK_BYTE_OFF_1005, object_byte(object, OBJ_WORD_OFF_4));
    frame_write_u8(bp, PACK_BYTE_OFF_1004, object_byte(object, OBJ_WORD_OFF_0));
    frame_write_u8(bp, PACK_BYTE_OFF_1009, object_byte(object, OBJ_WORD_OFF_24));
    frame_write_u16(bp, PACK_HALF_OFF_1012, 0);
    let tail = read_u32(object.wrapping_add(OBJ_WORD_OFF_32));
    write_u32(TAIL_CELL, tail);
    let flag = read_u8(FLAG_CELL);
    if flag != 0 {
        return 1;
    }
    let final_result = unsafe { ext_081dd958(frame_addr + PACK_BYTE_OFF_1004 as u32, derived, tail, flag) };
    if final_result != 0 {
        return 0;
    }
    write_u8(FLAG_CELL, 1);
    1
}
