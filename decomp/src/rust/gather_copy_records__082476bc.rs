//! S865 stock function at 0x082476bc — Rust port (Task IR)
//! of the Task IJ3 readability rewrite in
//! `src/app/0824/app_fn_082476bc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

#[no_mangle]
pub extern "C" fn gather_copy_records__082476bc(dst_base: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    const G: u32 = 0x1423AD10;
    // Volatile accesses through caller-derived addresses,
    // as the C performs them. The word/halfword accesses
    // at dst-6/dst-2 and src+2/src+6 are unaligned-capable
    // in the original (single STR/LDR on this core); they
    // are done with read/write_unaligned here, which has
    // the same memory effect — the harness observes
    // memory, not access granularity.
    let count = unsafe { core::ptr::read_volatile((G + 147) as *const u8) } as u32;
    if count != 0x18 {
        return 0;
    }
    let index_seed = unsafe { core::ptr::read_volatile((G + 146) as *const u8) } as u32;
    let mut n = index_seed.wrapping_add(0x17);
    let mut dst = dst_base.wrapping_add(0x90);
    while dst != dst_base {
        // The C's (int32_t)n % (int32_t)count, with count
        // known 0x18 here; checked_rem is total (no panic
        // path for the unreachable zero-divisor case) and
        // equal on every reachable input.
        let src_index = ((n as i32).checked_rem(count as i32).unwrap_or(0) as u32) & 0xFF;
        let src = G.wrapping_add(6 * src_index);
        n = n.wrapping_sub(1);
        unsafe {
            let w = core::ptr::read_unaligned((src + 2) as *const u32);
            core::ptr::write_unaligned((dst.wrapping_sub(6)) as *mut u32, w);
            let h = core::ptr::read_unaligned((src + 6) as *const u16);
            core::ptr::write_unaligned((dst.wrapping_sub(2)) as *mut u16, h);
        }
        dst = dst.wrapping_sub(6);
    }
    count
}
