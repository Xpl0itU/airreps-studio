//! S865 stock function at 0x08308ad0 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0830/app_fn_08308ad0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the descriptor at the second argument
//! holds a buffer pointer at +52 and a size at +56. When
//! the pointer differs from the inline address (+0x44),
//! the body asks the grow callee for twice the size and
//! rewrites the descriptor; otherwise it allocates a
//! fresh 0x400 block through the second callee, copies
//! the descriptor's three tail bytes to its end, and
//! points the descriptor at it.

#![no_std]

extern "C" {
    fn ext_08309010(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn grow_buffer__08308ad0(a0: u32, desc: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the
    // descriptor and the buffer: the unsafe boundary.
    unsafe {
        let d = desc as *mut u8;
        let tgt = desc.wrapping_add(0x44);
        let p = core::ptr::read_volatile(d.add(52) as *const u32);
        if p != tgt {
            let sz = core::ptr::read_volatile(d.add(56) as *const u32);
            let n = ext_08309fc0(a0, p, sz << 1, tgt);
            if n == 0 {
                return 0xFFFFFFFF;
            }
            core::ptr::write_volatile(d.add(52) as *mut u32, n);
            core::ptr::write_volatile(d.add(56) as *mut u32, sz << 1);
            core::ptr::write_volatile(d as *mut u32, n.wrapping_add(sz));
            return 0;
        }
        let v = ext_08309010(a0, 0x400, a2, tgt);
        if v == 0 {
            return 0xFFFFFFFF;
        }
        core::ptr::write_volatile(d.add(56) as *mut u32, 0x400);
        core::ptr::write_volatile(d.add(52) as *mut u32, v);
        let b70 = core::ptr::read_volatile(d.add(70));
        core::ptr::write_volatile((v as *mut u8).add(1023), b70);
        let b69 = core::ptr::read_volatile(d.add(69));
        core::ptr::write_volatile((v as *mut u8).add(1022), b69);
        let b68 = core::ptr::read_volatile(d.add(68));
        core::ptr::write_volatile((v as *mut u8).add(1021), b68);
        core::ptr::write_volatile(d as *mut u32, v.wrapping_add(0x3FD));
        0
    }
}
