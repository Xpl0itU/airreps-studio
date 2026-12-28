//! S865 stock function at 0x08365cf4 — Rust port (Task IR3)
//! of the Task IJ readability rewrite in
//! `src/app/0836/app_fn_08365cf4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

// The C's signed-division expression, copied with its
// divide-by-zero and overflow behaviour: 0 for a zero
// divisor, INT_MIN for INT_MIN / -1, else the plain
// signed quotient. The helper is total, so no Rust
// division panic path exists.
fn sdiv(a: u32, d: u32) -> u32 {
    if d == 0 {
        return 0;
    }
    let (a, d) = (a as i32, d as i32);
    if a == i32::MIN && d == -1 {
        return i32::MIN as u32;
    }
    (a / d) as u32
}

#[no_mangle]
pub extern "C" fn fn_08365cf4(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses at fixed addresses: the unsafe
    // boundary, as in the C.
    unsafe {
        let d = core::ptr::read_volatile(0x1420891D as *const u8) as u32;
        let q = sdiv(a0, d);
        let q8 = q & 0xFF;
        let b = core::ptr::read_volatile(0x14208924 as *const u8) as u32;
        let mut sel = if b >= q8 { q8 } else { b };
        let c1 = core::ptr::read_volatile((0x14245EE4 + 1) as *const u8) as u32;
        let c0 = core::ptr::read_volatile(0x14245EE4 as *const u8) as u32;
        if c0 != 0 && c1 == 2 && d > 1 {
            let t = (core::ptr::read_volatile(0x14208925 as *const u8) as u32) >> 2;
            sel = sdiv(a0, t) & 0xFF;
        }
        let base1 = core::ptr::read_volatile(0x14241D8C as *const u32);
        let base2 = core::ptr::read_volatile(0x14208948 as *const u32);
        let w = core::ptr::read_volatile(
            base1.wrapping_add(sel << 1) as *const u16,
        ) as u32;
        core::ptr::write_volatile(base2.wrapping_add(20) as *mut u16, w as u16);
        if c1 <= 1 {
            core::ptr::write_volatile(base2.wrapping_add(36) as *mut u8, 0xF7u8);
        }
        let p = core::ptr::read_volatile(0x14241D50 as *const u32);
        let h = core::ptr::read_volatile(
            p.wrapping_add(sel << 1) as *const u16,
        ) as u32;
        core::ptr::write_volatile(0xB1000034 as *mut u32, h | (h << 16));
        let w2 = core::ptr::read_volatile(0xB1000000 as *const u32);
        core::ptr::write_volatile(0xB1000000 as *mut u32, (w2 & !0x30) | 0x20);
        w
    }
}
