//! S865 stock function at 0x0824511c — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/app_fn_0824511c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named frame offsets, the frame zeroing
//! as one scoped block, FFI calls in their own scoped
//! blocks, control flow in safe code). The frame
//! backing store stays the C's function-local static
//! (BSS zero-fill), as in Task IV3's 0x082883bc
//! retention: changing its storage class would change
//! cross-call semantics.
//!
//! Understanding: full (mechanics) — packs two bytes from
//! clamped fields: the first from the low bits of the four
//! arguments interleaved with a clamped caller stack-passed
//! byte, the second from two more clamped caller
//! stack-passed bytes; both bytes are stored in the
//! persistent frame and sent through two calls of the same
//! callee under tags 0x53 and 0x54. What the fields mean
//! is not established.
//!
//! OZ P1-L4 fix (ASM-AUDIT-P1K3 §3, mirror of the C twin):
//! stock reads the three stack bytes at [sp+0x10/+0x14/
//! +0x18] after its push — the AAPCS stack arguments in
//! slots 5..7. The port (like the C twin) read them from
//! the private static frame at +1024/+1028/+1032,
//! permanently zero. They are now real parameters in
//! slots 5..7, taken by their low bytes as stock's ldrb
//! loads do. The final call also takes the P1-H form
//! (bound result + volatile post-call frame reload) so
//! it cannot become a sibling call; stock's final exit
//! is BL + pop {r4, pc}.

#![no_std]

extern "C" {
    fn ext_08247060(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u32; 512] = [0; 512];
// Frame offsets: the two packed-byte slots. (The caller
// stack-passed bytes are parameters now, not frame
// slots — see the header's P1-L4 note.)
const PACKED_OFF_1008: usize = 1008;
const PACKED2_OFF_1012: usize = 1012;
/// Only the first 1024 bytes of the frame are zeroed,
/// as in the C.
const ZERO_LEN: usize = 1024;

/// Volatile byte read at a raw address (the persistent
/// frame, read through the C's volatile discipline).
#[inline(always)]
fn read_u8(addr: *const u8) -> u32 {
    unsafe { core::ptr::read_volatile(addr) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: *mut u8, value: u8) {
    unsafe { core::ptr::write_volatile(addr, value) }
}

#[no_mangle]
pub extern "C" fn pack_fields_and_send__0824511c(field0: u32, field1: u32, field2: u32, field3: u32, stack0: u32, stack1: u32, stack2: u32) -> u32 {
    let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(ZERO_LEN) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let mut byte_1024 = stack0 & 0xFF;
    if byte_1024 >= 3 {
        byte_1024 = 3;
    }
    let packed = ((field3 << 4) & 0x10) | (byte_1024 & 3) | ((field2 << 5) & 0x20) | ((field1 << 6) & 0x40) | (field0 << 7);
    write_u8(bp.wrapping_add(PACKED_OFF_1008), packed as u8);
    let mut byte_1028 = stack1 & 0xFF;
    if byte_1028 >= 0x1F {
        byte_1028 = 0x1F;
    }
    let mut byte_1032 = stack2 & 0xFF;
    if byte_1032 >= 7 {
        byte_1032 = 7;
    }
    let packed2 = (byte_1032 & 7) | (byte_1028 << 3);
    write_u8(bp.wrapping_add(PACKED2_OFF_1012), packed2 as u8);
    let fbase = bp as u32;
    // FFI calls: each is its own scoped block. The final
    // call's result is bound and the packed frame word is
    // volatile-reloaded after it (P1-H form), so the call
    // cannot become a sibling call.
    unsafe { ext_08247060(0x53, fbase.wrapping_add(PACKED_OFF_1008 as u32), 1, packed2) };
    let res = unsafe { ext_08247060(0x54, fbase.wrapping_add(PACKED2_OFF_1012 as u32), 1, packed2) };
    let _ = read_u8(bp.wrapping_add(PACKED_OFF_1008));
    res
}
