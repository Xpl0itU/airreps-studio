//! S865 stock function at 0x081fcf2c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081f/app_fn_081fcf2c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, the
//! table walk in safe code; the C's tracked register
//! state is carried in named locals, as the shipped
//! port tracked it).
//!
//! Understanding: full (mechanics) — when the first
//! argument is zero, walks the 0xE0-byte table at the
//! global pointer in 0x1420701C in 16-byte entries;
//! for each entry with a nonzero first word it asks
//! the compute callee for a value, copies the entry
//! to the same offset in the destination table with
//! the +8 field replaced by the entry's +8 word minus
//! that value, floored at zero, and logs the entry.
//! The register-file arguments the callees observe
//! are threaded through the walk exactly as the C
//! tracks them, and a closing call runs with the
//! tracked state. Returns zero.

#![no_std]

extern "C" {
    fn ext_081fcb74(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fcb78(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Global table pointer cell.
const G_CELL: u32 = 0x1420701C;
/// The walk covers 0xE0 bytes in 16-byte entries.
const TABLE_LEN: u32 = 0xE0;
const ENTRY_LEN: u32 = 0x10;

/// Volatile word read at a raw address (the source
/// table and the global cell, read through the C's
/// volatile discipline).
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
pub extern "C" fn copy_adjust_table__081fcf2c(gate: u32, dest: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The register-file arguments the callees observe;
    // the C tracks them across the walk, and they start
    // as the entry arguments.
    let (mut state_0, mut state_1, mut state_2, mut state_3) = (gate, dest, fwd2, fwd3);
    if gate == 0 {
        if dest == 0 {
            // FFI call: the unsafe boundary.
            state_0 = unsafe { ext_08267e20(0x06053C79 + 0x47, 0x06053C79, 0xE4, fwd3) };
            state_1 = 0x06053C79;
            state_2 = 0xE4;
        }
        let table = read_u32(G_CELL);
        state_3 = G_CELL;
        if table != 0 {
            let mut off = 0u32;
            while off != TABLE_LEN {
                let entry = table.wrapping_add(off);
                let key = read_u32(entry);
                if key != 0 {
                    // FFI call: the unsafe boundary.
                    let value = unsafe { ext_081fcb74(state_0, state_1, state_2, key) };
                    let target = dest.wrapping_add(off);
                    write_u32(target, read_u32(entry));
                    let field = read_u32(entry.wrapping_add(8));
                    let diff = (field as i32).wrapping_sub(value as i32);
                    let adjusted = if diff < 0 { 0 } else { diff as u32 };
                    write_u32(target.wrapping_add(8), adjusted);
                    write_u32(target.wrapping_add(4), read_u32(entry.wrapping_add(4)));
                    write_u32(target.wrapping_add(12), read_u32(entry.wrapping_add(12)));
                    let first = read_u32(entry);
                    state_3 = first;
                    // FFI call: the unsafe boundary.
                    state_0 = unsafe { ext_08309260(0x08338D68, 0x06053CC5, 2, first) };
                    state_1 = 0x06053CC5;
                    state_2 = 2;
                }
                off += ENTRY_LEN;
            }
        }
        // FFI call: the unsafe boundary.
        unsafe { ext_081fcb78(state_0, state_1, state_2, state_3) };
    }
    0
}
