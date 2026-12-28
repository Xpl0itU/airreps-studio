//! S865 stock function at 0x0824511c — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/app_fn_0824511c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full (mechanics) — packs two bytes from
//! clamped fields: the first from the low bits of the four
//! arguments interleaved with the clamped stack byte at
//! frame + 1024, the second from the clamped stack bytes
//! at frame + 1028/+1032; both bytes are stored in the
//! persistent frame and sent through two calls of the same
//! callee under tags 0x53 and 0x54. What the fields mean
//! is not established.

#![no_std]

extern "C" {
    fn ext_08247060(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.


#[no_mangle]
pub extern "C" fn pack_fields_and_send__0824511c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the frame, including the stack-passed bytes at +1024 and
    // beyond that are read but never zeroed: the unsafe
    // boundary (the frame is the chain's frame model).
    // Only the first 1024 bytes are zeroed, as in the C.
    unsafe {
        let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
        let bp = frame.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let mut s4 = core::ptr::read_volatile(bp.add(1024) as *const u8) as u32;
        if s4 >= 3 {
            s4 = 3;
        }
        let packed = ((a3 << 4) & 0x10) | (s4 & 3) | ((a2 << 5) & 0x20) | ((a1 << 6) & 0x40) | (a0 << 7);
        core::ptr::write_volatile(bp.add(1008) as *mut u8, packed as u8);
        let mut s5 = core::ptr::read_volatile(bp.add(1028) as *const u8) as u32;
        if s5 >= 0x1F {
            s5 = 0x1F;
        }
        let mut s6 = core::ptr::read_volatile(bp.add(1032) as *const u8) as u32;
        if s6 >= 7 {
            s6 = 7;
        }
        let packed2 = (s6 & 7) | (s5 << 3);
        core::ptr::write_volatile(bp.add(1012) as *mut u8, packed2 as u8);
        let fbase = bp as u32;
        ext_08247060(0x53, fbase.wrapping_add(1008), 1, packed2);
        ext_08247060(0x54, fbase.wrapping_add(1008 + 4), 1, packed2)
    }
}
