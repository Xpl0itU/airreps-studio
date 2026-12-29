//! S865 stock function at 0x0828bf00 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_0828bf00.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a drain loop over the record reached through the first
//! argument plus 31: each pass compares the available count
//! (second argument) against the record's remaining need —
//! the halfword at +4 minus one, less the halfword at +6,
//! all in 16-bit arithmetic — and either satisfies it
//! through two callee passes plus a log call, or credits
//! the remainder into the +6 halfword and empties the
//! available count; the loop ends when the record pointer
//! or the available count runs out, returning the last
//! callee result or the first argument), but what the
//! record meters is not established, so the entry keeps
//! its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826be5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281eba(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Offset of the record pointer word in the owner.
const REC_PTR_OFF_31: u32 = 31;
/// Record offsets: the two metering halfwords.
const HALF_OFF_4: u32 = 4;
const HALF_OFF_6: u32 = 6;

/// Volatile word read at a raw address (the caller
/// record is raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_0828bf00(owner: u32, available: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut available = available;
    let mut result = owner;
    loop {
        let record = read_u32(owner.wrapping_add(REC_PTR_OFF_31));
        if record == 0 || available == 0 {
            return result;
        }
        let half_at_4 = read_u16(record.wrapping_add(HALF_OFF_4)) as u16;
        let half_at_6 = read_u16(record.wrapping_add(HALF_OFF_6)) as u16;
        let decremented = half_at_4.wrapping_sub(1) as u32;
        let count = decremented as u16;
        let need = count.wrapping_sub(half_at_6) as u32;
        if available >= need {
            unsafe { ext_08281eba(owner.wrapping_add(REC_PTR_OFF_31), 0, decremented, need) };
            unsafe { ext_0826be5c(record, 0, decremented, need) };
            available = available.wrapping_add(half_at_6.wrapping_sub(count) as u32) & 0xFFFF;
            result = unsafe { ext_081fc2e4(0x0832D44F, 0x0602FC47, 1, record) };
        } else {
            write_u16(
                record.wrapping_add(HALF_OFF_6),
                half_at_6.wrapping_add(available as u16),
            );
            available = 0;
        }
    }
}
