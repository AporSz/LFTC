# Detailed Code-Aside Walkthrough of `hw8/testing/`

This guide walks through every file inside `hw8/testing/` with the exact code alongside clear explanations of **what each function does** and **why it was designed that way**.

---

## How All Testing Files Fit Together

```mermaid
flowchart LR
    GEN["generate_large_dsl.py"] -->|"FULL_COVERAGE + flat_10k"| CY["compare_yacc.py (R3.2)"]
    GEN -->|"Track A flat + Track B structured"| BR["benchmark_r3.py (R3.3 & R3.4)"]
    CO["compare_outputs.py (R2)"] -->|"gcc -Werror"| CP["c_parser (genAI/main.c)"]
    CO -->|"imports"| PY["hw8/main.py (Python LL(1))"]
    CY -->|"compiles in /tmp"| SCAN["g2_scanner (g2_lexer.c)"]
    CY -->|"compiles in /tmp"| CP
    CY -->|"compiles in /tmp"| YP["hw8_parser (y.tab.c + lex.yy.c)"]
    CY -->|"writes"| J1["r3_behavioral_results.json"]
    BR -->|"compiles & times in /tmp"| SCAN
    BR -->|"compiles & times in /tmp"| CP
    BR -->|"compiles & times in /tmp"| YP
    BR -->|"saves 10k sample"| SL["sample_large/ (.dsl, PIF, ST)"]
    BR -->|"writes"| J2["r3_benchmark_results.json"]
```

> [!NOTE]
> Every script compiles binaries and writes temporary test outputs inside a fresh `/tmp/...` directory (`tempfile.TemporaryDirectory`), so running any script **never modifies** checked-in C sources, grammars, or CSV outputs.

---

## 1. [compare_outputs.py](compare_outputs.py) — Requirement 2 (Python vs. GenAI C)

**Role:** Written by AporSz for **Requirement 2**. Proves that the GenAI-translated C parser (`genAI/main.c`) produces the **exact same production sequence and Father/Right-Sibling parse tree** as the original Python LL(1) parser (`hw8/main.py`).

### Key Code Blocks Explained

#### 1.1 Strict Compilation ([compare_outputs.py](compare_outputs.py#L265-L287))
```python
def compile_c_parser(binary):
    command = [
        "gcc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
        str(C_SOURCE), "-o", str(binary),
    ]
    result = subprocess.run(command, text=True, capture_output=True, check=False)
    if result.returncode == 0:
        print("PASS C parser compilation: no warnings")
        return True
```
- `-Werror` turns **any** compiler warning into a hard failure—guaranteeing `genAI/main.c` builds with zero warnings under strict ISO C11.

#### 1.2 Isolated Fixtures & Synthetic Simple PIF ([compare_outputs.py](compare_outputs.py#L235-L262))
```python
def prepare_fixtures(test_root):
    input_root = test_root / "hw8"
    c_output_dir = input_root / "genAI"
    input_root.mkdir(parents=True)
    c_output_dir.mkdir()
    for filename in ("g1.txt", "g2.txt", "g3.txt", "input_for_g1.txt", "PIF.csv", "PIF_bad.csv"):
        shutil.copy2(HW8_DIR / filename, input_root / filename)
```
- Mirrors `hw8/` and `hw8/genAI/` inside a temp folder because `genAI/main.c`'s `resolve_run_paths()` looks for `hw8/g2.txt` and writes CSVs into `hw8/genAI/`.
- Also synthesizes a minimal 3-token `PIF_simple.csv` for `x = 10` (`id`, `=`, `number`).

#### 1.3 Row-by-Row Differential Comparison ([compare_outputs.py](compare_outputs.py#L96-L123) & [L134-L193](compare_outputs.py#L134-L193))
```python
def compare_rows(label, python_rows, c_rows):
    matching = sum(
        python_row == c_row
        for python_row, c_row in zip(python_rows, c_rows)
    )
    total = max(len(python_rows), len(c_rows))
    if python_rows == c_rows:
        print(f"PASS {label}: {matching} out of {total} rows match")
        return True
```
- Runs both the compiled C binary and the imported Python parser (`python_result()`) on the exact same input, then compares every `(Order, Production Number)` row and every `(Index, Symbol, Father Index, Right Sibling Index)` row.
- If anything differs, it pinpoints the first mismatching row.

#### 1.4 Negative Tests ([compare_outputs.py](compare_outputs.py#L196-L232))
```python
if result.returncode == 0:
    print(f"FAIL {name}: invalid input was accepted")
    return False
if expected_message not in output: ...
if any((output_dir / filename).exists() for filename in (...)):
    print(f"FAIL {name}: parser wrote output files for invalid input")
    return False
```
- Verifies that `g3` (`Undefined nonterminal: <load>`) and `PIF_bad.csv` (`No parse-table entry`) exit non-zero, print a meaningful diagnostic, and **do not emit partial CSV files**.

---

## 2. [generate_large_dsl.py](generate_large_dsl.py) — Mini-DSL Program Generator

**Role:** Generates valid image-processing Mini-DSL (`g2.txt`) source programs used by both `compare_yacc.py` and `benchmark_r3.py`. Can also be run standalone from the CLI (`python3 generate_large_dsl.py --mode blocked --statements 10000 -o out.dsl`).

### Why Two Lexer Constraints Matter Here
1. **No underscores in identifiers:** Both `professional yacc/lexer.l` (`[A-Za-z][A-Za-z0-9]*`) and `hw6/lexer.l` forbid `_`, so every generated name is alphanumeric (`bufA`, `pB`, `stage0`).
2. **Small fixed symbol pool:** `g2_lexer.c` scans its symbol table linearly ($O(S^2)$) and `lex.yy.c` caps `ST Index <= 1,000,000`. Reusing ~24–43 identifiers/numbers keeps scanning fast even at 200,000 statements.

### Key Code Blocks Explained

#### 2.1 100% Grammar Coverage Program ([generate_large_dsl.py](generate_large_dsl.py#L22-L70))
```python
FULL_COVERAGE_PROGRAM = """\
image img[1080, 1920]
array hist[256]
pixel rgb[255, 128, 0]          # 3-component <pixel_init_tail> -> "]"
pixel rgba[10, 20, 30, 255]     # 4-component <pixel_init_tail> -> "," <index> "]"
load(img, "input.png")

function zeroParams() { x = 1 } # 0 params, no return (<return_opt> -> epsilon)
function blend(a, b, c) {       # multi-param, arithmetic + - * / (), all 6 comp_op, all 4 logical_op
    res = (a + b - c) * 2 / 1
    if a == b and b != c or a < b && b <= c || a > 0 and c >= 1 { ... } else { ... }
    if a == 0 { res = 0 }       # <else_opt> -> epsilon
    return res                  # <return_value> -> <expression>
}
function logOnly(v) { hist[0] = v; return void }  # <return_value> -> "void"
...
img[(1 + 2)][0] = rgb           # parenthesized <index>, 2D assignment
for i in hist.size { ... }      # <index_id_tail> -> "." "size"
"""
```
- Carefully crafted so **every single one of the 87 productions** in `hw8/g2.txt` fires at least once, including both `&&`/`||` and `and`/`or` so `compare_yacc.py` can catch Yacc folding them.

#### 2.2 Flat Generator — Track A ([generate_large_dsl.py](generate_large_dsl.py#L88-L118))
```python
SIMPLE_STATEMENT_TEMPLATES = (
    "x = a + b * 2 - c / 1",
    "y = (x + 1) * (a - b)",
    "bufA[i] = x",
    "img[i][j] = pB",
    "pixel pA[10, 20, 30]",
    "pixel pB[10, 20, 30, 255]",
    "y = blend(a, b)",
    "z = img[i][j]",
)

def generate_flat(num_statements: int) -> str:
    lines = ["image img[1080, 1920]", 'load(img, "in.png")', "array bufA[256]"]
    body_count = max(0, num_statements - 4) if num_statements >= 4 else 0
    for idx in range(body_count):
        lines.append(SIMPLE_STATEMENT_TEMPLATES[idx % len(SIMPLE_STATEMENT_TEMPLATES)])
    if num_statements >= 4:
        lines.append('save(img, "out.png")')
    return "\n".join(lines) + "\n"
```
- Produces **exact** `num_statements` top-level statements with zero block nesting.
- Because both grammars define `<statements> ::= <statement> <statements> | epsilon` (right-recursive), this directly stress-tests:
  - `genAI/main.c`'s ancestor walk ($O(N^2)$ as depth grows with $N$).
  - Bison's LALR(1) shift stack (hits `YYMAXDEPTH = 10000` at 10,000 flat statements).

#### 2.3 Hierarchical Structured Generator — Track B ([generate_large_dsl.py](generate_large_dsl.py#L121-L192))
```python
def generate_blocked(num_statements: int, block_size: int = 50, blocks_per_func: int = 40) -> str:
    ...
    while remaining > 0:
        fname = f"stage{func_idx % 16}"
        lines.append(f"function {fname}(a, b, c) {{")
        remaining -= 1
        blocks_in_this_func = 0
        while remaining > 0 and blocks_in_this_func < blocks_per_func:
            inner = min(block_size, max(0, remaining - 1))
            kind = block_idx % 3  # rotates: for bufA.size, if/else, for img
            ...
```
- Organizes statements into a realistic 3-level hierarchy: **functions** (`stage0`..`stage15`) → up to **40 `for`/`if` blocks** → **50 inner statements**.
- Even at **200,000 statements** (~100 top-level functions × 40 blocks × 50 statements), maximum statement-list depth stays bounded around ~150—keeping Bison far below `YYMAXDEPTH = 10000` and eliminating `genAI/main.c`'s quadratic blowup so both parsers scale linearly.

---

## 3. [compare_yacc.py](compare_yacc.py) — Requirement 3.2 (13-Case Behavioral Suite)

**Role:** Compiles the GenAI C parser, the Yacc/Bison parser, and the Flex DSL scanner, then runs 13 targeted behavioral tests. For every case accepted by both parsers, it also compares their parse-tree CSV rows exactly and saves the results to `r3_behavioral_results.json`.

### Key Code Blocks Explained

#### 3.1 Compiling All 3 Binaries ([compare_yacc.py](compare_yacc.py#L61-L98))
```python
builds = [
    ("GenAI C parser",    ["gcc", "-O2", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", ...]),
    ("Yacc/Bison parser", ["gcc", "-O2", "-D_POSIX_C_SOURCE=200809L", "-DHW8_PARSE_TREE_OPERATORS", ...]),
    ("Flex g2 scanner",   ["gcc", "-O2", "-D_POSIX_C_SOURCE=200809L", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", ...]),
]
```
- Compiles `genAI/main.c` with `-Werror` (strict zero-warning check). The Yacc build uses `-D_POSIX_C_SOURCE=200809L` (for POSIX `getline()` / `strdup()`) and `-DHW8_PARSE_TREE_OPERATORS` so the parse-tree CSV retains the original `&&`/`||` spelling.

#### 3.2 Scanning DSL Source & Counting Wrapper Tokens ([compare_yacc.py](compare_yacc.py#L101-L125))
```python
def count_pif_stats(pif_path: Path) -> tuple[int, int]:
    """Return (total_tokens, wrapper_tokens) where wrapper_tokens are id/number/string."""
    total = wrappers = 0
    with pif_path.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            cat = row.get("Token/Category", "")
            if not cat:
                continue
            total += 1
            if cat in ("id", "number", "string"):
                wrappers += 1
    return total, wrappers
```
- `scan_dsl()` runs `g2_scanner` to turn any DSL string into matching `PIF.csv` + `ST.csv` files so both parsers receive the exact same token stream.
- `count_pif_stats()` counts how many `id`, `number`, and `string` tokens exist—because `g2.txt` wraps each of those in a 1-symbol production (`<id> ::= id`, `<number> ::= number`, `<string> ::= string`), while `parser.y` uses `ID`/`NUMBER`/`STRING` directly.

#### 3.3 Running Both Parsers & Capturing Outputs ([compare_yacc.py](compare_yacc.py#L128-L178))
```python
def run_genai(genai_bin: Path, env_root: Path, pif_path: Path) -> dict:
    # Clears previous CSVs, runs `./c_parser g2 <pif>`, reads productions_g2.csv & parse_tree_g2.csv
    ...
def run_yacc(yacc_bin: Path, pif_path: Path, st_path: Path, tree_csv: Path) -> dict:
    # Runs `./hw8_parser --pif <pif> <st>`, parses every numbered trace line "^(\d+)\.\s+(.+)$"
    # Reads parse_tree_g2.csv beside the executable and validates its CSV header
```
- Captures exit code, runtime, stderr, production/reduction counts, head/tail traces, parse-tree node counts for both parsers, and `logical_op` traces (Yacc).
- On successful parses, compares all parse-tree CSV rows as `(Index, Symbol, Father Index, Right Sibling Index)` tuples. The GenAI and Yacc headers must also match the expected schema. A missing CSV or any differing row fails the case.
- Yacc does not write a production-sequence CSV, so the suite checks its reduction count against the GenAI production count after subtracting the `id`, `number`, and `string` wrapper tokens.

#### 3.4 The Core Verification & Invariant Engine ([compare_yacc.py](compare_yacc.py#L202-L246))
```python
invariant_ok = None
parse_tree_csv_match = None
if g["accepted"] and y["accepted"]:
    invariant_ok = (g["production_count"] - wrappers) == y["reduction_count"]
    parse_tree_csv_match = (
        g["parse_tree_rows"] is not None
        and g["parse_tree_rows"] == y["parse_tree_rows"]
    )

coverage_missing: list[int] = []
if check_full_coverage:
    coverage_missing = sorted(set(range(1, 88)) - set(g["unique_productions"]))

ok = (
    g["accepted"] == expect_genai
    and y["accepted"] == expect_yacc
    and (invariant_ok is not False)
    and (parse_tree_csv_match is not False)
    and (not coverage_missing)
)
```
- The reduction-count invariant is a structural consistency check; the parse-tree CSV comparison is the direct row-by-row output comparison.
- On `V3_full_coverage`, asserts `set(range(1, 88)) - set(g["unique_productions"]) == []` (0 missing out of 87 productions!).

#### 3.5 The 13 Test Cases ([compare_yacc.py](compare_yacc.py#L273-L395))
| Group | IDs | What They Test |
| :--- | :--- | :--- |
| **Valid (4)** | `V1`–`V4` | Standard `PIF.csv`, minimal `x = 10`, full 87/87 coverage (incl. `&&`/`||`), empty header-only PIF |
| **Invalid (6)** | `N1`–`N6` | `PIF_bad.csv` (blank line 15 divergence) + 5 clean syntax errors (`x 10`, unclosed `{`, missing `,` in `load`, unary `+`, orphan `else`) |
| **ST Divergence (2)** | `D1`–`D2` | Missing ST index (`99`) and operator `=` with ST index `0` instead of `-1` (GenAI accepts; Yacc rejects) |
| **Stress (1)** | `S1` | Flat 10,000-statement program (GenAI accepts slowly; Yacc fails with `Syntax error: memory exhausted`) |

---

## 4. [benchmark_r3.py](benchmark_r3.py) — Requirement 3.3 & 3.4 Benchmark Suite

**Role:** Measures **compilation time**, **binary size**, **execution time** (Track A flat + Track B structured up to 200k statements), **peak memory (RSS)**, and **LOC/SLOC** in native Linux `/tmp` (ext4), saving everything to `r3_benchmark_results.json` and exporting the 10k sample to `sample_large/`.

### Key Code Blocks Explained

#### 4.1 High-Resolution Timing & Peak Memory ([benchmark_r3.py](benchmark_r3.py#L53-L133))
```python
def timed_run(cmd, cwd=None, stdout_target=None):
    # Redirects stdout either to a real disk file (Path) or subprocess.DEVNULL
    t0 = time.perf_counter()
    proc = subprocess.run(cmd, cwd=cwd, stdout=stdout_handle, stderr=subprocess.PIPE, check=False)
    elapsed = time.perf_counter() - t0
    return proc.returncode, elapsed, ...

def measure_peak_rss_kb(cmd, cwd=None, stdout_target="/dev/null"):
    if Path("/usr/bin/time").is_file():
        # Use GNU time -v and parse its maximum-RSS report
        ...
    else:
        # Measure the isolated child with resource.RUSAGE_CHILDREN
        ...
```
- `stats()` computes `median`, `mean`, `min`, `max`, and `stdev` across repeated runs (reporting median avoids single-run OS scheduling spikes).
- `measure_peak_rss_kb()` uses GNU `/usr/bin/time -v` when installed; otherwise it runs the target in an isolated Python worker and reads that child's `resource.RUSAGE_CHILDREN` peak RSS and CPU usage. This fallback avoids failing on Linux installations that omit `/usr/bin/time`.

#### 4.2 Compilation Benchmark & Binary Sizes ([benchmark_r3.py](benchmark_r3.py#L135-L241))
```python
targets = {
    "genai_O2":        ["gcc", "-O2", ..., "main.c", "-o", "c_parser_O2"],
    "yacc_full_O2":    ["gcc", "-O2", ..., "y.tab.c", "lex.yy.c", "-o", "hw8_parser_O2"],
    "genai_O0":        ["gcc", "-O0", ..., "main.c", "-o", "c_parser_O0"],
    "yacc_full_O0":    ["gcc", "-O0", ..., "y.tab.c", "lex.yy.c", "-o", "hw8_parser_O0"],
    "genai_obj_O2":    ["gcc", "-O2", ..., "-c", "main.c", "-o", "main.o"],
    "yacc_tab_obj_O2": ["gcc", "-O2", ..., "-c", "y.tab.c", "-o", "y.tab.o"],
    "yacc_lex_obj_O2": ["gcc", "-O2", ..., "-c", "lex.yy.c", "-o", "lex.yy.o"],
}
```
- Copies all C sources into `/tmp` first (zero Windows/WSL 9P filesystem latency), runs **1 warmup** compile per target (primes page cache), then times **5 consecutive runs**.
- The `-O0` + per-object `-c` breakdown is what proved *why* Yacc compiles faster at `-O2`: `y.tab.o` is `0.37s` (static tables) vs. `main.o`'s `1.68s` (optimizer work on procedural functions).
- Also copies both `-O2` binaries and runs `strip` to compare unstripped vs. stripped sizes (`~39 KB` each).

#### 4.3 Exact LOC & SLOC Counter ([benchmark_r3.py](benchmark_r3.py#L244-L321))
```python
wc_proc = subprocess.run(["wc", "-l", str(path)], text=True, capture_output=True, check=True)
wc_lines = int(wc_proc.stdout.strip().split()[0])
total_lines = len(text.splitlines())
nonblank = sum(1 for l in text.splitlines() if l.strip())
sloc = strip_c_comments_sloc(text) if kind == "c" else strip_py_sloc(text)
```
- Runs real Linux `wc -l` (as recommended in `Lab8_Compare_short.txt`) **and** computes `total_lines`, `nonblank_lines`, and comment-stripped `sloc` (`strip_c_comments_sloc()` strips `/* ... */` and `//` comments cleanly). This caught that `main.py` has 264 lines (`wc -l` = 263 due to no trailing newline) and that Bison's `y.tab.c` contains ~583 comment/blank lines.

#### 4.4 Fair Dataset Runner ([benchmark_r3.py](benchmark_r3.py#L342-L512))
```python
# 1. Scan generated DSL with g2_scanner -> PIF.csv + ST.csv
# 2. Time GenAI (writes productions_g2.csv + parse_tree_g2.csv) + measure peak RSS
# 3. Time Yacc twice:
#      (a) stdout -> yacc_trace.txt  (comparable disk I/O to GenAI's 2 CSVs)
#      (b) stdout -> /dev/null       (pure parsing engine throughput)
#    + measure peak RSS
# 4. Assert derivation-count invariant: (genai_prods - wrappers) == yacc_reductions
```
- Running Yacc in **both** file-output mode and `/dev/null` mode preempts the classic grading question *"isn't GenAI only slower because it writes CSV files to disk?"*—even with Yacc writing a `241 MB` trace file at 200k statements, Yacc is still **15.4× faster** (`2.89s` vs. `44.63s`).

#### 4.5 Two Benchmark Tracks in `main()` ([benchmark_r3.py](benchmark_r3.py#L534-L578))
```python
# Phase 2 — Track A (Flat statement scaling):
for n_stmts, n_runs, do_rss in (
    (500, 3, True), (1000, 3, True), (2000, 3, True),
    (4000, 1, False), (8000, 1, False), (10000, 1, False),
):
    dsl_text = dsl_gen.generate_flat(n_stmts) ...

# Phase 3 — Track B (Hierarchical structured programs):
for n_stmts, n_runs in ((10000, 5), (50000, 5), (100000, 3), (200000, 3)):
    dsl_text = dsl_gen.generate_blocked(n_stmts, block_size=50, blocks_per_func=40) ...
```
- Track A uses exact **2× doublings** (`500 → 1000 → 2000 → 4000 → 8000`) to prove GenAI's $O(N^2)$ curve empirically, then hits `10,000` to prove Bison's `YYMAXDEPTH` crash.
- Track B scales up to **200,000 statements** (`1,897,724` tokens) and saves the `structured_10000` bundle into `hw8/testing/sample_large/` (`save_sample_dir=sample_dir if n_stmts == 10000 else None`).

---

## 5. Saved Test Samples & JSON Results

### 5.1 `hw8/testing/sample_large/`
- [structured_10000.dsl](sample_large/structured_10000.dsl) (`10,271` lines, `266 KB`): Header (`image`, `load`, `array`, `pixel`, `blend`) followed by 5 functions (`stage0`..`stage4`) containing `for`/`if` blocks of 50 statements each, ending with `save(img, "out.png")`.
- [structured_10000_PIF.csv](sample_large/structured_10000_PIF.csv) (`94,867` token rows, `1.25 MB`): Scanned directly by `g2_scanner`.
- [structured_10000_ST.csv](sample_large/structured_10000_ST.csv) (`32` entries, `302 bytes`): Demonstrates the compact bounded symbol pool (`0:"img"` through `31:"""out.png"""`).

### 5.2 Recorded JSON Evidence
- [r3_behavioral_results.json](r3_behavioral_results.json): Array of all 13 test-case objects (`tokens`, `wrapper_tokens`, GenAI/Yacc exit codes and counts, `parse_tree_csv_match` (`true`/`false` for shared accepted inputs, otherwise `null`), `derivation_count_invariant_holds`, `coverage_missing_productions`, `status`).
- [r3_benchmark_results.json](r3_benchmark_results.json): Single structured object with `environment` (OS, CPU, GCC version), `loc` (all 12 files), `compilation` (all 7 build targets × 5 samples + binary sizes), `execution_track_a_flat` (6 sizes), and `execution_track_b_structured` (4 sizes up to 200k statements with RSS and output sizes).
