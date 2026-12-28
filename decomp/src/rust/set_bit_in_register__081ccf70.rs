//! S865 stock function at 0x081ccf70 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/081c/app_fn_081ccf70.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081cd37e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cd39c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ccebc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e10c8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's file-static carry cell for sh_lsl, mirrored so
// the helper's writes land exactly as in the C.
static mut SHC: i32 = 0;

// The C's sh_lsl helper (always_inline there): the count
// is masked to 8 bits; the carry out goes to SHC.
#[inline(always)]
fn sh_lsl(v: u32, n_in: u32) -> u32 {
    let n = n_in & 0xFF;
    unsafe {
        if n == 0 {
            core::ptr::write_volatile(core::ptr::addr_of_mut!(SHC), -1);
            return v;
        }
        if n < 32 {
            core::ptr::write_volatile(
                core::ptr::addr_of_mut!(SHC),
                ((v >> (32 - n)) & 1) as i32,
            );
            return v << n;
        }
        core::ptr::write_volatile(core::ptr::addr_of_mut!(SHC), 0);
        0
    }
}

#[no_mangle]
pub extern "C" fn set_bit_in_register__081ccf70(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let v1 = ext_081cd37e(a0, a1, a2, a3);
        let v2 = ext_081ccebc(a0, a1, a2, a3);
        if v2 == 0 {
            return !1u32;
        }
        if v1 > 3 {
            return !1u32;
        }
        let e = 0x040244E8u32.wrapping_add(v1 << 4);
        let b = core::ptr::read_volatile(e as *const u8) as u32;
        if b == 1 {
            return !2u32;
        }
        ext_082665c0(e, 0, 0x10, b);
        core::ptr::write_volatile(e.wrapping_add(12) as *mut u8, 0u8);
        let w = core::ptr::read_volatile((0xA2130C00u32 + 4) as *const u32);
        let nw = sh_lsl(1, a0) | w;
        core::ptr::write_volatile((0xA2130C00u32 + 4) as *mut u32, nw);
        ext_081cd39c(a0, w, 0xA2130C00, nw);
        let b2 = core::ptr::read_volatile((0x14209468u32).wrapping_add(a0) as *const u8) as u32;
        ext_081e10c8(b2, w, 0xA2130C00, nw);
        0
    }
}
