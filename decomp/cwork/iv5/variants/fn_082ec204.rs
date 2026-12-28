//! S865 stock function at 0x082ec204 — Rust port (Task IR3)
//! of the Task IJ3 readability rewrite in
//! `src/app/082e/app_fn_082ec204.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, control flow in safe code).

#![no_std]

/// Volatile word read at a raw address (the cell is
/// caller memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_082ec204(returned: u32, cell_ptr: u32, input2: u32, input3: u32) -> u32 {
    // Pure arithmetic over the word at the second
    // argument, as in the C: the shift/subtract sequence
    // is the absolute value, the loop branches are the
    // signed comparisons, and the only memory effects are
    // the initial load and the final store back through
    // the second argument on the loop-exit path.
    let loaded = read_u32(cell_ptr);
    if loaded == 0 {
        return returned;
    }
    let sign_bit = loaded >> 31;
    let sign_fill = (loaded as i32) >> 31;
    let abs_value = loaded.wrapping_sub(sign_bit) ^ (sign_fill as u32);
    let factor = 0x7F80u32.wrapping_sub(input2).wrapping_add(0x60);
    let mut quotient = (0x4000u32.wrapping_sub(input3).wrapping_mul(factor)) >> 15;
    let mut count: u32 = 1;
    let mut running = input2;
    while quotient != 0 {
        if (count as i32) >= (abs_value as i32) {
            // The C's loop-exit arm returns here, before
            // the final store.
            return returned;
        }
        let doubled = quotient << 1;
        quotient = (input3.wrapping_mul(doubled)) >> 15;
        running = running.wrapping_add(doubled).wrapping_add(2);
        count = count.wrapping_add(1);
    }
    let mut candidate = (((0x8000u32.wrapping_sub(running).wrapping_add(sign_bit)) as i32) >> 1) as u32;
    candidate = candidate.wrapping_sub(1);
    let remainder = abs_value.wrapping_sub(count);
    if (candidate as i32) >= (remainder as i32) {
        candidate = remainder;
    }
    // The C computes two values here and discards one
    // with no memory effect; nothing observable remains.
    let new_value = count.wrapping_add(candidate).wrapping_sub(sign_bit);
    write_u32(cell_ptr, (sign_fill as u32) ^ new_value);
    returned
}
