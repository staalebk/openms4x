# MS43X release reconstruction

This is a fixed-layout, partial C reconstruction of the [MS43X releases](https://github.com/ms4x-net/MS43X-Custom-Firmware).
It reproduces the published 512 KiB files, including their boot, identification
and calibration regions. It still requires local release sections. No firmware
bytes, vehicle maps or release assembly listings are checked in.

## Build

Initialize the usual openms4x submodule and put the release repository next to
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
placeholders in a temporary directory. The verified C text is used at its
original addresses. Placeholder assembly and placeholder tables never enter
the result. The local stock extraction directories are left alone.

| Release | Stock C bytes | MS43X C bytes | Erased bytes | Local program bytes | Calibration and tail |
|---|---:|---:|---:|---:|---:|
| MS43X001 | 289,132 | 1,072 | 77,397 | 91,151 | 65,536 |
| MS43X002 | 271,808 | 1,082 | 88,917 | 96,945 | 65,536 |

MS43X001 reuses 1,120 complete stock C functions and parts of 35 others.
MS43X002 reuses 1,043 complete functions and parts of 38. Respectively,
70 and 144 stock C intervals have no reused stock C text. These counts
describe the stock layout, not the number of new functions in the release.
`remaining.tsv` beside the images lists affected stock objects and source
files. New code also occupies former gaps, so use the range map for the
complete inventory. `local.tsv` lists the original flash offset, length,
offset in `unported.bin`, and intersecting stock object for every local slice.
Stock names describe the previous use of a region, even when MS43X has
repurposed it.

The C sources under `src/ms43x/` implement the torque mode dispatcher,
launch control, no-lift shift, rolling anti-lag, the boost scheduler, PWM
controller and clamp, overboost protection, fuel constant calculation and
MIL warning. The matching pass in `tools/ms43x_cc.py` adapts c166cc's
register allocation, instruction selection and call scheduling to the
release convention before encoding. This pass is specific to these routines.
It uses the repository's C166 encoder and does not read the release binaries
or the upstream assembly listings. The linked bytes, rather than the
listings, are the reference for branch conditions and call targets.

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

The released X002 code applies the final scaling even though it is missing
from the standalone controller listing. Arithmetic, table and target-selection
helpers called at fixed addresses still require the linked program around them.

## Remaining work

The checked-in maps partition the first 448 KiB into half-open regions.
`C` takes stock C text, `X` takes complete MS43X C units, `F` emits erased
flash and `L` consumes only the corresponding bytes from a compact local
file. The last 64 KiB are stored separately per variant. Every output starts
empty and each range has exactly one producer. A failed C match cannot
fall back to input bytes. The first build checks every byte against all
release files. Subsequent builds check the same release catalog.

| Stock classification of local ranges | X001 bytes | X002 bytes |
|---|---:|---:|
| Application and boot assembly | 46,392 | 46,222 |
| Regions occupied by stock C functions | 28,752 | 33,940 |
| Tables, vectors and reserved data | 12,609 | 12,609 |
| Former gaps | 3,398 | 4,174 |

The largest remaining tasks are the changed load and injection paths, table
lookups and associated data, custom diagnostics and communication, and the
stock assembly-only routines, vectors and boot data. The local regions mix
code and data. Their size is not a count of missing instructions. Port one
bounded routine at a time, bind its address and size in the C build, then
run `python3 tools/ms43x.py 001 --review-map` after `make ms43x-base`.
Inspect `proposed.map` in the version cache against the tracked map before
adopting it. The planner considers only verified C text, retaining short
whole functions or runs of at least 24 matching bytes at stock instruction
boundaries inside changed functions. Use `002` in place of `001` for X002.
A normal build never regenerates the map. Run `make test-ms43x` before accepting any new ranges.
