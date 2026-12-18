# decomp/ — thin wrapper over the proven build path (structure-plan.md §3).
# The link map is ledger-generated inside tools/build_segment.py; this
# Makefile only names the invocations, it does not re-implement them.
# Run from decomp/:  make segment-865 | custom | harness | verify
PY  ?= $(firstword $(wildcard ../../decomp-tools/venv/bin/python) python3)
GCC ?= $(firstword $(wildcard ../../decomp-tools/arm-gnu-toolchain-13.2*/bin/arm-none-eabi-gcc))

.PHONY: segment-865 segment-705 segment-605 custom harness verify
segment-865:
	$(PY) tools/build_segment.py --model 865 --baseline custom
segment-705:
	$(PY) tools/build_segment.py --model 705 --baseline custom
segment-605:
	$(PY) tools/build_segment.py --model 605 --baseline custom

custom:
	$(PY) ../scripts/build_custom_firmware.py --model all

harness: segment-865 segment-705 segment-605
	@for m in 865 705 605; do \
	  echo "== harness $$m =="; \
	  $(PY) ../scripts/magicpairing/unicorn_harness.py --model $$m \
	    --module build/segment/$$m-custom/module.bin \
	    --elf build/segment/$$m-custom/mp-module/module.elf \
	    --expect-deletekeys fixed --expect-f5 fixed \
	    --anydevice --case-sounds --swipe-volume-memory \
	    || exit 1; \
	done

verify: segment-865 segment-705 segment-605 harness
