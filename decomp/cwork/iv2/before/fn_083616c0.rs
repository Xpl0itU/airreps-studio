//! S865 stock function at 0x083616c0 — Rust port (Task IR3)
//! of the Task IJ readability rewrite in
//! `src/app/0836/app_fn_083616c0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0834bc10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834c2fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e814(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_083616c0(a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 48-byte buffer, 4-aligned here ([u32; 12]);
    // the word at buffer + 16 is read back after the
    // second call, as in the C.
    let mut buf = core::mem::MaybeUninit::<[u32; 12]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let b325 = core::ptr::read_volatile(a0.wrapping_add(325) as *const u8) as u32;
        if b325 == 0xFF {
            return a0;
        }
        let mut zp = bp;
        while zp < bp.add(48) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let bufaddr = bp as u32;
        let w216 = core::ptr::read_volatile(a0.wrapping_add(216) as *const u32);
        ext_0835e814(w216.wrapping_add(0x6C), bufaddr.wrapping_add(8), a2, b325);
        let mut v = ext_0835ea44(
            a0.wrapping_add(0x90),
            bufaddr.wrapping_add(8),
            bufaddr.wrapping_add(16),
            b325,
        );
        let cnt = core::ptr::read(bp.add(16) as *const u32);
        if cnt > 3 {
            return v;
        }
        let b1 = core::ptr::read_volatile(a0.wrapping_add(1) as *const u8) as u32;
        if (b1 & 0x10) != 0 {
            return v;
        }
        let p = core::ptr::read_volatile(a0.wrapping_add(216) as *const u32);
        let w112 = core::ptr::read_volatile(p.wrapping_add(112) as *const u32);
        let h108 = core::ptr::read_volatile(p.wrapping_add(108) as *const u16) as u32;
        core::ptr::write(bp.add(36) as *mut u16, h108 as u16);
        core::ptr::write(bp.add(32) as *mut u32, w112);
        core::ptr::write(bp.add(40) as *mut u32, 2);
        core::ptr::write(bp.add(44) as *mut u16, 0x04E2u16);
        v = ext_0835ea44(
            a0.wrapping_add(0x90),
            bufaddr.wrapping_add(32),
            bufaddr.wrapping_add(24),
            0x04E2,
        );
        let b3 = core::ptr::read_volatile(a0.wrapping_add(3) as *const u8) as u32;
        v = ext_0834bc10(b3, bufaddr.wrapping_add(32), bufaddr.wrapping_add(24), 0x04E2);
        let b3b = core::ptr::read_volatile(a0.wrapping_add(3) as *const u8) as u32;
        core::ptr::write(bp.add(0) as *mut u32, b3b);
        v = ext_0834c2fc(
            bufaddr.wrapping_add(24),
            bufaddr.wrapping_add(32),
            a0.wrapping_add(0x90),
            bufaddr.wrapping_add(40),
        );
        let b1b = core::ptr::read_volatile(a0.wrapping_add(1) as *const u8) as u32;
        core::ptr::write_volatile(a0.wrapping_add(1) as *mut u8, (b1b | 0x10) as u8);
        v
    }
}
