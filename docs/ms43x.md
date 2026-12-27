# MS43X release reconstruction

This is a fixed-layout, partial C reconstruction of the [MS43X releases](https://github.com/ms4x-net/MS43X-Custom-Firmware).
It reproduces the published 512 KiB files, including their boot, identification
and calibration regions. It still requires local release sections. No firmware
bytes, vehicle maps or release assembly listings are checked in.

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

## What is generated

The base target builds the 430069 layout with the stock linker and CI
placeholders in a temporary directory. The linker takes verified C instructions at
their original addresses or places a complete instruction sequence at a new
address. Placeholder assembly and placeholder tables never enter the result.
The local stock extraction directories are left alone.

| Release | Stock C bytes | MS43X C bytes | Erased bytes | Local program bytes | Calibration and tail |
|---|---:|---:|---:|---:|---:|
| MS43X001 | 313,876 | 5,008 | 77,469 | 62,399 | 65,536 |
| MS43X002 | 300,318 | 6,396 | 89,033 | 63,005 | 65,536 |

`remaining.tsv` classifies each original C function by the producers now
occupying its address range. X001 has 1,120 ranges entirely backed by stock
C, 59 partially backed by stock C and 46 with no stock C left. X002 has
1,043, 68 and 114 respectively. These are counts of original intervals,
since the releases move functions and introduce new entry points. Both
versions have zero locally extracted bytes inside original C code ranges.
`local.tsv` identifies the original flash offset, length, compact file
offset and previous owner of every remaining locally extracted slice.

### C sources and layout

* `src/ms43x/common`, `001`, `002` and `shared` contain the complete C
  functions and shared definitions. They include torque modes, the boost
  controller, target and arithmetic helpers, airflow averaging, lambda
  configuration, flex-fuel diagnostics, the extended logger and the X002
  warm-up corrections. `tools/ms43x_cc.py` adjusts c166cc register allocation
  and scheduling to match the release calling conventions.
* `src/ms43x/blocks` contains edits inside functions where registers,
  flags and the caller's stack are already live. These include the load
  model, ignition and injection paths, scheduler, diagnostic dispatch and
  output interrupts. `BLOCK` binds an entry to its flash offset. A closing
  brace falls through into adjacent code. An explicit return exits the
  current far call. A resume operation transfers to another fixed address
  without changing the frame. Control can also enter from outside a block,
  including at a statement after a jump.
* `tools/ms43x_blocks.py` type-checks these fragments with the host compiler,
  then compiles a restricted, line-oriented C subset with fixed registers
  and target intrinsics from `abi.h`. Keep one statement per line. The
  fragments depend on the C166 environment and cannot run as standalone
  host functions. Both C paths use the existing instruction encoder.
* `link/ms43x/*.reuse` specifies destination, stock source, byte count
  and original owner at the start of each reused sequence. The stock
  addresses and destinations are hexadecimal, lengths are decimal.
  The build checks instruction boundaries and verified C ownership. The
  same files identify small erased gaps. X001 moves 24,330 bytes and
  X002 moves 27,998 bytes. Additional short in-place C runs account for
  414 and 512 bytes respectively. Reuse preserves instruction bytes,
  including relative displacements. It does not retarget branches.

Neither compiler takes a release image or assembly listing as input.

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
| Tables, vectors and reserved data | 12,609 | 12,609 |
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
