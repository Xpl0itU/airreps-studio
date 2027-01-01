//! S865 stock function at 0x082954DC — Rust port
//! (Task NE-T3) of the C-semantic conversion in
//! `src/app/0829/aws_mce_partner_state_update__082954dc.c`.
//! Behaviour transcribed from the C view, which NE-T1
//! verified AGREES with the stock bytes (embedded
//! disassembly in the C header is exact). Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NE-T3 /
//! adjudication-ne-t3.json).
//!
//! Understanding: the AWS global's +8 link-up byte is
//! stored for every call: the caller's code when the
//! channel lookup (0x082950F2) accepts it, else 0. Codes
//! 0x34/0x38 additionally raise the AWS context byte via
//! 0x082954B4(1). The lock pair 0x082832D0 / (tail)
//! 0x082832EC brackets the C's callees in stock; the C
//! candidate — and so this port — calls only the entry
//! half, exactly as gated for the C (NE-T1 §1: AGREE).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;
#[path = "shared/handover_cluster.rs"]
mod handover_cluster;

use handover_cluster::{AwsLinkUpCode, AWS_LINK_UP_OFF, AWS_STATE_BASE};
use shared::write_byte_wide;

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08277480(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082950f2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082954b4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Log tag base used by every AWS log call in the cluster.
const LOG_TAG_BASE: u32 = 0x0832E2E4;
/// This function's log id (NE-T1 §4, H3's kill test).
const LOG_ID: u32 = 0x06031933;

#[no_mangle]
pub extern "C" fn aws_mce_partner_state_update__082954dc(
    code: u32,
    fwd1: u32,
    fwd2: u32,
    fwd3: u32,
) -> u32 {
    // FFI group: lock entry, then the channel lookup that
    // decides whether the code is stored or zeroed.
    let lookup = unsafe {
        ext_082832d0(code, fwd1, fwd2, fwd3);
        ext_082950f2(code, fwd1, fwd2, fwd3)
    };
    let stored = if lookup != 0 { code } else { 0 };
    // FFI call: the stored value is forwarded onward, as
    // in the C.
    unsafe {
        ext_08277480(stored, fwd1, fwd2, fwd3);
    }
    // The +8 store happens for every argument, before the
    // 0x34/0x38 branch (stock order, NE-T1 §1).
    write_byte_wide(AWS_STATE_BASE + AWS_LINK_UP_OFF, stored);
    if code == AwsLinkUpCode::Code38 as u32 || code == AwsLinkUpCode::Code34 as u32 {
        // FFI call: raise the AWS context byte.
        unsafe {
            ext_082954b4(1, fwd1, fwd2, fwd3);
        }
    }
    // FFI call: the closing log.
    let logged = unsafe { ext_081fc310(LOG_TAG_BASE, LOG_ID, 1, code) };
    // P1-L5A: stock restores its frame and exits by tail
    // call to 0x82832ec, the lock-state reader (which
    // reads no entry register); the log call's register
    // state is what stock carries into it. This
    // supersedes the NE-T3 note above: the tail half of
    // the lock pair is now called.
    unsafe { ext_082832ec(logged, LOG_ID, 1, code) }
}
