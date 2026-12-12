"""DSP0 address map for the AB157x (AB1571AM) - hypothesis level, evidence-tagged.

Evidence levels:
  EVIDENCED  - bytes/strings in the extracted firmware directly support it.
  INFERRED   - consistent with all evidence and with the Airoha AB157x
               architecture as documented in the firmware strings, but the
               exact bounds are not proven from the image alone.
  UNKNOWN    - known to exist, no usable data yet.

Nothing here is a register-level map: Airoha does not publish the HiFi Mini
DSP0 memory map for AB157x, and the image alone does not prove MMIO bounds.
"""

from dataclasses import dataclass


@dataclass(frozen=True)
class Region:
    name: str
    base: int
    size: int
    evidence: str
    note: str


# Addresses actually observed in the segment-0 header table (unpacked
# offsets 0x50-0x67 of the S865/S705/S605 images): 0x04540FF0, 0x04680000,
# 0x04691E70, 0x04691F60, 0x04691EF4. These sit in two clusters, which map
# naturally onto the classic Xtensa DSP split of a data/sysram cluster and
# an instruction-RAM cluster. Bounds below are rounded hypotheses around
# the observed values, NOT proven limits.
REGIONS = [
    Region(
        name="DSP_SYSRAM_DATA (cluster A)",
        base=0x04500000, size=0x00100000,
        evidence="INFERRED",
        note="Observed pointer 0x04540FF0 in the image header table; "
             "MCU strings reference 'noncached_sysram_dsp', i.e. a shared "
             "MCU<->DSP sysram window lives in this area.",
    ),
    Region(
        name="DSP_IRAM_DRAM (cluster B)",
        base=0x04600000, size=0x00100000,
        evidence="INFERRED",
        note="Observed values 0x04680000, 0x04691E70, 0x04691F60, 0x04691EF4 "
             "in the image header table - plausibly section load addresses "
             "inside DSP instruction/data RAM.",
    ),
    Region(
        name="DSP_MMIO",
        base=0x00000000, size=0,
        evidence="UNKNOWN",
        note="Audio codec, ANC analogue front-end, CCNI mailbox and timer "
             "MMIO for DSP0 are not identified. The MCU reaches the DSP via "
             "CCNI (MCU string: 'mcu send ccni to dsp fail', 'ccni_dsp0'); "
             "the DSP-side addresses are undocumented in the image.",
    ),
]

FLASH_IMAGE_DST = 0x14000   # FOTA mover[0] destination: where the image sits in flash
IMAGE_LENGTH = 0xA8000      # mover[0] length, constant across the AB157x corpus


def region_for(addr: int):
    for r in REGIONS:
        if r.size and r.base <= addr < r.base + r.size:
            return r
    return None
