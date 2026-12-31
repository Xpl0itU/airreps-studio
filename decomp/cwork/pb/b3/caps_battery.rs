//! Host battery driver for the PA-10 caps module: dumps
//! `evaluate()` output for every combination of the defined
//! flag bits so an independent reference (check_caps.py) can
//! compare byte-for-byte. Not firmware code; built with a
//! host rustc only (see NOTES-B3 for the command).

#[path = "../../../src/rust/aacp_caps.rs"]
mod aacp_caps;

use aacp_caps::*;

fn main() {
    // Exhaustive over the defined bits: bits 0..=2.
    for flags in 0..8u32 {
        let mut buf = [0u8; 92];
        let n = evaluate(flags, &mut buf);
        let mut hex = String::new();
        for b in buf.iter().take(n) {
            hex.push_str(&format!("{:02X}", b));
        }
        println!("flags={} count={} len={} hex={}", flags, advertised_count(flags), n, hex);
    }
    // Buffer-truncation behaviour: a 4-byte buffer takes the
    // first two included pairs, nothing more.
    let mut small = [0u8; 4];
    let n = evaluate(FLAGS_DEFAULT, &mut small);
    let mut hex = String::new();
    for b in small.iter().take(n) {
        hex.push_str(&format!("{:02X}", b));
    }
    println!("trunc len={} hex={}", n, hex);
    // Null-capacity equivalent on the slice API: empty out.
    let mut none: [u8; 0] = [];
    println!("empty len={}", evaluate(FLAGS_DEFAULT, &mut none));
}
