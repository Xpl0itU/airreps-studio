//! ASSUMPTION TRACK — port of emulator/xtensaAssumptions.ts.
//!
//! Everything here is an ASSUMPTION — not evidence. The switch is
//! OFF by default; with it off the core is bit-identical to the
//! verified core. Assumption-track runs must never be cited as
//! audit evidence or as support for any D-claim. Register:
//! dsp-emu/docs/assumption-track.md.

/// Candidate semantics for the Airoha TIE density-group sub-opcodes
/// r=8 / r=9 (Task BG: unary halfword-domain register operations).
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum DensExtension {
    Sext16,
    Zext16,
    Clamps16,
    Clampu16,
}

impl DensExtension {
    pub fn parse(s: &str) -> Option<Self> {
        match s {
            "sext16" => Some(Self::Sext16),
            "zext16" => Some(Self::Zext16),
            "clamps16" => Some(Self::Clamps16),
            "clampu16" => Some(Self::Clampu16),
            _ => None,
        }
    }
    pub fn name(self) -> &'static str {
        match self {
            Self::Sext16 => "sext16",
            Self::Zext16 => "zext16",
            Self::Clamps16 => "clamps16",
            Self::Clampu16 => "clampu16",
        }
    }
}

/// Candidate formulas for the stock FP Newton-step instruction
/// maddn.s (FP RRR row, op1=0xA, op2=6). Default "plus" (xspe).
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum MaddnFormula {
    Plus,
    Residual,
    Negsum,
    Diff,
    Nop,
}

impl MaddnFormula {
    pub fn parse(s: &str) -> Option<Self> {
        match s {
            "plus" => Some(Self::Plus),
            "residual" => Some(Self::Residual),
            "negsum" => Some(Self::Negsum),
            "diff" => Some(Self::Diff),
            "nop" => Some(Self::Nop),
            _ => None,
        }
    }
    pub fn name(self) -> &'static str {
        match self {
            Self::Plus => "plus",
            Self::Residual => "residual",
            Self::Negsum => "negsum",
            Self::Diff => "diff",
            Self::Nop => "nop",
        }
    }
}

#[derive(Clone, Copy, PartialEq, Debug)]
pub struct Assumptions {
    /// Density sub-opcode r=8 semantics. Default "sext16" (tilt).
    pub dens_r8: DensExtension,
    /// Density sub-opcode r=9 semantics. Default "zext16" (tilt).
    pub dens_r9: DensExtension,
    /// maddn.s formula. Default "plus" (xspe, per Task DI).
    pub maddn_s: MaddnFormula,
    /// divn.s as a no-op (QEMU sequence model). Default true.
    pub divn_s: bool,
    /// MAC16-space TIE family as LDINC-role op (A4). Default true.
    pub mac_tie_ldinc: bool,
    /// FE82/FE86 vendor unary-op family as identity (A5). Default true.
    pub fe_vendor: bool,
    /// Trace-hook word 0x0B74A0 as a no-op (A6). Default true.
    pub trace_hook: bool,
}

impl Default for Assumptions {
    fn default() -> Self {
        Assumptions {
            dens_r8: DensExtension::Sext16,
            dens_r9: DensExtension::Zext16,
            maddn_s: MaddnFormula::Plus,
            divn_s: true,
            mac_tie_ldinc: true,
            fe_vendor: true,
            trace_hook: true,
        }
    }
}

/// A7 candidate semantics for the FE82/FE86 vendor unary-op family
/// (Task IK hypothesis search). Each variant is an ASSUMPTION,
/// implemented behind a default-off override independent of A5:
/// with no override set, the FE word keeps A5's identity reading
/// (or faults, with the track off). One implementation per
/// candidate, as written; the pre-stated falsification gates and
/// verdicts are in decomp/cwork/RESULTS-IK.md. Register indices
/// are modulo 16 (the logical register file). Assumption-track
/// only: never evidence, never a D-claim.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum FeSemantics {
    /// A7a: a_s := a_{s-1} — the store pointer tracks the streaming
    /// load pointer (at the kernel site a_{s-1} is a5).
    TrackLoad,
    /// A7b: a_s := a_{s-1} + 4 — the second word of the streamed pair.
    TrackLoadPlus4,
    /// A7c: a_s := a_{s-3} + (63 - LCOUNT) * 4 — a port pointer
    /// (at the kernel site a_{s-3} is a3) swept by loop state.
    PortSweep,
    /// A7d: a_s := 0x04563020 + (s << 8) — a fixed window inside
    /// the proven full-adapt work buffer, keyed by the encoded
    /// operand field s. Same address every execution.
    WorkWindow,
    /// A7e: a_s := mem32[a_{s-4} + (a_s << 2)] — a table load
    /// indexed by the operand (at the kernel site a_{s-4} is a2,
    /// the ANC header struct base).
    TableLoad,
}

impl FeSemantics {
    pub fn parse(s: &str) -> Option<Self> {
        match s {
            "a7a" => Some(Self::TrackLoad),
            "a7b" => Some(Self::TrackLoadPlus4),
            "a7c" => Some(Self::PortSweep),
            "a7d" => Some(Self::WorkWindow),
            "a7e" => Some(Self::TableLoad),
            _ => None,
        }
    }
    pub fn name(self) -> &'static str {
        match self {
            Self::TrackLoad => "a7a",
            Self::TrackLoadPlus4 => "a7b",
            Self::PortSweep => "a7c",
            Self::WorkWindow => "a7d",
            Self::TableLoad => "a7e",
        }
    }
}

/// Apply an assumed density-extension semantics to a register value.
/// Mirrors xtensaDensExtend in the TS module exactly.
pub fn dens_extend(kind: DensExtension, v: u32) -> u32 {
    match kind {
        DensExtension::Sext16 => {
            let lo = v & 0xffff;
            if lo & 0x8000 != 0 {
                lo | 0xffff0000
            } else {
                lo
            }
        }
        DensExtension::Zext16 => v & 0xffff,
        DensExtension::Clamps16 => {
            let s = v as i32;
            s.clamp(-32768, 32767) as u32
        }
        DensExtension::Clampu16 => {
            let s = v as i32;
            s.clamp(0, 65535) as u32
        }
    }
}

/// Evaluate an assumed maddn.s formula on float32 operands.
/// The TS module computes in JS f64 on the f32 values; callers here
/// pass the f64 widenings of the f32 registers, exactly as in TS.
pub fn maddn_value(formula: MaddnFormula, fr: f64, fs: f64, ft: f64) -> f64 {
    match formula {
        MaddnFormula::Plus => fr + fs * ft,
        MaddnFormula::Residual => fr - fs * ft,
        MaddnFormula::Negsum => -(fr + fs * ft),
        MaddnFormula::Diff => fs * ft - fr,
        MaddnFormula::Nop => fr,
    }
}
