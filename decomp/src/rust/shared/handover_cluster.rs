//! Shared state model for the handover cluster (Task NE-T3):
//! the AWS-MCE partner/role functions, the HCI RHO RX-queue
//! release/rollback pair, `rho_state_dispatch` and the L2CAP
//! RHO context republisher. One module for the cluster; the
//! per-record ports under `src/rust/` import the constants
//! and types they use with
//! `#[path = "shared/handover_cluster.rs"] mod` + `use`.
//!
//! Recovery table (Task NE-T1 evidence, INVESTIGATION-T1.md;
//! confidence: proven = read off the stock bytes in NE-T1's
//! run, inferred = consistent reading, unknown = not
//! established). A field with no evidence keeps a mechanical
//! name.
//!
//! AWS global at 0x1424193C (`AwsMceState`):
//!   +0x00..+0x08  bytes 0..8 — never touched in this cluster — unknown
//!   +0x08  u8  link_up_code — written by partner_state_update
//!          (its arg when the channel lookup 0x082950F2(arg)
//!          succeeds, else 0); read by partner_state_query's
//!          gate (must equal 0x40). Values observed: 0x34,
//!          0x38, 0x40 (update args; 0x34/0x38 also trigger
//!          the +0x10 setter). proven (NE-T1 §2.2).
//!   +0x09  u8  scan_latch — set to 1 by query before the
//!          role scan; restored to the pre-scan value (0) by
//!          query only on the scan's "other nonzero" path.
//!          On the 0 / 0x03FFFFF9 path it stays 1; who clears
//!          it afterwards is unknown (NE-T1 §2.2). proven.
//!   +0x0A  [u8; 6] peer_field — written by query through the
//!          0x08283798 thunk (dst = global + 0xA, len 6) on
//!          the 0 / 0x03FFFFF9 path. Inferred: a BD_ADDR
//!          field (6-byte shape); identity not proven.
//!   +0x10  u8  (in the AWS context at the same base, per
//!          NE-T1 §1) set via 0x082954B4(1) by update for
//!          args 0x34/0x38 only. Role unknown.
//!   The word at 0x14241950 (global + 0x14) receives the
//!   0x081FC7D8() result in role_scan's exit path. proven.
//!
//! RHOS context at 0x142318B0 (read, not modelled as a
//! struct here — only query's use is in this cluster):
//!   +6 state byte (0x40 = role held), +7 byte, +8 u32 peer
//!   field (query's arg0 source: `sb = [ctx+8]`, then the
//!   scan walks `sb + 0x23`), +0x14 gate byte (0x60),
//!   +0x1C/+0x20 64-bit peer field, +0x24/+0x28 timer
//!   slots. proven as offsets/uses (NE-T1 §2.6); field
//!   roles beyond those uses unknown.
//!
//! RHO RX-queue globals (not one struct — separate cells):
//!   0x14241415  u32 queue word (unaligned address; nonzero
//!          = queue nonempty). Drained by rollback and by
//!          release's inline drain; zeroed byte-wise by
//!          release after its inline drain. proven.
//!   0x14241419  u8 flag byte — zeroed by release for every
//!          handle at entry, and by rollback at teardown.
//!          Role unknown. proven as write sites.
//!   0x1424141A  u8 flag byte — same write pattern as +19.
//!   0x1424141C  u32 slot buffer pointer — freed via
//!          0x082824B0 and cleared by rollback (tags
//!          0x0832C050 line 0xE1) and by release's slot-free
//!          (tag 0x0832C08D, lines 0x233 / 0x1F9). proven.
//!   0x142416FC  u32 list-head cell; [cell] + 0x20 is the
//!          requeue list head both drains append to via
//!          0x08281EA4. proven.
//!   0x142418C4  u32 state word — bit 1 set by the tail
//!          target 0x08283348 (ext_ binding here) with a
//!          notify call; consumer unknown (NE-T1 §2.3).
//!   RX node: +0x12 u8 flag byte (bit 0 cleared by both
//!          drains when set — stock bytes test bit 0, see
//!          the rollback port), +0x13 u8 type byte (inline
//!          drain only: 2 or 4 = requeue, other = free).
//!          proven.
//!
//! Role table walked by role_scan: 13 callback words at
//! 0x0832E37C, each called as cb(record + 0x23); the record
//! pointers come from 0x082757A0(buf, 2). proven.
//!
//! rho_state_dispatch: state record (arg0): +0 u8 state
//! (enum `RhoDispatchState`, values 0..4 proven, >4 asserts),
//! +1 u8 key byte (lookup key in states 1..3), +8 u16
//! result halfword, +12 u32 forwarded word. Object at
//! [0x14242DCC]: +4 u8 (guard + callee arg), +5 u8 (state-0
//! flag, ==1 selects the stay-at-1 arm), +584 u32
//! (state-2 forwarded word), +591 u8 side byte (written in
//! states 3/4), +0x334 table base for the state-3/4
//! lookups. proven as offsets/uses (NE-T1 §2.4); roles
//! beyond those uses unknown.
//!
//! Query return sentinels: 0x03FFFFF1 (fail / release
//! stack arg), 0x03FFFFF9 (scan result: copy-peer path),
//! 0x03FFFFFA (retry re-arm value in rhos_retry_check —
//! producer inside this cluster not identified, NE-T1
//! §2.6; named here only as a value, no port returns it).

#![allow(dead_code)]

/// AWS global base (0x1424193C).
pub const AWS_STATE_BASE: u32 = 0x1424193C;
/// AWS global +8: link-up code byte.
pub const AWS_LINK_UP_OFF: u32 = 8;
/// AWS global +9: scan latch byte.
pub const AWS_SCAN_LATCH_OFF: u32 = 9;
/// AWS global +0xA: 6-byte peer field.
pub const AWS_PEER_FIELD_OFF: u32 = 0xA;
/// The link-up code that opens query's gate.
pub const AWS_LINK_UP_ROLE: u32 = 0x40;
/// Word receiving the 0x081FC7D8 result (AWS global +0x14).
pub const AWS_SCAN_RESULT_WORD: u32 = 0x14241950;
/// Role-scan callback table (13 words).
pub const ROLE_CALLBACK_TABLE: u32 = 0x0832E37C;
/// Callback count in the role table.
pub const ROLE_CALLBACK_COUNT: u32 = 13;
/// Record offset passed to each role callback / release.
pub const RECORD_OFF_23: u32 = 0x23;

/// Sentinel: query fail return; also the release stack arg
/// at both AWS call sites (nonzero, so release always
/// takes the full rollback — preserved, see query/scan).
pub const SENTINEL_FAIL: u32 = 0x03FFFFF1;
/// Sentinel: scan result taking query's copy-peer path.
pub const SENTINEL_COPY_PEER: u32 = 0x03FFFFF9;

/// RHO RX queue word address (unaligned).
pub const RHO_QUEUE_WORD: u32 = 0x14241415;
/// RHO flag byte at 0x14241419 (role unknown).
pub const RHO_FLAG_19: u32 = 0x14241419;
/// RHO flag byte at 0x1424141A (role unknown).
pub const RHO_FLAG_1A: u32 = 0x1424141A;
/// RHO slot buffer pointer cell.
pub const RHO_SLOT: u32 = 0x1424141C;
/// RHO requeue list-head cell; head is [cell] + 0x20.
pub const RHO_LIST_HEAD_CELL: u32 = 0x142416FC;
/// RX node flag byte offset (bit 0 is the drain-clear bit).
pub const NODE_FLAG_OFF: u32 = 0x12;
/// RX node type byte offset (inline drain dispatch).
pub const NODE_TYPE_OFF: u32 = 0x13;

/// `rho_state_dispatch` object pointer cell.
pub const RHO_DISPATCH_OBJ_CELL: u32 = 0x14242DCC;
/// Dispatch object side-byte offset (states 3/4).
pub const DISPATCH_OBJ_SIDE_BYTE_OFF: u32 = 591;
/// Dispatch object lookup-table offset.
pub const DISPATCH_OBJ_TABLE_OFF: u32 = 0x334;

/// The AWS global's cluster-proven prefix. Bytes 0..8 are
/// never touched in this cluster; they are padding here,
/// not a claim about the wider layout.
#[repr(C)]
pub struct AwsMceState {
    pub _untouched_0_8: [u8; 8],
    /// +8 link-up code (see module table).
    pub link_up_code: u8,
    /// +9 scan latch (see module table).
    pub scan_latch: u8,
    /// +0xA 6-byte peer field (inferred BD_ADDR shape).
    pub peer_field: [u8; 6],
}

/// AWS link-up / role values proven at the update and
/// query sites. Other values occur (update stores any arg
/// whose lookup succeeds); the enum names only the values
/// with a proven distinct behaviour, it is not a closed
/// model of the byte.
#[derive(Clone, Copy, PartialEq, Eq)]
#[repr(u8)]
pub enum AwsLinkUpCode {
    /// 0x34: update also sets the +0x10 byte via 0x082954B4.
    Code34 = 0x34,
    /// 0x38: update also sets the +0x10 byte via 0x082954B4.
    Code38 = 0x38,
    /// 0x40: the value query's gate requires; release's
    /// full-drain handle; L2CAP applier 0x0827CA40's role.
    Role40 = 0x40,
}

/// `rho_state_dispatch` states 0..4 (proven value set;
/// a byte above 4 takes the assert path).
#[derive(Clone, Copy, PartialEq, Eq)]
#[repr(u8)]
pub enum RhoDispatchState {
    State0 = 0,
    State1 = 1,
    State2 = 2,
    State3 = 3,
    State4 = 4,
}
