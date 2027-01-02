// PR-P1-W11 build glue: PB-B3's C-ABI query entry
// (mp_pb_caps_advertised, magicpairing.rs in pb-tranche1)
// over the unmodified PB aacp_caps module, so the module
// can be linked standalone at its own cave in the v10 line
// (whose MagicPairing module is the C-source build).
#![no_std]
#[path = "/home/hatch/workspace/airreps/oz-wt/decomp/src/rust/aacp_caps.rs"]
mod aacp_caps;

#[panic_handler]
fn panic(_info: &core::panic::PanicInfo) -> ! { loop {} }

/// AACP advertised-set query (PB-B3 entry, verbatim body):
/// writes the evaluated (id, value) byte pairs for `flags`
/// into `out` (capacity `out_cap`), returns bytes written.
/// With aacp_caps::FLAGS_DEFAULT the output is the stock
/// advertised set exactly.
#[no_mangle]
pub extern "C" fn mp_pb_caps_advertised(flags: u32, out: *mut u8, out_cap: u16) -> u16 {
    if out.is_null() {
        return 0;
    }
    // SAFETY: `out` is non-null (checked above) and
    // `out_cap` is the caller's declared extent for it.
    // The slice is formed once, used only inside
    // `aacp_caps::evaluate`, and never retained; no other
    // reference to the buffer exists here, so no aliasing
    // arises (same contract as the PB entry).
    let buf = unsafe { core::slice::from_raw_parts_mut(out, out_cap as usize) };
    aacp_caps::evaluate(flags, buf) as u16
}
