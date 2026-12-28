//! S865 stock function at 0x082883bc — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0828/app_fn_082883bc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped blocks and
//! helpers, control flow in safe code).
//!
//! The frame is the C's function-local static, shared
//! across calls exactly as in the C; its `[0; 512]`
//! initialiser is BSS zero-fill of a static, not a local
//! buffer shortcut, and is retained deliberately.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279960(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static, shared across
// calls exactly as in the C.
static mut FRAME: [u32; 512] = [0; 512];

/// The descriptor record lives at frame + 992.
const RECORD_OFF: usize = 992;

/// Volatile byte store at a raw address inside the
/// static frame.
#[inline(always)]
fn write_u8(addr: *mut u8, value: u8) {
    unsafe { core::ptr::write_volatile(addr, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: *mut u8, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: *mut u8, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn build_descriptor__082883bc(obj: u32, byte_field: u32, word_field: u32, half_field: u32) -> u32 {
    let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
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
    if obj == 0 {
        unsafe { ext_081fc7fc(0, 0x060E1E7A + 0x58, 0x060E1E7A, 0xAB) };
    }
    // Descriptor fields at record +0/+1/+2/+4, in the
    // C's store order.
    write_u8(bp.wrapping_add(RECORD_OFF), 0x18);
    write_u8(bp.wrapping_add(RECORD_OFF + 1), byte_field as u8);
    write_u16(bp.wrapping_add(RECORD_OFF + 2), half_field as u16);
    write_u32(bp.wrapping_add(RECORD_OFF + 4), word_field);
    unsafe { ext_08279960(obj, (bp as u32).wrapping_add(RECORD_OFF as u32), 0, 0x18) }
}
