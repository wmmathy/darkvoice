# Validation record — 2026-10-21

## Current cloud instance

| Check | Result | Evidence / limits |
| --- | --- | --- |
| Linux GCC 14 Debug products | Passed | Vocal VST3, Master VST3 and Studio Standalone built with JUCE 8.0.6 |
| Product CTest | Passed, 7/7 suites | Five preserved core suites, engine regression, JUCE state/audio integration |
| Engine signals | Passed, 111 checks | Required four rates; HP attenuation, saturation/compression effect, smoothing, partition equivalence, stereo isolation, invalid snapshots, bypass and sanitization |
| Release core/engine | Passed, 6/6 suites | GCC14 -O3/NDEBUG, warnings as errors |
| ASan/UBSan core/engine | Passed, 6/6 suites | Leak detection and halt-on-error; no findings |
| Real editor smoke | Passed | Seven controls, slider/bypass attachments, rendered PNG; virtual X display |
| Standalone window startup | Passed | Real executable displayed; screenshot inspected; own processes stopped |
| clang-format 19.1.7 | Passed | All tracked project C++ headers/sources |
| cppcheck 2.17.1 exhaustive | Passed | Engine source and two core headers; no suppressions; not all JUCE code |
| Credential/dependency checker | Passed | 35 tracked text files; planted-file rejection test; pinned FetchContent check |
| Cloud setup repeat | Passed | Signed APT metadata, local prefix; existing dependencies reused |
| Specification preservation | Passed at intake | Byte-for-byte comparison; no specification edits |

Processor tests now initialize the JUCE message runtime; CTest explicitly fails
JUCE assertion/leak messages. The editor smoke exposed non-ASCII literals passed
to an ASCII JUCE String constructor; fixed and rerun without assertions. Screenshot
artifacts are /tmp/darkvoice-ui.png and /tmp/darkvoice-standalone.png (not tracked).
The standalone defaults to muted audio input to avoid feedback. No physical
microphone, audible monitoring, audio device or listening test was performed.

Allocation probes cover ordinary C++ new/new[] only, not aligned allocations,
direct malloc, locks or deadlines. No measured CPU budget, hard real-time guarantee,
perceptual quality or complete engine certification follows from these results.
Starter compression is unlinked per-channel and saturation is not oversampled.

## GitHub observations

Earlier core CI ran successfully on Linux/macOS at 5f10c33. At 1d1e16e, core macOS
Debug/Release, Linux Debug and sanitizer jobs passed; Linux Release and both
product jobs failed. Local GCC Release failure was reproduced and corrected by
keeping the test allocator uninlined, without suppressing warnings. Product CI
failures are not yet fully diagnosed; remote job logs require a currently blocked
GitHub log-download hostname. Saved a domain addition to the environment draft.
New product builds emit error annotations and preserve underlying build exit
status, improving API-readable failure evidence.

At 5a11233, all five remote core configurations (Linux/macOS Debug/Release plus
Linux ASan/UBSan) passed. macOS product build failed with an API-readable compiler
annotation: floating-point std::from_chars is deleted in that Apple libc++ version.
Replaced it with classic-locale full-token stream parsing. A new locale roundtrip
regression then exposed JUCE's locale-dependent XML numeric serialization; fixed by
canonical serialization and validated numeric normalization before state replacement.
All seven local suites pass again, including that regression. The rerun results below supersede that failure; they do not establish DAW host testing. The older Linux product job at 5a11233 was superseded by the corrected source revision.

At 796a409, source-quality CI and all five core configurations passed. The macOS
product job passed native AU/VST3/Standalone builds, all processor/DSP suites and
both auval invocations (Vocal Dvvc/Dkvc and Master Dvms/Dkvc). Job
119365682023 in run 39641368426 confirms each step succeeded. This validates the
macOS development targets, not actual GarageBand/Logic sessions or signing.
Linux product job 119365682224 also passed: native Vocal/Master VST3 and Studio
Standalone Release builds, seven CTest suites, real GUI attachment smoke under
Xvfb and retained test evidence. Build-and-tests run 39641368426 and source-quality
run 39641368435 both completed successfully at code revision 796a409.

Some duplicate push/PR runs were cancelled by the configured concurrency policy;
cancelled is not passed. No merge, release publication or fresh cloud snapshot
restoration was verified.

## Unrun product qualification

Explicit Apple Silicon/Intel architecture coverage; VST3 validator;
GarageBand/Logic/REAPER/Cubase; microphone/recording;
DAW automation/session restoration; measured latency/CPU/glitches; listening and
all future pitch/harmony/AI/mix/master/export acceptance remain outstanding.

## Exploratory cloud timing (not a real-time guarantee)

GCC14 -O3, stereo 256-frame blocks, 5,000 blocks/rate (1.28M frames), copied
synthetic input, HP80Hz/drive0.4/ratio3, one processing thread:

| Rate | Elapsed | Audio-duration ratio | Maximum observed block |
| --- | --- | --- | --- |
| 44.1kHz | 0.259s | 0.89% | 1.114ms |
| 48kHz | 0.254s | 0.95% | 0.458ms |
| 88.2kHz | 0.302s | 2.08% | 2.232ms |
| 96kHz | 0.263s | 1.98% | 3.363ms |

Average ratio includes buffer copying and clock overhead. Cloud scheduling can
produce outliers: the observed 96kHz maximum exceeds its 2.667ms buffer period.
This is a throughput observation, not deadline qualification or a physical-device
glitch test. Reproduce with retained /tmp/darkvoice-benchmark.cpp and binary in
this instance; a portable hardware benchmark harness remains future work.


## M2 continuation — local validation

- Linux Debug Vocal/Master VST3 and Studio Standalone builds passed.
- 10/10 CTest suites passed: legacy core5, engine339 checks, effects618 checks,
  pitch168 checks, presets639 checks, plus processor/state integration.
- Release core8/8 and ASan/UBSan core8/8 passed; no findings.
- GUI smoke: all20 control attachments, real factory-preset rendering, bypass
  preservation and XDG default storage passed; standalone window startup and
  screenshot inspected. No physical audio device/listening/DAW test was run.
- Full-token legacy/v2 project-state validation, stable old AU version hints1/new2,
  locale-independent persistence and legacy parameter defaults are tested.
- Presets: malformed/deep/duplicate/trailing/oversized/overflow JSON, finite/range/
  name/identifier checks, symlink rejection, concurrent exclusive exports,
  import UUID regeneration, favorites/rename/migration/preservation all pass.
- Formatter19.1.7 and exhaustive cppcheck2.17.1 passed all8 scoped DSP/header files;
  limited credential/dependency scans and planted-fixture self-test passed.

New reverb is a damped Schroeder design, not separate plate/room/hall algorithms.
Delay changes can alter pitch naturally. Channels remain independent. Preset file
I/O is bounded and off the audio thread but synchronous on the message thread.
No-overwrite commits use same-volume hard links and fail safely where unsupported.
Path checks reject symlinks; this is not a sandbox against adversarial same-user
parent-directory replacement races. Pitch analysis is bounded worker-only YIN,
not live correction; octave errors/real-vocal accuracy remain unqualified.
No callback allocation, hard deadline or listening certification follows from
ordinary new/new[] probes and synthetic signals. New native CI/auval is pending.


## Dry pitch telemetry continuation

- Local products rebuild and 11/11 CTest suites pass. analysis.worker has14 checks
  covering actual F0, untouched input, ring overrun recovery, rate/lifecycle changes,
  stereo downmix and ordinary per-producer-thread allocation checks.
- The processor test detects a quiet dry A2 even when input/output gains attenuate
  rendered audio below the detector gate, proving the tap precedes DSP.
- Real GUI timer feedback shows A2 from generated input; all20 controls and actual
  preset audio still pass the display smoke. The harness pumps real timers because
  it has no native event loop. Standalone startup/default writable storage pass.
- Focused ThreadSanitizer harness compiled JUCE core/audio-basics, PitchDetector and
  DryPitchAnalyzer with instrumentation, exercised concurrent producer/consumer and
  shutdown, and exited0 with no findings. Harness/source/logs remain under
  /tmp/darkvoice-thread-* in this instance. This is not full host qualification.
- Native CI at0a4e2e5 passed Linux products and Linux core/sanitizers, but macOS
  tests failed. Raw log host remains unavailable; test commands now emit
  API-readable failure annotations while preserving actual exit status. Diagnosis
  and final-revision native validation remain in progress.

## Neutral EQ portability fix

CI failure annotations at 98f1c8a isolated all four supported-rate failures to
the exact neutral-effects identity assertion on macOS. Zero-gain RBJ bands now
use identity coefficients directly, avoiding platform-dependent cancellation
rounding without relaxing the test. Linux products rebuild and 11/11 CTest suites
pass after this fix; native CI for the fix remains pending.


Final implementation validation at 716c599: GitHub Actions run 39656700867
passes all seven build/test jobs, including macOS Debug/Release core, Linux
Debug/Release core and sanitizers, both native product jobs, Linux GUI smoke,
and unsigned Vocal/Master auval. Source-quality run 39656701080 also passes.
Local post-fix results: products 11/11, Release core 8/8, ASan/UBSan core 8/8,
GUI/standalone display smoke pass. Documentation-only successors require their
own CI; this evidence identifies the tested implementation commit explicitly.
Actual GarageBand/other DAW sessions, microphone and listening remain unrun.


## Linked gate/expander (issue #12) — local validation

- Full Linux Debug products build (Vocal/Master VST3, Studio standalone) and
  current CTest run pass 12/12. Release and ASan/UBSan core suites pass 9/9.
- dynamics.gate passes 153 checks: four rates, mono/stereo, exact default identity,
  -60 dBFS -> -20 dB gain at threshold -40/ratio 2, linked stereo balance,
  reopening/release timing, neutral disable automation, partition invariance,
  invalid inputs/prepare/snapshots, nonfinite/subnormal samples and ordinary
  new/new[] allocation probes. Engine and actual plugin audio exercise the gate.
- v1/v2 project and preset migrations retain prior values and disable the gate;
  v3 roundtrips active controls. Old AU hints remain 1/2 and appended IDs use 3.
  Invalid state/preset values still reject before replacement.
- Xvfb smoke verifies all 23 real attachments, factory audio, bypass and dry-pitch
  feedback; selects/renders the gate tab. Standalone startup and default writable
  preset directory pass. Current snapshot: /tmp/darkvoice-gate-ui.png.
- Formatter19.1.7, exhaustive cppcheck2.17.1 on four scoped DSP/schema files,
  limited credential/dependency scans and scanner self-test pass.
- Initial host check used a stale pre-v3 test object; rebuilding its target and
  rerunning the full current suite passes. No assertions were disabled.
- Native CI/AU validation for this increment is pending. Earlier PR #11 results
  do not establish new native validation. No physical device/DAW/listening or hard
  real-time deadline qualification was performed. Expander has no lookahead or
  hysteresis and may attenuate initial transients; maximum attenuation is 80 dB.


Native gate validation at b1a7196: [Actions run 39661596101](https://github.com/wmmathy/darkvoice/actions/runs/39661596101)
passes all seven jobs: macOS and Linux Debug/Release core, Linux sanitizers,
and both full product builds/tests. Linux editor smoke and unsigned Vocal/Master
AU validations pass. Source-quality run 39661596167 also passes. Documentation
successors rerun CI; these results identify the tested implementation explicitly.
No DAW/microphone/listening, signing, notarization or public release was performed.


## Split-band de-esser — local-only validation (issue #14)

User paused GitHub Actions because credits are exhausted. No workflow was
dispatched/rerun. New commits use [skip ci]; native macOS/AU validation is unrun
for this increment. Earlier passing native evidence does not validate these changes.

- Linux Debug Vocal/Master VST3 and Studio standalone build. Product suites pass
  13/13, Release core 10/10, ASan/UBSan core 10/10.
- dynamics.deesser passes 209 checks across four rates and mono/stereo: neutral
  identity (including tiny normals), measured high-band reduction, low-band and
  mixed-tone preservation, stereo linking, threshold/frequency/depth effects,
  burst recovery, disable automation, buffer partitions, invalid blocks/snapshots
  preserving warmed history, hostile samples and ordinary allocation probes.
- Engine/plugin audio tests exercise actual high-band attenuation and bypass.
  State/presets v4 roundtrip, strict v1/v2/v3 migration and invalid-value rejection
  pass. Old AU hints remain stable; new three IDs use hint 4.
- Xvfb smoke verifies all 26 attachments, actual factory audio, bypass/dry-pitch
  feedback and the fifth de-esser tab; standalone startup and writable default
  preset storage pass. Snapshot /tmp/darkvoice-deesser-ui.png in this instance.
- Formatter19.1.7, exhaustive cppcheck2.17.1 on four DSP/schema files, limited
  credential/dependency scans and planted-fixture self-test pass.
- Dedicated read-only DSP QA found a tiny-normal neutral mismatch; lead corrected
  input/output handling and added explicit normal/subnormal regressions. Recheck
  found no blocker and requested stronger active-state migration fixtures; lead
  added all-three-field v2/v3 reset checks. Dedicated architecture agent produced
  PITCH_FORMANT_PLAN.md; no new backend or pitch/formant feature was implemented.

The one-pole split is not linear-phase or a classifier for sibilance. Maximum
reduction describes high-band gain, not the whole output. No new dependency,
physical-device/DAW/listening qualification, signing or public release was added.


## Chorus/stereo width — local-only validation (issue #16)

Stacked on unmerged draft de-esser PR #15. No workflow was dispatched/rerun;
commits use [skip ci]. Native macOS/AU, real device/DAW/listening, signing and
release qualification remain unrun for this increment.

- Linux Debug Vocal/Master VST3 and Studio standalone build; product suites pass
  14/14. Release and ASan/UBSan core suites pass11/11.
- effects.modulation passes182 checks at44.1/48/88.2/96kHz: fractional 15ms impulse
  timing, exact ramp delay oracle for rate/depth/mix/stereo phase, width algebra
  and mono sum, side-only/extreme peak behavior, mono no-op, tiny-normal neutrality,
  partition invariance, invalid warmed blocks/snapshots, allocation failure and
  ordinary callback allocation probes, disabled automation and finite samples.
- Engine/host tests exercise real chorus echoes, width fold-down, original dry
  stereo and bypass. State/presets v5 roundtrip and strict v1–v4 migrations pass,
  including resetting active new fields. Existing AU hints are stable; new hint5.
- Dedicated read-only QA caught a generic JSON double-versus-float minimum bug.
  Checked float-domain validation accepts decimal0.1/0.2 and rejects meaningful
  below/above-bound/overflow values. Regression fixtures pass without relaxing
  type, finite, count, duplicate-key or atomic-replacement validation.
- Initial product suite correctly failed on JUCE assertions caused by a new test
  using the wrong getMagnitude overload. The corrected channel/start/count query
  and full rerun pass; assertions and failure detection remain enabled.
- Xvfb smoke passes all30 attachments, factory audio, bypass/dry-pitch feedback
  and sixth chorus/width tab. Standalone startup and default writable preset
  directory pass. Snapshot /tmp/darkvoice-modulation-ui.png in this instance.
- Formatter19.1.7, exhaustive cppcheck2.17.1 on four scoped DSP/schema files and
  limited credential/dependency scans/self-test pass. No hard real-time deadline
  or aligned-allocation audit follows from ordinary new/new[] probes.

Width applies to the wet path, can raise peaks and is not a mastering limiter.
Chorus has no feedback and its delay is musical rather than host compensation.
A separate read-only agent pinned/inspected MIT Stretch/Linear and ran scoped
latency/allocation probes, recorded in PITCH_BACKEND_AUDIT.md. That backend remains
unintegrated and its quality/near-silence/aligned-bypass gates remain outstanding.

## Flanger integrated increment — 2026-10-22

- Full Release core12/12 and ASan/UBSan core12/12 pass locally. New Flanger suite
  has123checks: all four rates/layouts, exact neutral/tiny samples, measured4.5ms
  impulse centroids, signed geometric feedback echoes, LFO excursion/rate, decay,
  stereo equality, partitioned automation/reset, warmed rejection, hostile audio,
  allocation failure and ordinary callback allocation probes. No sanitizer findings.
- Linux Debug Vocal/Master VST3 and Studio Standalone build; product suites15/15
  pass, including actual flanger impulse audio and all v1–v5 state defaults when
  restoring over active flanger targets, v6 roundtrips and unchanged older AU hints.
  Preset v5 migration retains chorus while adding neutral flanger; v6 bank roundtrip
  and validation pass. Engine tests cover delayed wet and exact global dry mix.
- Initial expanded legacy-state test incorrectly truncated APVTS children by order.
  APVTS ordering is not a schema guarantee; ID-based filtering fixes the fixture
  without changing parser checks or migration assertions. Full product rerun passes.
- Display-backed smoke passes34 parameter attachments, seventh Flanger tab, actual
  factory audio, bypass and dry-pitch display; screenshot inspected at
  /tmp/darkvoice-flanger-ui.png. Xvfb uses local UNIX display with TCP disabled.
- Scoped exhaustive cppcheck2.17.1, formatter19.1.7 and limited credential/dependency
  scans apply. Native CI results pending; prior PR #19 native success is not reused
  as this increment's success. No actual DAW/microphone/listening validation.

## Integration review and runner maintenance — 2026-10-22

Independent read-only QA rebuilt DeEsser209/209, modulation182/182 and Flanger
123/123 under GCC14/O2/strict warnings in /tmp. No blocking source issue found in
PR15/17/21, old AU identities or migrations. Exact relevant parent sources match
bfc9b54 native/product-passing evidence. PR15 andPR17 were merged normally; this
does not qualify the unrelated experimental Sculptor failures.

Flanger native run39744937318 passed Linux core/sanitizer/product jobs; macOS
jobs had no steps and annotated “The job was not acquired by Runner of type
hosted even after multiple attempts”. Retry only the failed/cancelled jobs.
Upstream runner-images README confirms deprecated macos-14 and supported Arm64
macos-15. Both build and manual unsigned-artifact workflow labels updated, with
all checks retained. YAML validation and source review apply; native outcomes
for the new label remain pending. No release/artifact dispatch is performed.

## Flanger signed-neutral native correction — 2026-10-22

Supported-runner workflow39748010215 passed both macOS core configurations and
all Linux jobs. macOS product compilation passed; headless plugin.state_and_audio
failed its exact v5-to-v6 neutral-feedback migration assertion, so auval was not
executed. Check-run annotations identified the precise failing assertion; direct
artifact download was denied by destination policy, so annotations supplied the
diagnostic evidence. No failed gate is waived or softened.

A local std::fma(.001f,850.f,-.85f) probe demonstrates the nonzero residual possible
in JUCE's start-relative signed snapping; the new feedback range now uses symmetric
zero-centered conversions and zero-anchored snapping. Interval metadata retained,
other parameter ranges unchanged. Add exact neutral/normalisation/symmetry checks;
existing exact migration assertions remain. Local product suites15/15 pass after
this correction. New native result is pending; do not reuse earlier AU evidence.

Independent reviewer reproduced the old1.65309757e-08 residual under -O3/-mfma/
-ffp-contract=fast and checked all1701 legal signed-feedback grid values against
the custom conversion/snap: exact zero, odd symmetry, bounded roundtrip error0.
No blocking fix issue found. Native full product behavior still requires rerun.

## Automatic integration complete and next backend evidence — 2026-10-22

Flanger corrected source d1ba798 passes all7 jobs in39818430357, including macOS15
headless suites and both unsigned auval validations; source-quality39818430358
also passes. PR #21 merged normally at938aa83 with expected head verified, after
independent source/FMA review. Issue #20 closed; source branches/worktrees retained.
Together with de-esser/chorus PR15/17, eligible effects are now integrated in main.
No failing gate bypass, admin override, actual DAW/listening or release claim.

A lead-run pinned Rubber Band v4 pure-built-in probe passes target-period
correlation on six configurations of the three previously problematic inputs,
but independent FFT finds a preserved-envelope miss of24.17% on octave-down70Hz.
It is an unqualified candidate, not an integrated dependency. Source, license/API
notes, reported variable startup delays and reproducible developer probe are in
RUBBERBAND_AUDIT.md. PR #19 remains draft/blocked. Product/runtime source is
unchanged by this documentation/probe increment.

The repository developer probe was compiled independently with GCC14/O2 and
-Wall/-Wextra/-Wpedantic/-Werror, then linked to the pinned pure-built-in library
and executed across six cases. Independent read-only QA reproduced full-buffer
finiteness, periodicity and FFT peaks, verified pin/fingerprints and found no
blocking documentation/probe issue. The exact FFT reproduction command is also
retained in RUBBERBAND_AUDIT.md. This follow-up changes no production source,
headers, tests, CMake or workflows; redundant native CI is skipped for this
reviewed docs/probe commit. Product validation remains at source d1ba798, not a
claim that the alternative backend is qualified. Normal functional CI stays enabled.

## Vocal sample-peak limiter core — 2026-10-22

Standalone strict GCC Release and ASan/UBSan each passed184 limiter checks.
Full Release core CTest13/13 passed. clang-format19.1.7 and cppcheck2.17.1
warning/performance/portability analysis of the new module passed. Checks include
all supported rates/layouts, signed ceilings, linked ratios, analytic release,
instant lower ceilings, partition/reset/invalid-state preservation, finite extreme
inputs/tiny normals and prepare/set/process/reset allocation probes. This is a
sample-peak module outside products, not true-peak, listening or DAW qualification.
Native CI/push/PR/merge are blocked by expired/rejected GitHub authentication401;
no remote validation is claimed.
Full Debug ASan/UBSan core CTest13/13 subsequently passed with leak detection and
halt-on-error enabled; no sanitizer diagnostic reported.
## Factory catalogue expansion — 2026-10-22

Linux Debug product build and all15 CTest suites passed after expanding six
factory snapshots to fourteen. New product render fixture applies every preset
at44.1/48/88.2/96kHz, mono/stereo, variable73/257frame buffers, checking finite
non-silent output. Preset persistence suite checks all34field maps and unique
snapshots, favorites, schema migration, import/export and user-file preservation.
No listening or actual DAW qualification was performed. Native CI pending.
Factory catalogue native follow-up: run39835022228 passed all7jobs on exact
source929926d, including macOS15/Linux products and Linux sanitizers; source
quality39835021918 passed. Credentials worked again on retry. Actual DAW/listening
qualification remains unrun.

Limiter core product follow-up: Linux Debug products built and all16 CTest suites
passed on the core-only revision, including factory catalogue rendering. This does
not validate the subsequently implemented host routing/schema7 controls.

## Limiter host integration v7 — 2026-10-22

Linux Debug product build and16/16 suites passed, including v1..6 preset/state
migration, v7 nondefault limiter roundtrips, invalid Boolean rejection, all14
factory renders and final-output limiter actual audio. Engine regression5783checks
passed; Debug ASan/UBSan core13/13 passed. GUI smoke passed37controls/eighttabs,
all attachments/bypass/factory audio and dry-pitch feedback. Lead inspected the
900x780 screenshot: all8tabs and Limiter enable/ceiling/release visible. clang-format
and cppcheck of changed independent engine/schema/limiter passed. Native CI and
independent host QA pending. No actual DAW or listening qualification claimed.

Lead follow-up found Boolean input could round from fractional double to0/1 before
validation. JSON now checks the numeric Boolean domain before float conversion;
XML validates a double Boolean before existing float parsing. Added raw JSON
1e-50/1.00000001/0.99999999 and XML near-one regressions. Initial writer-based tiny
fixture serialized to valid0, so corrected fixtures emit raw literals. Targeted
preset/plugin suites2/2 now pass. Core/GUI unchanged; native updated source pending.

Independent review additionally demonstrated double underflow (`1e-500`) and
beyond-double near-one literals. Final implementation validates decimal Boolean
text exactly before numeric parsing, including JSON decoded property keys. Shared
helper has an internal1MiB bound and saturated exponent arithmetic; accepts exact
scientific0/1 equivalents while rejecting tiny/high-precision fractions. Independent
Decimal-oracle comparison4425cases passed. Updated raw JSON/XML rejection and
valid scientific-equivalent tests pass in targeted2/2 suites. Formatter/static
checks pass; new native source run pending. Earlier double-only fix was incomplete.

Native limiter final: core39840690725 and host39840737529 each passed all7jobs
on5f79aaa/82a3edd, with corresponding source-quality39840690694/39840737603 passed.
macOS26 ARM product builds, headless suites and both unsigned auval checks passed;
Linux products/GUI and core sanitizer checks passed. PR24/25 normally merged.
Actual GarageBand/Logic/listening remains unrun. Earlier macOS15 allocation failures
are runner failures, not a successful platform result or waived DSP assertion.

## Unsigned developer packaging — 2026-10-23

Lead and independent QA each passed12real-temporary-Git packaging fixtures.
Checks cover both runtime layouts, full pinned source/notice inclusion, checksums,
wrong/dirty/untracked dependency, stale/missing build provenance, missing products,
unsafe product/source symlinks and exclusive-output/partial-publication cleanup.
Fixtures contain labelled fake binaries, not runnable products. Verified current
project/JUCE pins have no gitlinks or archive attributes excluding tracked source.
Archive commands disable lazy-fetch networking; Python3.11+ is documented. Builder
architecture is identified as provenance, not universal/Intel qualification.
Actual manual workflow/native packaging remains pending; no artifact-exists claim.

Standalone review found Studio had no explicit JUCE microphone-permission metadata.
CMake now enables it only for the Standalone format with a local monitoring/analysis
purpose. Packaging checks actual generated macOS Info.plist for a nonempty usage
entry; fixture/negative tests now13/13 pass. Updated real native build required
before handing over artifacts; no microphone hardware/runtime grant is claimed.

Developer artifacts verified on exact sourcea2f45e7: manual39902701073 passed both
Linux/macOS26 jobs, including actual compiled-runtime packaging and the generated
Studio microphone Info.plist check. Normal CI39902703362 passed all7jobs; source
quality39902703358 passed (13packaging fixtures). Artifacts12480210082Linux and
12479651652macOS are present/unexpired (34,641,269/37,753,609bytes respectively); no public release.
Lead also rebuilt local Debug products16/16 and packaged real Linux binaries:
all4294tracked project/JUCE source files matched archive entries exactly, all5
runtime regular files matched original bytes, and all sidecar checksums passed.
Local Debug archive is development evidence, not the uploaded Release artifact.
Actual GarageBand/Logic/microphone hardware/listening qualification remains pending.

## Stereo delay integration — 2026-10-23

At the stereo-delay working revision, lead Linux Debug product build and all17
CTest suites pass (37.14sec), including fake-playhead actual echo timing and strict
v8/legacy state/preset regressions. Release core14/14 and ASan/UBSan core14/14 pass
(leak detection/halt enabled,33.82sec sanitizer suite). Core388checks cover all
four rates, mono/stereo, three modes,72tempo/division cases, fractional/3sec timing,
feedback decay, invalid calls, allocation, smoothing, partition/reset and extremes.
Engine5839checks and preset1000checks pass. Independent QA reproduced388core and
5839engine checks in strict optimized builds and approved source integration.

Generalized exact-small-integer lexer independently matched70,182Decimal-oracle
cases, preserving Boolean exactness and rejecting fractional/rounded enum tokens.
Real virtual-X GUI smoke passes45attached controls, nine tabs and preset audio;
/tmp/darkvoice-stereo-delay.png inspected. This is local automated evidence;
native CI is pending, and user explicitly defers actual host/microphone/listening
qualification until remaining feature implementation is complete.

## Existing effect fractional-wrap regression — 2026-10-23

Lead reproduced baseline ASan heap-buffer-overflow through public ToneEffects
and Flanger APIs using actual source, not a private ring-only probe. ToneEffects:
48kHz/reverbSize0.03125/reverbMix0.5; Flanger:48kHz/rate3.498542308807373/depth1/
mix1, within21blocks of512samples. Negative epsilon plus ring length could round
to the length. Integer/fraction-before-wrap reads remove the invalid index.

New public impulse/reset/partition/isolation regressions cover four rates and
mono/stereo. Existing tolerances were preserved. Strict optimized focused suites
pass666effects and171flanger checks, including independent QA reproduction and
approval. Focused ASan/UBSan passes without findings; integrated14sanitizer suites
and17JUCEproduct suites pass (33.71sec/37.62sec). Native CI is pending. Manual
host/listening tests remain deferred. No parameter/state/latency/API change.

Stereo delay first native run39954039990: core jobs pass, macOS product suite
failed the invalid-raw-enum regression's exact0.1f output assumption. Independent
QA reproduced JUCE/FMA signed0dB snapping residual: fma(0.1f,240,-24) gives
3.5762786865e-7dB, sufficient to change float output despite correct rejection.
Replaced that assumption with a stronger paired-processor test of every sample
against a held valid snapshot, injecting invalid mode/division plus observable
valid gain changes, then requiring gain divergence after valid enum restoration.
Both NaN and finite/out-of-range enums are covered; no production DSP or quality
tolerance was relaxed. Local corrected plugin suite passes; native rerun pending.

## Simulated double tracking — 2026-10-23

Local LinuxDebug products18/18 pass45.66sec, Releasecore15/15 pass3.34sec and
ASan/UBSan core15/15 pass47.29sec with leak/halt enabled. NewDoubler381checks pass
strict optimized and sanitizer standalone runs and independent optimized QA.
Tests include independent absolute-history/random-knot oracle, fractional impulse
weights,4rates/layouts, DC/convex peak/57ms tail, deterministicreset, activecontrol
response and automated partition invariance, allocationfailure/callback allocation
checks, invalid warmed state and hostilefloats. Preset suite1209checks passes.

Actual host delay-copy timing, neutral/state migration and rawenum atomicity tests
pass. Drymix uses exact pairedreference comparison rather than assuming nominal
0dB normalizes exactly underFMA; globalbypass exactness remains asserted. GUI
smoke passes49attachments/10sidebar groups and factoryaudio; inspected
/tmp/darkvoice-doubler.png. Independent source/sidebar/test QA approved. NativeCI
and actual host/listening remain separate, pending/deferred respectively.

## Fifteenth factory preset — 2026-10-23

Lead product build and2/2relevant preset/host suites pass23.95sec. Testsfingerprint
all14originalfactory ID/name/49floats, validate15uniquecompletefactories and
persistence, then isolate actual DoubleTrackedRock audio against identical
settings withdoublerMix0 atfourrates/mono/stereo. Independent QA approved; native
checks remain pending. No perceptual/actualsecondperformer claim, manualaudition
deferred. StereoDelay andringfix native results/merges recorded in status.

## Space Reverb — 2026-10-24

Standalone strictRelease and ASan/UBSan697checks0failures; independently reproduced
strictoptimized697.47allocation-failure paths; independent analytic early/Fdn/
Plate/tone/predelay oracles, allrates/layouts, crossfade/history andpartition,
normalizeddecay andweightedfeedback/passivity gates pass. Initial testdevelopment
replaced an arbitrary uncontracted25percent densityguess with actualstructural
echo/lateenergy measures; no publishednetwork/analyticgate was changed. Room
is structurally sparse; no dense/physical-room/perceptualquality claim.

Lead19/19JUCEproduct suites87.10sec, engine6770checks21.04sec, plugin43.93sec,
preset1515checks pass. GUI54attachments/11groups passes and screenshot inspected.
ASan firstconcurrent16suite run timed out engine at60.04sec, not anassertion or
sanitizer finding. Identicalengine alone passes45.62sec; unchanged60sec limit.
Sequential16/16ASan/UBSan run110.11sec passes (leak/halt enabled). NativeCI pending;
actualmanualDAW/listening/microphone qualification explicitlydeferred.

Static48k40sec late35sec energy ratios: Room8.77e-39,Hall1.61e-21,Plate5.81e-32.
These measuredstatic fixtures are not universalautomation proof. Independent
roundedlength weightedloopnorm maxima atalpha.4/s remain<1 (Hall.99393549).
A conservative movingpredelay Schurfactor explains60sec hosttail choice; bounds
are relative tofiniteinputl2, notpeak/inaudibility/exactsilence. Existinglegacy
reverb remains unchanged andall15factorymaps newfieldsneutral.

Release16/16passes5.58sec ontheintegratedsource. Formatting and cppcheck pass.
The original60sec engine timeout remains unchanged; independentQA approved
sequentialresource-isolated verification. No source/numericgate workaround.

## Colour core qualification — 2026-10-24

478strictRelease/ASan standalonechecks pass; independentstrictRelease478passes.
LeadCMakeReleaseeffects.colour passes2.53s,ASan/UBSanpasses58.65s(leak/halt).
48predeclaredfixtures:4096coherentframes after4096warmup;bins719/1597 andtwo-tone
683+1129,amplitudes.15/.5,bothstyles,drive1,tone16000,fourrates. Independent32x
reference recomputeskernel andgenericzero-insert/convolution (notproduction
polyphase),latency62vs56 aligned6. Worstresidual-63.664dB/inputRMS<fixed-55gate,
minimumimprovement50.118dB>fixed20gate vs1x. No fixture/thresholdchanges.

Filterresponseerror.000164014<.0002,stopband-75.267dB<-75. Identity/DC/groupdelay,
exactneutral56delay ofnormal±floatextremes andsanitization,partialmixalignment,
TapeHFcompression/memory,Tubeevenharmonics/DCsettling,reset/partition/automation/
stereoisolation andcallbackallocation/invalidlifecycle checks pass. TapeHFlevel
compressionratio.2881 vsLF.3968;TubeH2.07037 vsTape~7e-15 onrecordedfixture.
Theseestablish numericalcharacter/alias evidence,not physicalemulation or sonic
approval. Existingapplication routing/controls/latency unchanged inthiscore-only
increment. FullcombinednativeCIpending;actualmanualqualificationdeferred.

## Colour host integration verification — 2026-10-24

Integrated frozen engine/host work under the versioned aligned-engine contract.
Schema11 appends4fields,59state/58sound parameters,12groups. IndependentQA
verified55prior definitions byte-identical, all15factories neutral in9Space/Colour
fields, and no blocking source/test findings. IndependentO2boundaryprobe4588checks
passed; independent transitionoracle8800samples matched exactly, including early
56guard/128fade, Colour resets, gain/mix automation and interrupted transitions.

Lead product build passes. Presets0.29sec pass; firstpluginCTest hitsold60sec
budget without assertion output. Samebinary isolateddirect passes70.053secwall,
75.713secuser, with allassertions retained. Increased only hostsuite runtimebudget
to180sec for continuous8xColour andexpandedcases; not a DSPdeadline/numericwaiver.
Integrated Debugengine15490checks pass25.258sec (old60sec budget unchanged).
RealGUI58attachments/12groups passes; /tmp/darkvoice-colour.png inspected, all
sidebarlabels/controlbounds fit900x780 and latency56samples visible. Packaging
13fixtures andsecret-scanner selftest pass. FullsequentialRelease/ASan/product,
format/static/scans/native/normalmerge gates stillpending atthischeckpoint.
Manualhost/microphone/listening remains deferred/unrun peruserinstruction.

Isolated integrated ASan/UBSan engine15490checks pass92.355secwall/91.975user,
leak/halt enabled, without findings. Thus engine's former60sec CTest budget is
alsoinsufficient for thisincrement's actualcontinuous8xworkload andexpandedoracle;
increasedengine runtimebudget to180sec aftermeasurement, preservingassertions.
Prior SpaceReverb60sec budget remains historical, not a currentresult. Fullsuite
runs follow sequentially toavoid CPUcontention. Formatting/cppcheck/scans pass.

Integratedfullproduct20/20passes118.62sec (host64.22sec withinmeasured180budget),
Release17/17passes10.36sec. Sequentialfullsanitizersuite isrunning; independentQA
approvedbothmeasuredtimeoutadjustments. No assertions/numericgates reduced.

SequentialfullASan/UBSan17/17passes190.71sec withleak/halt enabled; everyfixture
andnumericalgate retained. Finalformat/static/scans alreadypass onintegratedsource.
ColourcorePR33 ismergedcd33a6a; appchanges hereawaitnativeCI/normalmerge. R3audit
PR34 merged5395776 afterbb64e41 all7native40098123157 andquality40098123175 passed;
its reproducedfailedqualitycriteria remain blocked, no productbackend introduced.
## VoiceSculptor tone core qualification — 2026-10-24

New independentcore supplies Body180Hz/Q.85bell, Warmth450Hzcomplementarytilt,
Presence3000Hz/Q.7bell, eachgain[-6,6]neutral0. Fixedpoles;10msdoubleweights;
normalneutralbits/signedzeroexact whilefilterhistoriescontinue. Noaddedlatency,
externaldependency, hostcontrols orpitch/formantclaim. Coreonly; dependentengine/
schema12/UIintegration requires separatecontract andgates. Other tonalparameters
remainoutstanding ratherthanbeing relabeledasthesecontrols.

StrictO2writer4241checks0failures; leadCMakeRelease1/1passes.82sec andASan/UBSan
1/1passes8.61sec withleak/halt enabled. Independentcomplexanalogtransfer,
trapezoidalstatevariable/closedexponentialautomationoracles, all4rates/layouts,
21settings×7frequencies, combinedextremes/densefrequencybound, signedzero/normal
extremes/reset/partition/invalidatomicity/allocation checks retained. Spectral
errorgate.02dB,complex2e-5,automation2e-7. Static+15dBfrequencybound isnot apeak/
automationguarantee. Truefloatoutputsubnormals anddoublesubnormalhistories/weights
clearwithout arbitraryepsilons. Negativecontrols removingonlyweightcleanup fail8
longdecaychecks; removingonlyoutputflush fails16activecut±FLTminchecks, while
priorchecks pass. Meaningfuldenormalregressions. Formatting/cppcheck pass.
IndependentreadonlysourceQAapproved; separateexecution/native/normalmergepending.
Manualqualification remainsdeferred/unrun. Atthischeckpoint ColourhostPR35 is
pendingnative; productcapability follows itsmergedrevision,not thislibraryalone.

IndependentQA actuallyrebuilt strictO2suite4241/0 andran224ownimpulsetransform
comparisons maxcomplexerror7.69278e-8<2e-7 plusstereoscaling. Approvedfinalcore;
lead Release/ASan alreadycompleted above. Trackedsecret/dependencyscans pass.

## VoiceSculptor tone host verification — 2026-10-24

Integrated frozen engine/host files under schema12 contract. Independent QA
rebuilt strictO2 engine:16104checks/0, all eight composed rate/layout oracles
maxerror0. Host retains all59prior definitions, appends3tonefields; exactzero-
centered conversion/snapping onlynewfields prevents FMA residual atnominalzero.
Core remains qualified; application uses62state/61sound fields and13groups here.

First fullproductrun passed20/21, failed new steady-state tone transfer fixture
at48kmono180Hz/body+6: error2.84806e-5 above retained2e-5 gate. Fixed2048sample
preroll was insufficient for mandatory20HzHP startup. Replaced onlyfixturepreroll
with ceil(.2*rate), kept2048fit/allcases/callbacks/2e-5 gate. IndependentQA reviewed
analytic decay andchange. FreshhostCTest passes81.07sec; previousother20tests
unchanged/pass. Earlytransients remain covered byall-sampleengineoracle.

GUI61attachments/13groups passes and /tmp/darkvoice-sculptor-tone.png inspected;
all labels fit900x780 and actual56samplelatency visible. Formatting/cppcheck/
whitespace pass. FullRelease/ASan, scans/native/normalmerge pending. Manualhost/
microphone/listening qualification remains deferred/unrun. ColourPR35 ismerged
daddba6 after41c270 native40098919922 all7jobs/quality40098919947; tonecorePR36
remains draft. No pitch/formant backend qualifies from this increment.

## Tone integration evidence recovery — 2026-10-26

Resumed workspace preserves completed CTest logs despite temporary output logs
being gone. build/flanger/Testing/Temporary/LastTest.log records18passed/0failed;
build/flanger-sanitized/Testing/Temporary/LastTest.log likewise18passed/0failed,
including VoiceSculptor4241 and engine16104 checks. Those runs finished on
October24; this is recovered evidence, not newly executed sanitizer validation.
The product suite is rerunning now for a complete current21-test report.

TonecorePR36 merged49ecce6 after exact925f1ea native40099826216 all7jobs and
quality40099826232 passed. Currentmain remains schema11/58soundcontrols/56sample
latency because dependenttonehost integration remainslocal pendingcommit/native.
Allmanualhost/microphone/listening qualification remains explicitlydeferred.

Current complete product rerun:21/21 passed217.34sec, host125.71sec within existing
180sec runtimebudget. No code/threshold adjustment was needed. Recovered18/18
Release and18/18ASan results remain the corresponding completed October24 runs;
GUI61controls/13groups and independent16104engine checks were already verified.
No manual qualification is claimed. Commit/native CI and normal merge follow.

Historical core integration checkpoint:

Colour host PR35 merged daddba6 after exact41c2707 passed all seven native jobs
40098919922 and source-quality40098919947. This tone-core branch now includes
that merged base; current application schema11/58sound/12groups/fixed56 latency.
The new tone library is still outside application routing until its own dependent
host increment passes. All existing Colour tests and numerical gates are retained.


## Verified macOS ARM runner fallback — 2026-10-28

Repeated macos-26 acquisition failed before execution with hosted-runner/ARM
capacity annotations, including the single failed-job retry for PR38. Live
runner-images documentation lists macos-15 as a supported ARM64 label. An isolated
probe on feature/ci/macos-arm-probe completed successfully in run40635804504;
it asserted uname=arm64 and reported macOS15.7.9, Xcode16.4 build16F6. Probe workflow has no
checkout, dependencies or secrets and only read permissions. Unrelated standard
CI on that diagnostic-only branch was canceled; it is not a product validation.

Switch standard macOS jobs from26 to the verified15 pool and explicitly assert
Apple Silicon. Keep all seven Linux/macOS jobs, every numerical gate, sanitizers,
JUCE builds and actual unsigned AU validation. OS coverage changes, architecture
and quality gates do not. No main/feature integration until the corresponding
new head passes actual native/source-quality checks and normal review/rules.
Manual host/microphone/listening qualification remains deferred.

## Breath texture core qualification — 2026-10-26

The independent Breathiness core implements the recorded synthetic center-vocal
texture contract. It is not an acoustic health measurement or a listening result.
The amount defaults to zero. A nonnegative sum tree supplies the finite20ms RMS
envelope; deterministic excitation passes through a fixed129-tap2–10kHz filter.
The dry path adds no delay; the generated texture has its own64-sample filter
onset. After zero mid-input, the addition is exactly zero by N+128 processed
frames. Stereo Side and mono-fold identities apply within rounding while outputs
remain unclamped. A silent channel can receive the documented center texture.

Writer breathiness_core_finish owns the three new header/source/test files in
/workspace/worktrees/breathiness-core; breathiness_review independently reviewed
and rebuilt the frozen598-check strictO2 suite. Its separate public-output oracle
matched78000 samples exactly. Independent autocorrelation integration checked the
filter bounds: maxl1=8.192651702<8.20; minimum power1–12k=.99989218>.999; maximum
power below1k=.00010549<.0002. Stationary measured noise RMS=.009955–.009972 for
input.1/amount1, within the declared5% tolerance. These are digital noise-color
checks, not subjective naturalness or realized IID-randomness claims.

Lead CMake Release passed1/1 in1.74sec and ASan/UBSan passed1/1 in12.14sec with
leak/halt enabled. The598 checks cover direct RMS/convolution/automation oracles,
finite silence tails, huge-to-quiet recovery, stereo behavior, neutral float bits,
lifecycle and allocation guards. A rolling-sum negative control fails exactly8
recovery checks; removing only emitted-subnormal cleanup fails8 new tail checks.
Production source did not change for those negative controls. Formatting/static/
tracked scans and native validation remain required before normal merge. Core
only: no new product parameter or host routing is delivered in this increment.
Manual host/microphone/listening qualification remains deferred.

## Guarded 16x Colour and prepared profiles — 2026-10-31

New BandlimitedColour library leaves legacy Colour and application routing untouched.
Generic v4 strict O2 core passed 1,211 checks per mode, retaining all48 reference
cases,144 absolute fixtures and42 complex partial-mix comparisons per mode.
Optimized sparse helper retains every nonzero coefficient and accumulation order:
368,640 output samples and1,190 coefficient checks match the frozen generic
implementation bitwise. Independent QA reran this against actual production code.
Independent optimized Live core passed1,211/0. Its54 additional public-output
renders passed independent full-FFT/actual-input-RMS analysis, including all
previously failing bins. Worst supplemental case was -88.5901dB/inputRMS.

Optimized strict safety passed214 checks per mode. Lead Debug ASan/UBSan safety
passed3/3 in161.31s (Live29.04,Studio38.47,Offline93.79), with leak detection and
halt-on-error. These are explicitly safety checks, not numerical qualification.
Optimized Release cores and complete dense scan remain separate gates. The scan
covers every integer bin17..2031, both styles, each profile:4,030 cases per mode.
Eight disjoint inclusive ranges per mode cover all cases with no overlap; all24
CI jobs must pass before merge. Native checks remain required on committed head.
Core/SAN job budgets expand to45minutes for added tests; numeric thresholds and
legacy tests are unchanged. No realtime deadline or arbitrary-signal alias bound
is established by these fixtures. Manual listening/host tests remain deferred.

Historical failures remain evidence: v1 near-Nyquist leakage about-14.7dB; v2
input-image scan failures; v3 step17 scan passed but between-grid bins1720..1724
failed about-53.64dB from intrinsic8x folding. V4 increases shaping to16x and uses
guarded first/last kernels; measured algorithmic delays are124/184/368samples.

## Breath texture host qualification — 2026-10-26

Engine/host integration is implemented under schema13:63 state/62 sound fields,
13 groups. Independent QA rebuilt16642 strictO2 engine checks, all eight new
composed routes and eight prior tone routes matched exactly. All62 prior schema
definitions remain unchanged; actual/forced bypass freezes RMS/FIR/PRNG and
resume resets only Colour. Final gain and enabled limiter cover every unbypassed
sample. Core files remain frozen; factories retain all prior settings and new0.

Initial fullproduct run passed21/22, including host129.21sec, but one positive
preset fixture mislabeled62 sound fields as schema12. Production correctly
rejected that map. Changed only helper default to currentSchemaVersion and future
rejection fixture to current+1; explicit legacy fixtures, parser and numeric gates
unchanged. QA reviewed the repair. Targeted preset rerun passes0.33sec; all22
product tests are therefore covered across the full run and repaired target.
A misplaced Colour comment was corrected without changing audio-test statements.

Current Release19/19 passes15.83sec; ASan/UBSan19/19 passes219.14sec with leak/halt
enabled. Existing180sec per-engine/host budgets retained. GUI62 attachments/13
groups passed, /tmp/darkvoice-breath-texture.png inspected and all controls fit.
Formatting/cppcheck/whitespace checks pass; tracked scans and native CI/normal
merge follow. Manual host/microphone/listening tests remain deferred/unrun.

PR38 native40361692487 passed all four Linux jobs; three macOS ARM jobs failed
before starting because GitHub reported 'The job was not acquired by Runner of
type hosted even after multiple attempts' and ARM capacity constraints. One
failed-job retry was requested. PR37 diagnostic native40361362105 had the same
infrastructure failure and was retried once. No platform gate was waived or
successful native result inferred from Linux. Development continues independently.


## Depth/Resonance core qualification — 2026-10-28

VoiceSculptor v2 appends depthDb/resonanceDb after the original three fields.
Depth is a90Hz fixed-pole bass shelf with requested low-frequency endpoint gain;
90Hz is not a half-gain shelf center. Resonance is700Hz/Q1.6 emphasis/cut.
Both ranges±6dB/default0. Dedicated stages leave existing EQ controls editable.
The conservative five-stage static magnitude bound is27dB; original new-neutral
settings retain the old15dB bound. Neither is a peak or automation guarantee.
No F0, anatomical or formant-retuning capability is claimed.

Writer breath_engine froze only VoiceSculptor.hpp/.cpp and voice_sculptor_tests.cpp.
Independent depth_resonance_qa rebuilt11409 strictO2 checks with zero failures,
retaining original4241 gates, and reconstructed pinned49ec v1 sources. Optional
legacy execution passed11617 checks and111312 bitwise-equal samples through old
control automation/reset/reprepare on this platform/compiler. Header/source SHA:
729974dac8e568aa47b705030a96e7f500a0109f3f2124d86f5f84e4aa2f7436 /
252267fe8a521d0c20d87f561fc52aa85c533fad8a334e5a3d29d3593841d792.
An additional160 impulse-response comparisons had maxcomplexerror4.7707456e-8.
All32 endpoint combinations, independent analog/TPT transfer and closed-envelope
oracles, lifecycle/atomicity/allocation/denormal checks passed unchanged gates.

Lead CMake Release passed3.04sec, ASan/UBSan passed28.70sec with leak/halt enabled,
within existing60sec tone-test budget. Independent QA approved. This is core-only:
application controls require schema14 after the schema13 texture increment.
Formatting/static/scans/native/normal merge remain required. Manual tests deferred.

## Verified macOS ARM runner fallback — 2026-10-28

Repeated macos-26 acquisition failed before execution with hosted-runner/ARM
capacity annotations, including the single failed-job retry for PR38. Live
runner-images documentation lists macos-15 as a supported ARM64 label. An isolated
probe on feature/ci/macos-arm-probe completed successfully in run40635804504;
it asserted uname=arm64 and reported macOS15.7.9, Xcode16.4 build16F6. Probe workflow has no
checkout, dependencies or secrets and only read permissions. Unrelated standard
CI on that diagnostic-only branch was canceled; it is not a product validation.

Switch standard macOS jobs from26 to the verified15 pool and explicitly assert
Apple Silicon. Keep all seven Linux/macOS jobs, every numerical gate, sanitizers,
JUCE builds and actual unsigned AU validation. OS coverage changes, architecture
and quality gates do not. No main/feature integration until the corresponding
new head passes actual native/source-quality checks and normal review/rules.

Manual host/microphone/listening qualification remains deferred.

## Depth/resonance engine and schema14 host — 2026-10-28

Engine strict O2 and independent QA each passed17342 checks, retaining16642 prior
checks; all24 combined routing comparisons exact zero error. All63 prior parameter
definitions unchanged; two neutral ±6dB fields append schema14 (65state/64sound).
Initial full22-product suite passed21: plugin suite stopped at stale unsupported
version14 fixture, now a valid version. Repair uses currentSchemaVersion+1 and
retains malformed-version/atomic rejection. Preset overflow fixture derives current
version too. Targeted preset+plugin rerun2/2 passed159.59sec (plugin159.12,preset.47).
Thus every product suite passed across initial run and affected rerun; no failed
production behavior was hidden. Full Release19/19 passed18.01sec; full ASan/UBSan
19/19 passed276.88sec with leak/halt enabled and unchanged budgets. Persistent
build/flanger{,-sanitized}/Testing/Temporary/LastTest.log retains suite evidence.
GUI smoke64 controls/13groups passed; lead inspected build/verification/
depth-resonance.png, all six Sculptor rows visible at900x780. Fixed56 latency and
raw bypass/limiter behavior retained. Native checks required on committed head.
Manual host/mic/listening remains deferred, not passed.

Manual host/microphone/listening qualification remains deferred.

## In-progress Voice Sculptor qualification — 2026-10-31

Depth/resonance schema14 host PR43 mergedcbfe8fd after exacthead4564c4c passed
all7native/source checks40666786309/40666786514. Manual qualification deferred.

Colour v1 fixedmatrix passed, but independent nearNyquist683 revealed~-14.7dB
alias. Outputguardv2 stillfailed17/238Live scan cases from inputimages. Bothguard
v3 passeddeclaredstep17scan but independent1720..1724 neighbors failed~-53.64dB
from8x19thharmonicfold. Preserveallnegative logs; noneexposed asqualifiedbank.
V4 uses16x shaping/nativeguardedboundaries and actualdelay124/184/368. Initial
Live/Studio core1211checks each pass; remaining/optimized/SAN/native/full dense
qualification pending. DenseRelease scan is all2015bins perstyle/profile, split
eight disjointinclusive ranges for24CIjobs; every shard required beforemerge.
Debug/SAN safety tests are separately named, never reported as numericalmatrix.

Qualityengine v4 strictO2 passed26444checks/0,36composedroutes exact0,51.49s
cloudwalltime. No deadlineclaim. Hostpreset tests passed. Firstvalidlegacystate
fixture incorrectly selected APVTSchildrenbyposition; now uses stableIDs and
productionvalidation isunchanged. Priorpartialbuild hadstaletesthelperAPI and
is not a successfulfreshvalidation. Subsequentfresh16xDebugproductbuild passed,
presets passed.75s butplugin suite TIMEOUT180.10sec (no assertion reported).
This is test-runtime failure, notpassed or evidence of acceptable targetCPU.
Preparedsparse-kernel performance work and measured rerun remainpending.
V1SANLive100.66s/Studio161.82s passed,OfflineTIMEOUT180.12s; these were obsolete
8xprofiles and do NOT validatecurrent16xbank.

WORLD fixedcomparators remainednegative: DIO40/42,Harvest24/42,YIN31/42. Fixed
REAPERnarrow3passed,full42pending. No productpitchcontrols/backendqualification.

Final optimized v4 strict O2 cores also passed1,211/0 each: Live31.273s,
Studio47.711s,Offline108.308s in this cloud session. All three profiles executed
the full fixed/reference/complex matrices. Full dense scans remain pending CI.

## Prepared quality modes: Release product rerun — 2026-11-12

Fresh Release Vocal/plugin and preset targets rebuilt successfully in
build/flanger-products. Affected suites passed2/2 in33.83seconds: presets.08s,
plugin.state_and_audio33.75s. All state/audio assertions executed under the
unchanged180-second budget. This resolves Release application validation; the
earlier Debug180-second timeout remains recorded and is not described as passed.
Exact-head native CI and any remaining sanitizer checks still gate merge.

## Character application validation in progress — 2026-11-14

Release engine/preset/plugin suites passed3/3 in131.32seconds (41.44/.11/89.75).
Independent strict O2 rebuilt all16 DSP sources:30,788/0 and all60 composed
routes exact. All65 prior parameter definitions remain unchanged. GUI65controls
and13groups passed; build/verification/character.png inspected with all7Sculptor
rows visible. The test-only normalized-state invariant correction from the ARM
quality run is applied here too; final affected plugin rerun remains required.

The first unoptimized Debug ASan/UBSan engine run exceeded its explicit900-second
limit and is NOT passed. The expanded16x parallel chain incurs substantial
unoptimized per-tap overhead. Sanitizer builds now retain Debug assertions,
symbols, leak/halt checks and every fixture while adding-O1 (without fastmath).
Normal Debug builds remain unoptimized; Release numeric gates are unchanged.
The initial-O1 instrumented CTest run also exceeded the former180-second
engine budget. The complete expanded suite is being measured separately and
the engine suite runtime budget is now600seconds; all30,788 assertions and
60route comparisons remain enabled. A timeout or sanitizer report remains a
failure, and no callback deadline or numerical threshold is changed. No target realtime deadline follows.

## Effect preview integration — 2026-11-16

The combined preview branch now includes the 27-example renderer, bounded player,
local asset worker and popup/processor integration. CMake registers independent
renderer/player suites and the linked JUCE service suite, and embeds four original
recordings plus their credits/license notices. Credits are read from those bundled
notices rather than duplicated text.

Release CTest preview renderer/player: 2/2 passed (42.84 seconds). Asset checker:
four original attributed WAVs passed, including 33 malformed/missing/corrupt guards.
Linked service, plugin and GUI checks are still pending at this checkpoint; these
core results do not establish audible quality or host qualification.

Character application sanitizer engine regression completed successfully in the
previous root build: 1/1, 425.03 seconds, retaining all 30,788 assertions and sixty
route checks. Earlier 180/900-second timeout attempts remain failures/incomplete.
Remote Character application macOS product run43768368582 failed the actual-host
Character mapping oracle; diagnosis remains open. Linux product/core/sanitizer
jobs passed. No Character application merge is claimed.

Preview linked Release validation: service1/1 passed26.00seconds, including all
four voice/type assets and30 concurrent UI/lifecycle cycles. Processor suite1/1
passed93.67seconds with the actual-host Character reference values and preview
state/audio checks. Independent review accepted both fixes without weakening
thresholds. Display-backed GUI smoke passed65controls, both preview voices,
A/B/cursor/Stop and unchanged state. Popup screenshot inspected. Initial bare-Xvfb
attempts failed (segfault then missing-X11-atom errors); explicitly initializing
standard window-manager atoms allowed the actual GUI test to run successfully.
A reusable wrapper is added for CI. These results do not establish macOS native
or manual listening/DAW qualification.

The first combined ASan/UBSan preview run failed: renderer timed out180.13s;
player allocator probe reported operator-new(nothrow)/free mismatch because its
test replacements lacked matching nothrow allocation overloads. Neither is passed.
Renderer suite budget is now600s for full-chain instrumented/Debug examples,
without removing cases or changing numerical bounds. Matching probe overloads
are being corrected with sanitizer mismatch detection left enabled.

Preview player probe correction728b76a was independently rebuilt in the combined
ASan/UBSan tree:1/1 passed.08seconds,734checks, mismatch detection retained.
Character-only branch fresh linked processor rerun passed1/1 in95.33seconds;
its separate native check run remains pending.

## Character host reference correction — 2026-11-16

Mac product CI run43768368582 failed the direct-engine Character mapping oracle;
its other native jobs passed. The independent reference had assumed literal
EngineParameters defaults, while JUCE normalizes and converts even untouched
APVTS defaults back to floats. Those values can differ on ARM. The reference
now reads all65 public host values by stable ID independently of the production
snapshot mapping. The2e-7 bound and full mode/rate/layout/sign matrix remain.
Independent source QA verified every field and accepted the correction. The
combined preview branch linked processor suite passed93.67seconds with this fix;
this branch's fresh linked rerun and native CI remain pending.

The earlier local instrumented engine regression has now completed:1/1 passed
425.03seconds with ASan/UBSan leak/halt checks, all30,788 assertions and60route
comparisons retained. Earlier timeout attempts remain historical failures.

## ARM quality-state invariant fixture correction — 2026-11-14

The resumed macOS15 product job built successfully but failed the malformed
quality-metadata atomicity assertion. That fixture assumed normalized inputDb
would store the exact literal-5. A controlled float reconstruction gives-5 with
separate operations and-4.999999523162842 with fused multiply-add, matching the
ARM-sensitive assumption. The production canonical metadata parser is unchanged.

The rejection fixture now captures the actual prior complete sound snapshot and
bypass value and requires EXACT preservation of both, alongside requested/active
quality and latency. No tolerance is introduced; the assertion is stronger than
the prior single-field check. Source formatting/whitespace/scans pass. Native
product rerun on the new head remains required; no macOS pass is claimed yet.

## Character core native qualification package — 2026-11-12

Frozen Character425a75b passed strict fixed cores34,506/0 each and fresh safety
98,757/0 across profiles. Independent QA reproduced Live34,506/0 and42 public
FFT cases (both signs, seven critical bins, all modes); worst supplemental
alias -96.5046dB/inputRMS. Independent DC/harmonic/Nyquist calibration passed.
All three source files match the checkpoint exactly.

Lead CMake Debug ASan/UBSan safety passed3/3 in790.85seconds: Live126.27,
Studio216.76,Offline447.81, with leak detection and halt-on-error. These checks
do not replace fixed spectral or complete dense qualification. All24 dense
Release shards (every bin17..2031, both signs, all profiles), exact-head native
checks and source quality remain required before core merge. Product controls
and parallel engine routing are a separate schema16 increment. Manual tests
remain deferred and no target-machine deadline is claimed.

## Prepared quality application / main reconciliation — 2026-11-16

At ed4f08c7be92673fb3f477b577c66addeb17031c, native run43864563672 passed all
seven Linux/macOS jobs, including Linux ASan/UBSan, product tests and macOS AU
validation. Source-quality run43864563653 also passed. Earlier failed attempts
remain historical failures. The ARM malformed-metadata fixture now compares the
complete captured sound snapshot and bypass exactly, avoiding an assumed exact
float normalization roundtrip for -5dB without relaxing state atomicity.

A normal PR45 merge was rejected because main had independently integrated the
qualified Character core. This branch now merges main ee4a3c9039a1c39f2f61cb9734f8c48481075c35
without changing either qualified DSP implementation or application routing. Four
append-only documentation conflicts preserve both histories; CMake and source
merged automatically. New exact-head native/source checks remain required before
normal integration. Character application routing remains separate.

Fresh Release configuration and warning-as-error engine/core build on the
reconciled sources passed. The five core.lifecycle/gain/buffers/realtime/render
CTest suites passed5/5 (0.02 seconds). Incoming Character source/header/tests
passed clang-format19 dry-run; whitespace and credential/dependency scans passed.
This targeted local check does not rerun the complete Character/application
matrices; exact-head CI remains pending.

## Character application / quality ancestry reconciliation — 2026-11-16

Merged quality integration0528e90f94c7e1cade08c1c02d33c1365f94974d into the
Character application after the host-reference repair. Three documentation
conflicts preserve both histories. Character application source, schema16,
parallel routing, all plugin test statements and sanitizer-O1/600-second engine
budget are unchanged by this merge. Incoming CI log-retention/diagnostic changes
are retained. Qualified Colour/Character source and fixed tests match main
ee4a3c9039a1c39f2f61cb9734f8c48481075c35 byte for byte.

The pre-merge root linked processor/preset rerun passed in95.33seconds (lead
evidence); it is not a new merged-head run. Fresh exact-head native, source and
relevant automated gates remain required before normal PR48 integration. No
manual/DAW/listening qualification is claimed.

## Preview / Character ancestry reconciliation — 2026-11-16

The preview branch incorporates Character application68e66d3 and prepared-quality
ancestry0528e90 through a normal merge. Three documentation conflicts retain both
histories. Compared with preview checkpoint309c496, CMake and all src/include/tests
are unchanged, including the independently repaired host mapping oracle, preview
lifecycle gate and callback allocation probe. Only inherited CI log retention,
diagnostics and historical documentation are added. Existing test runs remain
evidence for their source checkpoints; exact merged-head CI and normal review
remain required before integration. No manual/listening/DAW test is claimed.

## Preview sanitizer completion — 2026-11-16

The unchanged full renderer matrix passed ASan/UBSan1/1 in275.76seconds under
the600second suite budget. Player passed1/1 in.08seconds after matching guarded
nothrow allocations; leak/halt and allocator-mismatch detection remained enabled.
The service suite also passed with Service.cpp, its test and the complete engine/
renderer/player instrumented; JUCE and immutable asset archives were reused from
the uninstrumented Release build, so this is scoped project-code instrumentation,
not full JUCE sanitizer coverage. Command/evidence retained locally under
build/verification/sanitizer-service. No sanitizer findings were suppressed.

The initial180.13second renderer timeout and test-allocation mismatch remain
recorded failures. Actual renderer/player/service/processor/UI behavior and
thresholds were unchanged by the later ancestry merge d6bf9a8. Native exact-head
CI remains a merge gate; manual listening/microphone/DAW checks remain deferred.

## Transducer core checkpoint — 2026-11-16

Writer strict O2 and ASan/UBSan suites each passed21,779,986checks (6.20/22.87s).
Worst model complex-response errors were1.40e-8/6.67e-9/1.76e-8; worst spectral
purity residuals−150.44/−150.70/−148.88dB. Response and omitted-peak/trim,
swapped-model, identity and clipping negative controls passed, including Radio
emphasis. Independent source review accepted the core. Application is pending.

Lead CMake Release(-O3) integration build exposed an allocator-probe compiler
warning treated as error: replacement new inlining produced mismatched-new-delete
analysis in the test probe. This build is failed, not passed; writer is correcting
the probe with no warning suppression. DSP thresholds and implementation unchanged.

## Preview macOS test portability — 2026-11-19

Native macOS products failed to compile the service tests because the pinned
Apple libc++ does not supply std::jthread/stop_token. Production uses std::thread
already. The test helper now uses std::thread with an atomic stop flag and RAII
stop/join, preserving exception cleanup and both concurrency tests. Fresh linked
Release service suite passed1/1 in25.37seconds. A capacity failure prevented the
macOS Release core job from acquiring a runner; it is not a DSP failure or pass.
Native checks must rerun at the corrected head before merging preview.

Character and prepared quality application were merged through PR48 on2026-11-19
at6064e6488ce7902d614f258d07916d2d4dc2d3ac. All seven native jobs, source quality
and48 dense Colour/Character shards passed at its reviewed head68e66d3. PR45 is
also marked merged because its history is included. Earlier timeout failures
remain historical evidence; no manual host/listening validation is claimed.

## Transducer Release integration rerun — 2026-11-19

The allocation probe now retains observable noinline entry points under GCC
Release optimization, without disabling compiler or sanitizer diagnostics. Fresh
CMake Release core suite passed1/1 in3.85seconds; all21,779,986 assertions retained.
Exhaustive cppcheck passed implementation, public header and tests. The earlier
-O3 build failure remains recorded. Engine/host/UI integration is still pending.

## Transducer application checkpoint — 2026-11-19

Engine Release suite passed44,108 checks/zero failures in79.308seconds, including
all132 composed routes with exact zero error (sixty retained plus72 new routes).
Coverage includes active StereoDelay before Transducer, automation, bypass/freeze/
resume, reset/reprepare, warmed invalid snapshots and raw nonfinite bypass payloads.
An intermediate test accidentally requested5ms StereoDelay below its20ms minimum;
the correctly rejected fixture was fixed to20ms without changing DSP or gates.
Engine sanitizer execution is pending.

The30-example renderer CTest passed1/1 in30.61seconds, including new actual-model
metadata, differences from dry and pairwise differences among all three Transducer
models. Host changes passed six translation-unit syntax checks and5,426 linked
preset assertions; independent review found no source blockers. Full linked state/
audio, display smoke and native CI remain required. All66 prior parameter
definitions are unchanged; schema17 adds two parameters with neutral migrations.

Transducer linked preset CTest passed1/1 in.14seconds. Display smoke passed all67
controls and14groups, including named model selection and actual playback for
Telephone, Megaphone and Radio with both vocal samples, plus retained high-pass
preview checks. Dry/Effect switching, cursor continuity, Stop and unchanged live
state were exercised. Editor and popup screenshots inspected. Screenshot capture
now lets two UI timer ticks observe Stop because test audio runs faster than wall
time; this changes test capture timing, not product playback. Engine sanitizer and
full linked processor tests remain pending at this checkpoint.

## Transducer linked processor and sanitizer budget — 2026-11-19

Full linked Release CTest passed2/2 in117.08seconds: preview service25.37seconds
and plugin state/audio91.70seconds. New schema17 state/preset migrations, strict
rejections, actual host/engine audio comparisons and prior tests all executed.
Expanded display smoke passed again, including all three Transducer effects with
both vocal choices. Final editor and stopped Radio preview screenshots inspected.

The full instrumented engine suite timed out600.13seconds with exit8; no assertion
or sanitizer diagnostic appeared before termination, but the run is incomplete.
All44,108 assertions and132 composed routes remain enabled. The engine test
runtime budget is now1200seconds; a bounded rerun of the unchanged instrumented
binary is in progress. This does not change DSP limits or claim a callback deadline.
Existing native jobs already allow45minutes; no CI job limit was relaxed.

## Windows beta preparation — 2026-12-18

PR49 head 116dc3a, Actions job 135905256104, Linux ASan/UBSan passed 28/28.
Engine regression passed in 726.59 s. The old 600.13 s timeout remains recorded.
The separate earlier local rerun log was unavailable in the fresh environment.

Windows x64 LLVM-MinGW UCRT Release, CMake 4.5.1 and Ninja, 3807157 with
portable aligned test storage, passed 28/28 core CTests in 143.17 s using
ctest --test-dir build/core --output-on-failure --no-tests=error -j 5.
Separate engine run passed 44,108 checks including 132 zero-error routes.
JUCE 8.0.6 rejects MinGW. Product builds use MSVC on Windows CI.
Run 50269367305 failed on C4244. Typed ring resets and explicit tap delay
conversions address the diagnostics without turning off warnings.
Packaging layout checked with fixtures only. Manual and host results pending.
Run 50269713518 built all three products. Preview service, analysis worker
and presets passed. Linked state/audio crashed after 3.90 s. Its five-processor
fixture alone requires over 960 KiB for analyzer arrays. Reserve 8 MiB for
this MSVC test executable only and rerun the full linked suite.

## Windows x64 manual session — 2026-12-18

Run 50270812766 (ddef43f) passed all four MSVC linked tests and editor smoke.
Verified both archives and all three PE machine headers (8664). Launched the
extracted Studio app. Input started muted. All 14 compact tabs fit. Switched
Telephone, Megaphone, Radio and back at zero mix. Male high-pass playback
advanced through a dry toggle. Female singing with Radio entered playback
and Stop reset progress. Closing left Live, the selected factory preset and
Telephone at zero mix intact. These are visual playback checks only.
Microphone, listening quality and DAW qualification remain unverified.

Found a stale six-sound message for 15 factory presets and an initial numeric
model display. Count factory entries, refresh discrete text on initialization
and check the count in GUI smoke. These changes require a fresh build.

## Preset audition development

Windows LLVM Release preview renderer and player passed 2/2. All four PCM
assets passed metadata and hash checks. The local negative symlink fixture
requires a Windows privilege unavailable here. Keep the Linux self-test.
Offline transcription identified both complete verses. This checks content,
not subjective sound quality. Linked GUI and product checks pending.

## Preset comparison

Prior Windows run 50278288866 passed on 55a2afc. The user confirmed the
prior checkpoint without specifying individual hosts or devices. No DAW
certification inferred. In the new working tree, Windows LLVM Release CTest
passed the renderer, player and doubler suites (3/3). Paired tests cover
mono and stereo at four rates, matched energy, channel data after swapping
presets, and rejection of an invalid second render. New linked CI pending.
