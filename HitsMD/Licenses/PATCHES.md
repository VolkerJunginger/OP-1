Local changes from prototype 0.1.0:
- vendor/openxy/opxy/q31.hpp: original OP-1 split multiply, portable arithmetic shift,
  no BF70x wide-product asm.
- vendor/mnmd/engine.cpp: cached normalized controls, per-block pitch pointer
  in place of fixed middle-C table.
- vendor/mnmd/trx_cb.hpp: removed name of unused argument (warning-clean).
- src: direct handle map, cache, exact gain, fade/level branch, pitch, choke.
- opus: native adaptation, manifest, local build script.
Upstream license notices and source provenance are preserved.


0.1.2 audit and target build:
- BF524 target ABI: use opxy::u32 for the pitch pointer, rather than unsigned.
- Q31: exact dual-accumulator multiply in seven instructions on Blackfin,
  host arithmetic model and portable split-product diagnostic fallback.
- C++17: placement-new begins selected trivial union member lifetime.
- Core: publish a handle only after initialization; retire before overwrite;
  zero-gain fast path preserves generator state and fade progression.
- Native: cache raw pad words, decode only changes; one note snapshot;
  pending guard around init/retrigger; write only changed kit words.
- Manifest: T1 drum modal / nofn; direct page-key note routing fallback.
- Tests: split/MAC equivalence, complete audio regression, native callback and
  cache regression, sanitizer and package checks.
- Build: stage and decode before replacing prior successfully built output.

## Local Mac handoff (2026-12-19)

- Apple Clang 21 diagnoses GCC's legacy destructor trait as deprecated.
  Select Clang's equivalent `__is_trivially_destructible` only for Clang;
  the GCC/Blackfin source path remains unchanged. Frozen audio regression
  `be612876e3267053` passes across all three arithmetic paths.
- Build adapter accepts a new output path and a separate GCC C++ frontend
  (`HITSMD_BFIN_CXX` or sibling `-cxx` directory). The shared existing
  OPUS C compiler, assembler and official packer remain unchanged.
- Local project host suite runs original optimized and ASan/UBSan tests.
- Use a scalar optional compiler flag rather than an empty array under
  `set -u` for macOS's Bash 3.2. No DSP or target flags changed.

## 0.1.4

- Added native fused output sink and per-slot prepared pitch and FX; legacy Q31 sink retained for comparison.
- TRX-CB: move factor two to the small reference level if the intermediate would overflow; preserve old exact rounding otherwise.
- Native adapter: pair forwarded/intercepted keyboard ownership, duplicate Hold with modifier changes, failed companion selection, explicit RGB black fallback.
- Hold a bounded per-slot/per-handle reservation around publication; injected nested trigger test for a full pool. Same-handle overlap is refused.
- New deterministic stress regression, including positive TRX-CB gain at high ENH/low TONE.

## 0.1.6
- q31.hpp: compile-time exact shifts / four-instruction zero-low-word BF524 products.
- trx_b2.hpp: exact settled swell and clamp-before-gain optimization.
- Native adapter: fixed pool with bounded L1 preference; HITS-derived pixel logo, note/choke/SRR, colour palette and mini-keyboard.

## 0.1.9
- Restore complete 0.1.7 machine/vendor DSP, native PCM path and build flags; remove unused 0.1.8 approximation and sine lease.
- Atomic bounded voice and record publication, page push release ownership, slot-scoped stem/sidechain, malformed-record regression.
- Use OPUS_COLOR_DIM for unselected white keyboard surfaces.

1.1.7 test
- vendor/mnmd/trx_cy.hpp uses the private voice output as body scratch,
  folds the final clamp into the top mix, factors the high-pass difference
  and updates only changed coefficient groups. No change to precision,
  partials, envelope thresholds or sample rate. tests/cymbal.cpp checks
  the full Q31 output against a hash captured with 1.1.6.

1.1.8 test
- TRX-CY reuses each adjacent sum or difference in the next sample of
  the two low-pass stages and the high-pass stage. The coefficient
  multiplies, rounding, input history and 248-byte state are unchanged.
- BF524 GCC 13.3.0 -O2 assembly has 59 instruction bundles per pair in
  each loop (previously 62 high-pass and 61 low-pass). This is a static
  count, not measured CPU. Host checks covered 98,304 blocks against
  1.1.7, including the filter states, with both BF524 arithmetic models.

1.1.10 test
- Reference 1.1.9 at 9faed0fe. TRX-CH/OH/CY, EFM-HH/CY and PI-RC/CC/HH
  use the existing bounded Blackfin Q31 product for filter coefficients
  and gains. The fractional high product replaces the explicit doubling.
  The two signed high words must never both be -32768. The host MAC
  model asserts that precondition. Do not extend this to arbitrary signals.
- TRX-CY folds the final clamp into the body filter when its top is inactive.
  The three active biquad loops each go from 59 to 53 BF524 instruction
  bundles per sample pair. This is not a hardware CPU measurement.
- PI-MT reuses private plan storage and shares the identical decay conversion
  for modes 0..2. The compiler's local plan stack estimate is 80 vs 228 B.
- tests/metal.cpp freezes 18,874,368 Q31 samples from the 1.1.9 source
  across the nine machines. All 33 models passed the original golden test.
  Image plus zero fill 118436 vs 119304 B, unchanged pool. Hardware pending.
