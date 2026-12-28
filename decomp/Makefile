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

# Task IR: set-wide build check for the Rust ports.
# Every src/rust/*.rs is a standalone no_std crate root;
# each must compile to an object for the CM4 target
# under the pilot's recorded rustc configuration.
# Scratch objects only — nothing here enters the
# segment build (pilot scope limit, RESULTS-IR §2).
RUSTC ?= $(firstword $(wildcard ../../.cargo/bin/rustc) rustc)
.PHONY: rust
rust:
	@mkdir -p build/rust-check
	@for f in src/rust/*.rs; do \
	  echo "== rust $$f =="; \
	  $(RUSTC) --edition 2021 --crate-type lib \
	    --target thumbv7em-none-eabi \
	    -C opt-level=s -C target-cpu=cortex-m4 \
	    -C codegen-units=1 -C panic=abort \
	    -C overflow-checks=off -C debuginfo=0 \
	    --emit obj -o build/rust-check/$$(basename $$f .rs).o \
	    $$f || exit 1; \
	done
	@echo "rust: all ports compile"
