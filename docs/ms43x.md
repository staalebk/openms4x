# MS43X release reconstruction

This is a fixed-layout, partial C reconstruction of the [MS43X releases](https://github.com/ms4x-net/MS43X-Custom-Firmware).
It reproduces the published 512 KiB files, including their boot, identification
and calibration regions. It still requires local release sections. No firmware
bytes, vehicle maps or release assembly listings are checked in.

## Reading a change

Start with the 430069 function in `src/ms43`. A stock build leaves `MS43X`
undefined. The variant compiler defines it as `1` for X001 and `2` for X002.
Shared edits use `#ifdef MS43X`, version-specific edits use `#if MS43X == 2`
or `#if MS43X == 1`, and omitted stock paths use `#ifndef MS43X`.
The address on the original function still identifies its stock definition.

| Area | File in `src/ms43` | Function to read |
|---|---|---|
| Ignition cut and misfire evaluation | `util.c` | `fmon_misfire_cyl_check` |
| Ignition angle and torque modes | `ignition.c` | `ign_angle_ramp_limit` |
| VANOS map blending | `vanos_main.c` | `vanos_bank_a_ctrl_init` |
| Gear-dependent RPM limits | `speed_limits.c` | `vlim_gear_ratio_calc` |
| X002 transient fueling | `fuel.c` | `fuel_wall_film_trans_step` |
| DS2 log request | `ds2_diag.c` | `ds2_read_values`, case `0xB0` |
| CAN status bytes | `can_rx_service.c` | `can_rx_service_poll` |
| Operating modes | `opstate.c` | `opstate_mode_update` |
| Power-up sequence | `sys_init.c` | `sys_powerup_state_init`, `sys_prog_startup_main` |
| Foreground dispatch | `main_loop.c` | `task_dispatcher_loop` |
| Map rotation and warm-up | `scheduler.c` | `map_sched_rr` |
| 100 ms engine task | `scheduler.c` | `sched_task_100ms_engine` |
| Manifold pressure and VE | `load_model.c` | `load_model_airmass_calc`, `calculate_airflow` |
| MAP and MAF diagnostics | `sensors.c` | `maf_diag` |
| Knock flags | `ignition.c` | `ign_angle_main_calc` |
| Optimal ignition blend | `tq_limit.c` | `tq_limit_init_step` |
| Secondary-air axis | `tabcalc.c` | `tabcalc_load_torque_step` |
| Full-load enrichment and AC | `opstate.c` | `opstate_full_load_and_ac_step` |

For example, the check formerly emitted at `0x2BEC8` is part of
`fmon_misfire_cyl_check` at `0x2BE92`. Search for `ms43x_ignition_cut`
to read the condition in context. For ignition timing, the entry originally
at `0x2C2E0` moves to `0x2C2AE`. The address change belongs to the layout.
The selection of the launch, no-lift shift and rolling anti-lag corrections
is in the function itself.

Calls from the original tree use the declarations in `src/ms43/ms43x.h`.
For example, search for `select_lambda_variant` to go from `conf_init`
to the definition in `src/ms43x/common/lambda.c`. The compiler reads
the declaration's address comment to resolve the call. For an MS43X-only
entry that moves in X002, the comment gives its X001 address and
`link/ms43x/002.variants` supplies the new location. The `f_16D8A` key
in the optional matching plan selects compiler preferences by address.

Standalone code uses `src/ms43x/shared/runtime.h` for table and arithmetic
helpers and each version's `boost.h` for its boost routines. The build
passes `--bind-headers src/ms43x/shared` so c166cc can read address comments
from shared headers alongside the selected source directory. Keep each
name bound to one address per build. The compiler scans raw comments
before preprocessing, including those inside inactive conditional branches.

### Reading calibration lookups

`src/ms43x/shared/cal.h` names the axes and tables shared by both releases.
`src/ms43x/001/cal.h` and `src/ms43x/002/cal.h` add the release-specific
names from each 512 KiB XDF. For example, both controllers calculate
`boost_scale(tab_curve_u16(ip_bc_pwm_p__n), error)`. X001 selects
`ldpm_bc_n` immediately before that lookup. X002 reuses the RPM position
selected for the pilot map.

As in the stock code, the high word of a far pointer is the 16 KiB page
and the low word is its byte offset. For `ip_bc_pwm_p__n`, `0x001F1A6C`
refers to file offset `0x1F * 0x4000 + 0x1A6C = 0x7DA6C`. Axis pointers
include the count that precedes the XDF's first breakpoint.
The VE maps use page `0x1F` and eight offsets at `0x6CCE4`, where the
stock firmware stored a switch table. The calibration test checks these
offsets and the named far pointers against both release definitions.

### Reading the MS43X functions

The five-way `map_sched_rr` switch generates its own dispatch table at
`0x6CEE2`. The two releases have different code sizes and destinations.
In `opstate_full_load_and_ac_step`, X001 compares the IVVT and AC thresholds
against the high byte of load. X002 uses throttle position. Both replace
the stock state switch with a blended fuel target. The alternative rev
limiter lives in `src/ms43x/shared/limiter.h`. Each release supplies its
own calibration address.

In `load_model.c`, `load_model_airmass_calc` selects measured pressure,
measured flow or the substitute path. It calls `calculate_airflow` for
the pressure gradient, VE interpolation, air mass and throttle fallback.
The substitute path discards its first scaling result in both releases.
The subsequent manifold update therefore still reads the previous flow.

The two adjacent startup returns are separate functions, `immo_main` and
`startup_unused_entry`. The compare handlers in `src/ms43x/common/compare.c`
and `src/ms43x/shared/compare29.h` use private register banks. Each keeps
the interval from the first edge as a static local across interrupts.

The DS2 logger in `src/ms43x/shared/logger.h` fills a `struct log_reply`.
Its first two bytes are the service and subcommand. Subtract two from a
field's byte offset to get the ADX payload offset. The optional
`rotate-at` preference controls temporary register selection in release
builds. The tests compare the data dependencies, loads, bit operations and
stores with and without this preference.

#### 100 ms engine task

The first 446 bytes compile from `sched_task_100ms_engine` in
`src/ms43/scheduler.c`. It calls `select_torque_mode` and uses the
version-specific binding for `sa_diag_release_ctrl`. The compiler folds
the final call and return into a fall-through only when the continuation
starts at the exact address of the call. Both builds reach `0x588EE` with
the original stack frame. The only two remaining `BLOCK` entries are in
`src/ms43x/blocks/common/sched_task_100ms_engine.c`.

In both published images the overrun fuel-cut branch at `0x588EE` lands
at `0x58918`. It skips the load of `maf_int_down_puc` into R12 at
`0x58914`, so the addition uses the value already in R12. On the other
path, a result at or below the post-cut limit branches from `0x58908`
to `0x58938`, skipping `amb_press_sensor_update` at `0x58934`. The
clamped path jumps to the call. The intent of these two differences is
unknown. Tests check both destinations in release and development images.

## Build

Use the normal openms4x build dependencies, including a host C11 compiler
called `cc`. Initialize the submodule and put the release repository next to
openms4x, or pass `MS43X_REPO=/path/to/MS43X-Custom-Firmware` to make.

```sh
git submodule update --init
make ms43x001 ms43x002
make test-ms43x
```

The first build reads the matching `firmware/*.bin` files. Each output goes
under `images/MS43X001/` or `images/MS43X002/` with its original name.
The five X001 variants are E39
B30 EU4 LHD, E46 B22/B25/B30 EU4 LHD and E46 B30 US. X002 ships B22, B25 and B30.
Build either target individually or both together to share one stock link.
Use `make ms43x001-rebuild` or `make ms43x002-rebuild` after extraction
to rebuild without the release checkout. Each needs its own extracted
sections in `.cache/ms43x/MS43X001/` or `.cache/ms43x/MS43X002/`.
No separate stock dump is required. Normal stock builds are unchanged.

These are **reference builds**, not a flash tool. The final comparison is
against the unmodified release. This does not validate vehicle-specific
calibration, hardware, emissions compliance or safe operation. Follow the
release project's closed-course restrictions.

## Development builds

```sh
make ms43x001-dev ms43x002-dev
```

Use these targets when changing the MS43X C code. They read the same verified
release inputs and write separate `*-dev.bin` files and a `relocations.tsv`
under `images/MS43X001-dev/` and `images/MS43X002-dev/`. They do not require
the matching plans.

* Both builds pass `--abi=ms43x` for the target arithmetic intrinsics. The
  release build additionally passes `--match-plan` for the common and
  version-specific `.ccplan` files. These select register bindings, spills
  and instruction ordering in c166cc. A plan can depend on the precise
  expression tree and the lifetimes of temporaries. The release comparison
  catches drift. Do development work with the plans disabled.
* Each row in `link/ms43x/*.slots` reserves the original entry and capacity
  for a function. An in-place variant from the original tree must fit
  its slot. This keeps local switch targets in the same segment. Shorter
  functions receive erased padding after the return. For standalone far
  functions that exceed capacity, c166cc assembles the body at a new address
  and emits a four-byte far jump at the public entry. The original caller's
  return address remains on the stack. The reserved pool is
  `0x2E000..0x2EFFF`. The linker checks that it is erased and fails on
  overflow. The unmodified sources move ten X001 and nine X002 functions.
* Both fixed branches in the 100 ms task depend on their exact locations.
  The second also consumes the condition flags set by the preceding compare.
  These constraints still apply in development mode. A change
  to its size requires a layout review. The stock 430069 C baseline and
  reused instruction spans are also fixed. Only standalone far functions
  above the in-place variants section of the slot files support automatic
  growth.
* The development linker refreshes the program and calibration monitor sums
  and CRCs. Release builds preserve every published byte. The independent
  checksum checker reports program CRC differences on all three published
  X002 files and calibration CRC differences on X002 B25 and B30.

`make test-ms43x` exercises both paths, including recompilation without
matching hints, branch destinations inside the relocated functions, and
byte comparisons with every release. These checks establish layout and
reproducibility. They cannot establish equivalent execution timing.

### Simulator coverage

After the whole-function conversions, all eight development images ran
for 15 seconds in ms43sim v0.2.0 with the warm-idle model. Each ended with
the engine running and zero traps, watchdog resets or software resets.
All five X001 runs reported `SchedulerRunning`. All three X002 runs
reported `StayedInBoot`, as did the published X002 images. The simulator
could not recognise the X002 checkpoints and skipped the scheduler check.

The simulator's AsFlashedFull mode corrects checksums when loading each file.

In earlier tests with seven scripted drives per B30 pair, the X001 reference passed, while
the development program received incomplete verdicts. The simulator skips
some checks for unknown program builds. X002 also differs at four of the
seven boot checkpoints, so its boot classification is inconclusive even
on the published images. Both X002 B30 images exceeded the injector-duty
check under full load and reported a software reset at `0D:8430` during
key cycling. The traces differ between builds. Neither identical behavior
nor hardware suitability has been established.

## What is generated

The base target builds the 430069 layout with the stock linker and CI
placeholders in a temporary directory. The linker takes verified C instructions at
their original addresses or places a complete instruction sequence at a new
address. Placeholder assembly and placeholder tables never enter the result.
The local stock extraction directories are left alone.

| Release | Stock C bytes | MS43X C bytes | Erased bytes | Local program bytes | Calibration and tail |
|---|---:|---:|---:|---:|---:|
| MS43X001 | 254,354 | 64,956 | 77,107 | 62,335 | 65,536 |
| MS43X002 | 237,082 | 70,250 | 88,479 | 62,941 | 65,536 |

The MS43X column includes entire functions compiled with the variant
enabled, their generated switch tables and any embedded matching padding.
Consequently even an edit to a single condition can transfer a large
function from the stock column. The columns measure layout ownership.

`remaining.tsv` classifies each original C function by the producers now
occupying its address range. X001 has 1,120 ranges entirely backed by stock
C, 2 partially backed by stock C and 103 with no stock C left. X002 has
1,043, 2 and 180 respectively. These are counts of original intervals,
since the releases move functions and introduce new entry points. Both
versions have zero locally extracted bytes inside original C code ranges.
`local.tsv` identifies the original flash offset, length, compact file
offset and previous owner of every remaining locally extracted slice.

### C sources and layout

* `link/ms43x/common.variants` and the release-specific `.variants` file
  list the source address, MS43X entry address and source file. A dash
  binds a call to an entry supplied elsewhere. The compiler gets all
  bindings together so relocated calls and switch destinations are
  calculated in the same build. X001 uses 59 original-tree functions
  and X002 uses 69, including the 100 ms task with its fixed continuation.
* Keep register, branch and layout preferences in the optional `.ccplan`
  files. `cases=` lists priority tests for a sparse switch. `gap=` lists
  hex addresses and decimal byte lengths of unreachable padding, with
  an optional `n` for NOPs. The assembler verifies a non-fallthrough
  boundary before inserting padding and resolves labels afterward.
  A gap after the final far return reserves erased space in the same
  slot. The full-load function uses 606 bytes followed by 72 erased bytes.
  The development path ignores these preferences and can use that space
  for local register saves and restores.

* `src/ms43x/common`, `001`, `002` and `shared` contain the complete C
  functions and shared definitions. They include torque modes, the boost
  controller, target and arithmetic helpers, airflow averaging, lambda
  configuration, flex-fuel diagnostics, the extended logger and the X002
  warm-up corrections. The Python driver requests object bytes from
  c166cc. It does not rewrite the compiler's instruction stream.
* `tools/ms43x_blocks.py` runs the host C11 type check and preprocessor
  for the two fixed branches. The native compiler lowers the test and
  the transfer to a fixed address using the primitives in `abi.h`.
  An untaken branch falls through to the following stock instructions.
* `link/ms43x/*.reuse` specifies destination, stock source, byte count
  and original owner at the start of each reused sequence. The stock
  addresses and destinations are hexadecimal, lengths are decimal.
  The build checks instruction boundaries and verified C ownership. The
  same files identify small erased gaps. Both versions move 310 bytes of
  stock C, including 244 bytes in the continuation of the 100 ms task.
  Reuse preserves instruction bytes, including relative displacements.
  It does not retarget branches.

The compiler receives no release image or assembly listing.

## Release differences

The four torque routines have identical bytes. The fuel calculation uses
the same formula with a different argument load order. The MIL timer moves
from RAM 0x40507 to 0x406F3. The overboost check moves from 0x444CC to
0x444D6 and the target-selection call also moves. The compiled controller
grows from 430 to 440 bytes. Compare the two `controller.c` files to see the following changes.

* the controller mode moving from calibration offset 0x131F to 0x131D,
* four MAP history words seeded at low requested pressure and shifted after
  computing the derivative, with the order of the subtraction reversed,
* a reversed condition for accumulating the integral term, reuse of the
  RPM axis and signed comparisons that account for overflow,
* clamping the minimum command and scaling the final duty before output.

The X002 multiplier uses the upper three bits of the product's low word
where X001 shifts that word left by 15. The source preserves both results.
The X002 flex-fuel diagnostic and substitute constants move from calibration
offsets 0x0A0C–0x0A14 to 0x1347–0x134F. The extended logger adds three
status bits and changes bytes 0x3E–0x40 of the reply. The logger function
grows from 610 to 630 bytes. X002 also blends the warm-up and wall-film
corrections and reads the period of output compare channel 29 from RAM.

## Remaining work

The checked-in maps partition the first 448 KiB into half-open regions.
`C` takes stock C text at its original location, `R` takes explicitly mapped
stock C, `X` takes MS43X C functions or blocks, `F` emits erased
flash and `L` consumes only the corresponding bytes from a compact local
file. The last 64 KiB are stored separately per variant. Every output starts
empty and each range has exactly one producer. A failed C match cannot
fall back to input bytes. The first build checks every byte against all
release files. Subsequent builds check the same release catalog.

| Stock classification of local ranges | X001 bytes | X002 bytes |
|---|---:|---:|
| Application and boot assembly | 46,392 | 46,222 |
| Regions occupied by stock C functions | 0 | 0 |
| Tables, vectors and reserved data | 12,545 | 12,545 |
| Former gaps | 3,398 | 4,174 |

Remaining local sections contain stock assembly-only routines, tables,
vectors, boot data and code or data placed in former gaps. Their total
size includes data and cannot be used as a count of missing instructions.
After porting another range, run `make ms43x-base` followed by
`python3 tools/ms43x.py 001 --review-map`. Review `proposed.map` in the
version cache against the tracked map. Automatic in-place matching takes
complete functions or runs of at least 24 matching instruction bytes in
changed functions. Shorter runs and shifted sequences require explicit
entries in the reuse file. Use `002` for the second release. A normal build
never regenerates the map. Run `make test-ms43x` before accepting new ranges.
