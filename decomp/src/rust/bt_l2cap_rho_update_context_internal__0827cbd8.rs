//! S865 stock function at 0x0827CBD8 — Rust port
//! (Task NE-T3) of the C-semantic conversion in
//! `src/app/0827/bt_l2cap_rho_update_context_internal__0827cbd8.c`.
//! NE-T1 verified the C view AGREES with the stock bytes
//! (embedded disassembly exact). Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NE-T3 /
//! adjudication-ne-t3.json).
//!
//! Understanding: republishes the role value to the
//! log/printf path (0x081E4E00) and fans out to one of
//! two per-role context appliers: 0x0827CA40 for role
//! 0x40, 0x0827CAA4 for role 0x20; any other role takes
//! the second log-format call. A null context takes the
//! first log-format call before the printf. It touches
//! neither the HCI RX queue nor the AWS global
//! (NE-T1 §2.5). Always returns 0. The second and third
//! arguments of the callees after the first are the
//! caller registers as the C candidate carries them;
//! they are forwarded locals here, as in the C.

#![no_std]

extern "C" {
    fn ext_081e4e00(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827ca40(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827caa4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Format-string bases for the two log-format calls; the
/// called string is base + 0x4E in both cases.
const LOG_STR_NULL_CTX: u32 = 0x060DBAE4;
const LOG_STR_OTHER_ROLE: u32 = 0x060DBB5A;
/// The printf callee's format word.
const PRINTF_FORMAT: u32 = 0x0832CAC0;
/// Role selecting the first applier.
const ROLE_40: u32 = 0x40;
/// Role selecting the second applier.
const ROLE_20: u32 = 0x20;

#[no_mangle]
pub extern "C" fn bt_l2cap_rho_update_context_internal__0827cbd8(
    role: u32,
    ctx: u32,
    mut fwd2: u32,
    mut fwd3: u32,
) -> u32 {
    if ctx == 0 {
        // FFI call: null-context log-format call. Its
        // r2/r3 (base, 0x70) are what the following
        // printf call carries, as in the C.
        fwd2 = LOG_STR_NULL_CTX;
        fwd3 = 0x70;
        unsafe {
            ext_081fc7fc(ctx, fwd2 + 0x4E, fwd2, fwd3);
        }
    }
    // FFI call: the role printf. The second argument is
    // the role, as in the C.
    unsafe {
        ext_081e4e00(PRINTF_FORMAT, role, fwd2, fwd3);
    }
    if role == ROLE_40 {
        // FFI call: per-role context applier for 0x40.
        unsafe {
            ext_0827ca40(ctx, role, fwd2, fwd3);
        }
    } else if role == ROLE_20 {
        // FFI call: per-role context applier for 0x20.
        unsafe {
            ext_0827caa4(ctx, role, fwd2, fwd3);
        }
    } else {
        // FFI call: other-role log-format call.
        unsafe {
            ext_081fc7fc(0, LOG_STR_OTHER_ROLE + 0x4E, LOG_STR_OTHER_ROLE, 0x78);
        }
    }
    0
}
