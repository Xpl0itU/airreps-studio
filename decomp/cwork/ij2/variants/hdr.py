import sys
def hdr(addr, extra=""):
    A=addr[2:].upper()
    return f"""/*
 * app_fn_{A} -- S865 stock function at {addr}.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.{extra}
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

"""
