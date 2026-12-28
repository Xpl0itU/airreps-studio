#![no_std]
fn step(v: u32) -> Option<u32> {
    let x = Some(v).map(|t| t.wrapping_add(1))?;
    let y = Some(x).and_then(|t| if t > 2 { Some(t * 3) } else { None })?;
    Some(y).filter(|t| t & 1 == 1).or(Some(7))
}
#[no_mangle]
pub extern "C" fn probe_option_combinators(v: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    step(v).unwrap_or(0)
}
