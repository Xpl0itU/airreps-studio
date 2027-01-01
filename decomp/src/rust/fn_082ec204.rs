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

extern "C" {
    fn ext_082eb51c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082ec204(returned: u32, cell_ptr: u32, input2: u32, input3: u32) -> u32 {
    // Pure arithmetic over the word at the second
    // argument, as in the C: the shift/subtract sequence
    // is the absolute value, the loop branches are the
    // signed comparisons, and the only memory effects are
    // the initial load and the final store back through
    // the second argument on the loop-exit path.
    // OC fix (NX R3 F10): every exit converges on
    // 0x082EC280 and tail-calls 0x082EB51C(returned,
    // r4_out, r4_out + r2_out, 15); its result is the
    // return on all paths.
    let loaded = read_u32(cell_ptr);
    if loaded == 0 {
        return unsafe { ext_082eb51c(returned, 0, input2, 15) };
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
            // The loop-exit arm tail-calls here, before
            // the final store: r4 = ((sign - 1) &
            // (quotient + 1)) + running, r2 = quotient + 1,
            // then r2 += r4 at the shared exit.
            let r4o = (sign_bit.wrapping_sub(1) & quotient.wrapping_add(1))
                .wrapping_add(running);
            return unsafe {
                ext_082eb51c(returned, r4o, r4o.wrapping_add(quotient).wrapping_add(1), 15)
            };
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
    let new_value = count.wrapping_add(candidate).wrapping_sub(sign_bit);
    write_u32(cell_ptr, (sign_fill as u32) ^ new_value);
    // The shared exit's r4 and clamped r2 (0x8000 - r4,
    // forced to 1 when nonzero), then r2 += r4.
    let r4o = (candidate << 1)
        .wrapping_sub(sign_bit)
        .wrapping_add(1)
        .wrapping_add(running);
    let r2p = 0x8000u32.wrapping_sub(r4o);
    let r2o = if r2p >= 1 { 1 } else { r2p };
    unsafe { ext_082eb51c(returned, r4o, r4o.wrapping_add(r2o), 15) }
}
