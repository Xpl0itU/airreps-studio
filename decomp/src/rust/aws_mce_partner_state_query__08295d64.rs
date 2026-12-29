//! S865 stock function at 0x08295D64 — Rust port
//! (Task NE-T3) of the C-semantic conversion in
//! `src/app/0829/aws_mce_partner_state_query__08295d64.c`.
//! NE-T1 verified the C view AGREES with the stock bytes
//! (embedded disassembly exact), including both release
//! call sites' stack argument 0x03FFFFF1. Proof is the
//! fw-opt adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NE-T3 /
//! adjudication-ne-t3.json).
//!
//! Understanding (NE-T1 §2.2): the gate is the channel
//! lookup 0x08282898(0xD, ctx) == 0, the AWS +8 link-up
//! byte == 0x40 and the +9 latch == 0; any failure logs
//! and returns 0x03FFFFF1. On pass the latch is set, the
//! role scan runs on `sb = [ctx+4]` (the RHOS peer
//! field word at ctx+8's neighbour — `[arg0+4]` in the
//! bytes), and:
//!   - scan result 0 or 0x03FFFFF9: the 6-byte peer copy
//!     into AWS +0xA runs through the 0x08283798 thunk
//!     (ext_ binding; inferred memcpy-style, NE-T1 §2.2);
//!     the latch STAYS 1 — PRESERVED SUSPECTED BUG:
//!     who ever clears +9 after this path is unknown
//!     (NE-T1 §2.2), the clearer is outside this cluster.
//!   - any other nonzero result: release is called
//!     directly and the latch is restored to its old
//!     value (0). PRESERVED: the release stack argument
//!     is 0x03FFFFF1 != 0, so release always takes the
//!     full rollback from this call site (NE-T1 §2.3).
//! The lock pair 0x082832D0/0x082832EC brackets the body
//! in stock and in the C; both halves are called here,
//! as in the C.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;
#[path = "shared/handover_cluster.rs"]
mod handover_cluster;

use handover_cluster::{
    AWS_LINK_UP_OFF, AWS_LINK_UP_ROLE, AWS_PEER_FIELD_OFF, AWS_SCAN_LATCH_OFF, AWS_STATE_BASE,
    RECORD_OFF_23, SENTINEL_COPY_PEER, SENTINEL_FAIL,
};
use shared::{read_byte, read_word, write_byte_wide};

extern "C" {
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826e2f8(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282898(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082966b8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Log tag base / fail-path log id.
const LOG_TAG_BASE: u32 = 0x0832E2E4;
const LOG_ID_FAIL: u32 = 0x0603119A;
/// Channel id for the gate lookup.
const CHANNEL_ID: u32 = 0xD;

#[no_mangle]
pub extern "C" fn aws_mce_partner_state_query__08295d64(
    ctx: u32,
    peer_src: u32,
    fwd2: u32,
    fwd3: u32,
) -> u32 {
    // Entry reads, in the bytes' order: the peer word at
    // ctx+4, then the AWS +8/+9 bytes (NE-T1 §2.2 step 1
    // names ctx+8 as the source of this function's own
    // arg0 in its caller; this function's reads are at
    // +4, per its disassembly).
    let peer_word = read_word(ctx + 4);
    let link_up = read_byte(AWS_STATE_BASE + AWS_LINK_UP_OFF);
    let latch = read_byte(AWS_STATE_BASE + AWS_SCAN_LATCH_OFF);
    // FFI group: lock entry, then the gate lookup.
    let lookup = unsafe {
        ext_082832d0(ctx, peer_src, fwd2, fwd3);
        ext_08282898(CHANNEL_ID, ctx, fwd2, fwd3)
    };
    if lookup != 0 || link_up != AWS_LINK_UP_ROLE || latch != 0 {
        // FFI group: fail log (5th stack argument is the
        // latch, as in the C's frame store), lock exit.
        unsafe {
            ext_081fc33c(LOG_TAG_BASE, LOG_ID_FAIL, 2, link_up, latch);
            ext_082832ec(0, 0, 0, 0);
        }
        return SENTINEL_FAIL;
    }
    // Pass path: latch first, then the scan (bytes'
    // order).
    write_byte_wide(AWS_STATE_BASE + AWS_SCAN_LATCH_OFF, 1);
    // FFI call: the role scan over the peer word.
    let result = unsafe { ext_082966b8(peer_word, 1, fwd2, fwd3) };
    if result == 0 || result == SENTINEL_COPY_PEER {
        // FFI call: 6-byte copy into AWS +0xA through the
        // thunk (ext_ binding per the task boundary).
        // The latch stays 1 on this path — preserved,
        // see the header note.
        unsafe {
            ext_08283798(AWS_STATE_BASE + AWS_PEER_FIELD_OFF, peer_src, 6, fwd3);
        }
    } else {
        // FFI call: direct release. The stack argument
        // 0x03FFFFF1 (nonzero) forces release's full
        // rollback — preserved (NE-T1 §2.3). Args 3/4 are
        // the pre-scan latch (0), as in the C.
        unsafe {
            ext_0826e2f8(link_up, peer_word + RECORD_OFF_23, latch, latch, SENTINEL_FAIL);
        }
        // The direct-release path restores the latch to
        // its pre-scan value.
        write_byte_wide(AWS_STATE_BASE + AWS_SCAN_LATCH_OFF, latch);
    }
    // FFI call: lock exit; the scan result is returned,
    // as in the C.
    unsafe {
        ext_082832ec(0, 0, 0, 0);
    }
    result
}
