# OptiMind — Compilation Track: Complete To-Do List

Everything that belongs to Track A (per `COMPILATION_VS_ML.md`): environment
setup, the Compile & Benchmark Engine, the Feature Extractor, and the
compiler-orchestration side of the Training Data Generator. ML modules
(Prediction Model, Explainability) and the Integration layer (Dashboard,
end-to-end testing) are tracked separately — this document is Track A only.

**Legend:** `[ ]` not started · `[~]` in progress · `[x]` done

---

## Dependency order

```mermaid
flowchart TD
    M0["Module 0<br/>Environment & Setup"] --> M1["Module 1<br/>Compile & Benchmark Engine"]
    M0 --> M2["Module 2<br/>Feature Extractor"]
    M1 --> M3["Module 3<br/>Training Data Generator"]
    M2 --> M3
```

Modules 1 and 2 don't strictly depend on each other's *output*, but build
Module 1 first regardless — it exercises the toolchain the hardest, so any
environment problems surface there instead of three modules from now.

---

## Module 0 — Environment & Project Setup

**Task 1 — Install the LLVM/Clang toolchain**
- [X] Run the install command for your OS
- [X] Confirm `clang --version` and `opt --version` print without error
- [X] Write the exact LLVM version down somewhere durable — you'll cross-check pass names against it repeatedly later
>
```shell
sucheendra@Suchee-laptop:~/Desktop/optimind$ clang --version
Ubuntu clang version 21.1.8 (6ubuntu1)
Target: x86_64-pc-linux-gnu
Thread model: posix
InstalledDir: /usr/lib/llvm-21/bin

sucheendra@Suchee-laptop:~/Desktop/optimind$ opt --version
Ubuntu LLVM version 21.1.8
  Optimized build.
  Default target: x86_64-pc-linux-gnu
  Host CPU: znver3
sucheendra@Suchee-laptop:~/Desktop/optimind$ 
```


**Task 2 — Confirm the toolchain works end-to-end**
- [X] Write a trivial `sample.c` (here clang does  some of the optimizations , so had to use a different flags while getting the llvm for the same)
- [X] `clang -S -emit-llvm sample.c -o sample.ll` — open the file, read real IR at least once
- ` clang -O0 -Xclang -disable-O0-optnone -S -emit-llvm sample.c -o sample.ll`
- Above code is the modified version used to see some of the differences 
- [X] `opt -passes=mem2reg -S sample.ll -o sample_opt.ll` — confirm it runs clean
- [X] Diff `sample.ll` against `sample_opt.ll` to see exactly what one pass changes

**Task 3 — Python environment**
- [X] `python3 -m venv venv` and activate it
- [X] `pip install llvmlite scikit-learn pandas numpy flask joblib`
- [X] `python -c "import llvmlite; print(llvmlite.__version__)"` — confirm it imports cleanly now, since version mismatches with your installed LLVM are the most likely early failure point

**Task 4 — Build a real test-program set**
- [ ] Write or collect 3–4 small C programs of clearly different shapes: one loop-heavy, one branch-heavy, one arithmetic-heavy, one plain/mixed
- [ ] Confirm every one compiles cleanly with plain `clang -O2` before any OptiMind code touches them
- [ ] Keep these in a `test_programs/` folder — every module below reuses this same set for its own validation step

**Task 5 — Repo skeleton**
- [ ] Create `engine/`, `extractor/`, `training/`, `model/`, `explain/`, `dashboard/`
- [ ] `git init`, add a `.gitignore` excluding `venv/`, `__pycache__/`, `*.pkl`, `dataset.csv`

**Deliverables:** a working toolchain, a Python venv with all dependencies, a reusable `test_programs/` set, and the repo skeleton.

**Definition of done:** you can compile, emit IR, and run one pass manually from the command line without looking anything up.

---

## Module 1 — Compile & Benchmark Engine

**Task 1 — Baseline compile (no custom passes yet)**
- [ ] Function that compiles a source file with `-O2` via `subprocess`
- [ ] Same for `-O3`
- [ ] Run manually on one test program, confirm two real binaries come out

**Task 2 — Add timing**
- [ ] Helper that runs a binary N times, records wall-clock time per run
- [ ] Compute the **median** across runs, not the mean
- [ ] Print O2 and O3 times for your test program — sanity check they're non-zero and in a sane range relative to each other

**Task 3 — Add the custom pass-sequence path**
- [ ] Emit IR via `clang -S -emit-llvm`
- [ ] Run `opt -passes=<sequence>` on that IR
- [ ] Compile the resulting IR into a binary
- [ ] Time it the same way as O2/O3
- [ ] Test with a trivial single-pass sequence (`["mem2reg"]`) before anything longer

**Task 4 — Final function shape**
- [ ] Combine into `compile_and_time(source_path, pass_sequence=None, runs=5)`
- [ ] Return exactly `{predicted_time, o2_time, o3_time, speedup_vs_o2}`

**Task 5 — Error handling**
- [ ] Pass a fake pass name (`"not_a_real_pass"`), confirm `{"error": ...}` comes back instead of a crash
- [ ] Add explicit timeouts to every `subprocess` call
- [ ] Re-test the bad-pass-name case with timeouts in place

**Task 6 — Validate against the full test set**
- [ ] Run on all 3–4 test programs from Module 0
- [ ] Confirm `speedup_vs_o2` returns a real number for at least one program on a simple sequence

**Deliverables:** `engine/compile_benchmark.py` with `compile_and_time()`.

**Definition of done:** Task 6 passes cleanly on every test program — every other module in this track calls this function and inherits any bug left unfixed here.

---

## Module 2 — Feature Extractor

**Task 1 — IR text extraction**
- [ ] Function that shells out to `clang -S -emit-llvm ... -o -` and captures stdout
- [ ] Confirm it returns non-empty IR text for a test program
- [ ] Deliberately break a source file, confirm the compile failure is visible (don't swallow it silently)

**Task 2 — Get `llvmlite` parsing working in isolation**
- [ ] Call `llvm.initialize()` / `initialize_native_target()` / `initialize_native_asmprinter()` once at module load
- [ ] Parse a small **hand-written** IR string first (bypassing clang entirely) to confirm `llvmlite` itself works before layering anything on top
- [ ] Then parse real IR text produced by Task 1

**Task 3 — Basic structural counts**
- [ ] Iterate `mod.functions`, skip `is_declaration` entries
- [ ] Count `num_functions`
- [ ] Count `num_basic_blocks` across all functions
- [ ] Count `num_instructions` across all blocks
- [ ] Print these three raw counts for every test program — eyeball whether they look plausible

**Task 4 — Instruction-mix features**
- [ ] Define the `ARITH_OPS` / `MEM_OPS` / `CONTROL_OPS` opcode sets
- [ ] Tally counts per category while walking instructions
- [ ] Compute the three fractions, guarding against divide-by-zero on empty functions
- [ ] Sanity check: your arithmetic-heavy test program should show a visibly higher `instr_mix_arith` than your branch-heavy one — if not, something's wrong before you go further

**Task 5 — Branch density**
- [ ] Count `br` opcodes specifically (separate from the broader control tally)
- [ ] Compute `branch_density = branch_count / total_instructions`
- [ ] Sanity check against the branch-heavy test program

**Task 6 — Loop depth approximation (the trickiest piece)**
- [ ] Implement a simple per-function back-edge counter (a branch targeting a block that dominates it) as a first pass — it only needs to distinguish "has loops" from "doesn't" at first, not compute exact nesting depth
- [ ] Test against one program with a nested loop and one with none — confirm the numbers differ in the right direction
- [ ] Comment this clearly as an approximation in the code, and note it later in your limitations write-up

**Task 7 — Final function shape**
- [ ] Combine everything into `extract_fingerprint(source_path) -> dict`
- [ ] Confirm the returned dict has exactly the 8 keys from the design doc, all as floats

**Task 8 — Error handling**
- [ ] Confirm a deliberately broken `.c` file raises a clear exception — this module fails loudly by design, unlike the Engine, since a silently-wrong fingerprint would corrupt training data downstream

**Task 9 — Validate against the full test set**
- [ ] Run `extract_fingerprint` on all 3–4 test programs
- [ ] Print each fingerprint, confirm the numbers differentiate the programs the way you'd expect

**Deliverables:** `extractor/fingerprint.py` with `extract_fingerprint()`.

**Definition of done:** fingerprints for every test program look sane by eye, and a broken source file raises instead of returning garbage.

---

## Module 3 — Training Data Generator (compiler-orchestration side)

**Task 1 — Define and verify the pass pool**
- [ ] Run `opt --print-passes`, grep for candidate names
- [ ] Build `PASS_POOL` (15–25 entries) from only names you've actually confirmed exist
- [ ] Write a tiny smoke-test: run each pass in `PASS_POOL` individually against one test program through Module 1's engine, confirm none error out alone

**Task 2 — Implement `greedy_search()`**
- [ ] Outer loop, up to `max_length` iterations
- [ ] Inner loop: try appending each remaining pass, call `compile_and_time` per candidate
- [ ] Pick the best-improving candidate, compare against current best time
- [ ] Implement the stop condition (no improvement, or `max_length` reached)
- [ ] Test on **one** program first — print the sequence it converges to. Does it look reasonable (not empty, not the entire pool)?

**Task 3 — Gather the benchmark file list**
- [ ] `os.walk` logic to collect every `.c` file under the benchmark directory
- [ ] Tag each file with its "family" (parent folder name) — needed later for grouped cross-validation
- [ ] Print the file count and family breakdown, confirm it matches what you expect from your benchmark suites

**Task 4 — Wire up `generate_dataset()`**
- [ ] For each file: `extract_fingerprint` → `greedy_search` → assemble one row
- [ ] Write the header row (family + 8 feature names + `best_sequence` + `best_time`) if the output CSV doesn't exist yet
- [ ] Append and flush after **every** row — incremental writes are non-negotiable given how slow this step is
- [ ] Add a progress print (`[12/60] processing X`)

**Task 5 — Dry run on a small subset**
- [ ] Point `generate_dataset` at a folder with just 3–4 files, not the full benchmark set
- [ ] Time how long those take, extrapolate to the full set
- [ ] If the extrapolation is unreasonable, cut `max_length` or shrink `PASS_POOL` now, before the full run

**Task 6 — Full run**
- [ ] Kick off the full run — expect this to take a while, run it unattended
- [ ] Periodically check the CSV is growing with sane values (non-empty sequences, plausible times)
- [ ] After completion, spot-check a handful of rows by manually re-running `compile_and_time` on that program + sequence and confirming the time roughly matches what's logged

**Deliverables:** `training/generate_data.py`, and the generated `training/data/dataset.csv`.

**Definition of done:** `dataset.csv` has one row per benchmark program, no empty or error rows, and the `family` column is populated correctly.

---

## Compilation Track — Complete When

- [ ] Module 0 setup verified
- [ ] Module 1 passes its Definition of Done on every test program
- [ ] Module 2 passes its Definition of Done on every test program
- [ ] Module 3 has produced a full, spot-checked `dataset.csv`

At that point, `dataset.csv` is the handoff artifact to Track B (ML) — the
Prediction Model in Module 4 starts from this file.