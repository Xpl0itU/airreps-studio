"""Loader for the extracted AB157x DSP0 firmware segment.

The DSP0 image is FOTA mover segment 0 of the unpacked AB157x image
(flash destination 0x14000, length 0xA8000). Extract it with
``tools/extract_dsp.py``. Evidence for the identification is in
``docs/dsp-firmware-map.md``.

What the loader parses (evidence-backed only):
* word0 of the image (0x00000006 in every corpus image) - role unknown,
  recorded verbatim.
* the Xtensa vector/header area at 0x00-0x47: byte-identical 32-byte
  preamble across S865/S705/S605.
* the header address table at 0x48+: a count-like word (0x15 = 21 in the
  corpus) followed by words that include DSP-space addresses
  (0x045xxxxx / 0x046xxxxx clusters) and a run of region-descriptor pairs
  stepping by 0x20000000 starting at 0x68. The exact semantics of this
  table are NOT proven; the loader exposes the raw words and the values
  that fall into the documented DSP clusters, and labels the rest raw.

What the loader deliberately does not do: invent section boundaries.
Until the header format is proven (e.g. by tracing the MCU-side loader in
the CM4 image), the image is treated as one opaque load blob whose load
addresses are the observed header values.
"""

import hashlib
import struct

from . import memory_map

HEADER_TABLE_OFFSET = 0x48
DSP_ADDR_LO = 0x04000000
DSP_ADDR_HI = 0x05000000


class DspImage:
    def __init__(self, data: bytes, source: str = "<bytes>"):
        if len(data) != memory_map.IMAGE_LENGTH:
            raise ValueError(
                f"DSP0 candidate image must be {memory_map.IMAGE_LENGTH:#x} bytes "
                f"(mover segment 0), got {len(data):#x}"
            )
        self.data = data
        self.source = source
        self.sha256 = hashlib.sha256(data).hexdigest()
        self.word0 = struct.unpack_from("<I", data, 0)[0]
        self.preamble32 = data[:32]
        words = struct.unpack_from("<8I", data, HEADER_TABLE_OFFSET)
        self.header_count_word = words[0]
        self.header_words = words[1:]
        # Values in the header table that fall into the observed DSP
        # address clusters (see memory_map).
        self.header_dsp_addresses = [
            w for w in self.header_words if DSP_ADDR_LO <= w < DSP_ADDR_HI
        ]

    def strings(self, min_len: int = 4):
        """Yield (offset, text) for printable ASCII runs - analysis aid."""
        out, cur, start = [], bytearray(), 0
        for i, b in enumerate(self.data):
            if 32 <= b < 127:
                if not cur:
                    start = i
                cur.append(b)
            else:
                if len(cur) >= min_len:
                    out.append((start, cur.decode("ascii")))
                cur = bytearray()
        if len(cur) >= min_len:
            out.append((start, cur.decode("ascii")))
        return out

    def summary(self) -> dict:
        return {
            "source": self.source,
            "length": len(self.data),
            "sha256": self.sha256,
            "word0": self.word0,
            "header_count_word": self.header_count_word,
            "header_dsp_addresses": [hex(a) for a in self.header_dsp_addresses],
            "flash_dst": memory_map.FLASH_IMAGE_DST,
        }


def load_dsp_image(path: str) -> DspImage:
    with open(path, "rb") as f:
        return DspImage(f.read(), source=path)
