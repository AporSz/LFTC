# Laboratory 8 — File-by-File Explanation & Study Guide

This guide explains **what was built for Laboratory 8**, **why each file exists**, and **how every component works together** so you can easily understand, maintain, and present the project during your lab demo.

---

## 1. The Big Picture: What Laboratory 8 Does

In **Laboratory 6**, you wrote a Yacc/Bison grammar specification (`parser.y`) for your Cloud Infrastructure mini-DSL (107 numbered productions, 0 conflicts). Normally, **GNU Bison** compiles `parser.y` into C code (`parser.tab.c` + `parser.tab.h`), which is then compiled with `gcc` alongside your Flex scanner (`lex.yy.c`) and Symbol Table (`st.c`).

In **Laboratory 8**, instead of letting Bison generate the C parser, we:
1. **Requirement 1:** Used **GenAI** to translate `parser.y` directly into standalone C (`src/genai/genai_parser.c` + `src/genai/genai_parser.h`).
2. **Requirement 2:** **Validated** the GenAI-generated C code against every grammar rule (107/107) and syntax/lexical error edge case, fixing and documenting every bug found.
3. **Requirement 3:** **Compared** the GenAI C parser directly against Bison's output across:
   - **Syntactic differences** (recursive descent C vs. Bison's table-driven LALR(1) automaton)
   - **Behavioral equivalence** (exit codes, production sequences, PIF, ST, stderr)
   - **Compilation time & Execution time** (using very large generated DSL programs up to **1.21M lines / 6.91M tokens**)
   - **Code size (LOC & binary footprint)**

Both parsers share the **exact same Flex scanner (`scanner.lxi`) and Symbol Table/PIF (`st.c`)**, ensuring an apples-to-apples comparison:

```mermaid
flowchart LR
    DSL[".cloud.txt / PIF.out"] --> FLEX["Shared Flex Scanner\n(src/common/scanner.lxi → lex.yy.c)"]
    FLEX --> ST["Shared ST & Dynamic PIF\n(src/common/st.c)"]
    FLEX --> YACC["Reference Yacc/Bison Parser\n(src/yacc/parser.tab.c)\nLALR(1) State Tables"]
    FLEX --> GENAI["GenAI-Translated C Parser\n(src/genai/genai_parser.c)\nRecursive Descent + Lookahead"]
    YACC --> CMP["tools/benchmark_compare.py\nDiff, LOC, Compile & Exec Timings"]
    GENAI --> CMP
```

---

## 2. File-by-File Explanation

### Root Folder (`Laboratories/Laboratory_8/`)

| File | Purpose & Explanation |
| :--- | :--- |
| **`Lab8_2026.pdf`** | Official assignment statement specifying Requirements 1, 2, 3 (3.1–3.4) and deliverables (documentation + C source code). |
| **`README.md`** | Quick-start overview of the project structure, build/run commands, and headline comparison results. |
| **`run_lab8.bat`** | One-click Windows automation script. Runs: (1) `win_bison` on `src/yacc/parser.y`, (2) `win_flex` on `src/common/scanner.lxi`, (3) `gcc -O2` to build `bin/yacc_parser.exe` and `bin/genai_parser.exe`, and (4) `tools/benchmark_compare.py` (passes through flags like `--validate`, `--loc`, `--compile-bench`, `--exec-bench`). |
| **`.gitignore`** | Tells Git to ignore multi-megabyte auto-generated benchmark files (`output/bench_programs/`), compiled binaries (`bin/`), and Python cache (`tools/__pycache__/`), keeping the GitHub upload clean while keeping all source code, generators, and saved JSON results tracked. |

---

### Documentation (`doc/`)

| File | Purpose & Explanation |
| :--- | :--- |
| **`doc/Laboratory8_Documentation.md`** | **Main written deliverable required by the assignment.** Contains: **R1** (the exact 5-prompt sequence used to translate `parser.y` to C), **R2** (5-layer validation methodology + 6-item Bug Report covering `BUG-01` through `BUG-06`), and **R3** (syntactic side-by-side comparison, 9-test behavioral matrix, compilation-time analysis, execution-time tables + chart up to 1.21M lines, and LOC/binary size breakdown). |
| **`doc/SOLUTION_EXPLANATION.md`** | **Deep-dive technical walkthrough of the solution.** Explains how recursive descent matches Bison's bottom-up production trace, how the lookahead ring buffer preserves exact line numbers, proofs for the 3 hardest grammar edge cases (`simple_condition`, `case`/`break`, `$default` EOF reduction), why GCC `-O2` inlining trades compile time for 1.23× faster runtime, and anticipated professor Q&A. |
| **`doc/FILE_GUIDE.md`** | This file — explains the purpose and inner workings of every single file in `Laboratory_8/`. |

---

### GenAI-Translated C Parser (`src/genai/`) — *Deliverable C Source Code*

| File | Purpose & Explanation |
| :--- | :--- |
| **`src/genai/genai_parser.h`** | **Drop-in C header replacing Bison's `parser.tab.h`** (80 lines). Declares the exact same `enum yytokentype` token codes (`INT_T = 258` .. `STRING_CONST = 303`), `YYSTYPE`, `extern YYSTYPE yylval`, and `int yyparse(void)` so the shared Flex scanner compiles cleanly against the GenAI parser when `-DUSE_GENAI_PARSER` is passed to `gcc`. |
| **`src/genai/genai_parser.c`** | **Complete standalone C11 parser translated from `parser.y` without Yacc/Bison** (1,209 lines). Key internal sections: <br>1. **Lookahead Ring Buffer (`TokenBuffer`):** Dynamically resizable queue storing `{ tok, line }` pairs (`peek_tok()`, `advance_tok()`, `cur_tok_line()`). Allows arbitrary lookahead without corrupting syntax-error line numbers. <br>2. **Non-LL(1) Disambiguation Helpers:** `is_parenthesized_condition()` scans inside balanced `(...)` for relational/logical tokens to separate rule 54 (`'(' condition ')'`) from rule 52 (`expression relation expression`); `parse_statements_list(stop_at_case_break)` uses 3-token lookahead (`BREAK`, `';'`, `{CASE, DEFAULT, '}'}`) to replicate Bison's LALR(1) State 230 inside `case` blocks. <br>3. **40 Grammar Functions (`parse_program` .. `parse_logical_operator`):** Implement all 107 productions. Left-recursive rules (`statements_list`, `expression`, `multiplicative_expr`, `condition`, `identifier_list`, `case_list`) use `while` loops emitting post-order `emit(k)` calls so the output derivation string is **100% byte-identical** to Bison's bottom-up reduction trace. <br>4. **Driver (`yyparse`, `yyerror`, `pif_yylex`, `yylex`, `main`):** Supports source-code Lex mode, `--pif` mode, `--quiet`, and `--bench` (outputs `RESULT`, `PRODUCTIONS`, `CHECKSUM`, `TOKENS`). |

---

### Reference Yacc/Bison Parser (`src/yacc/`) — *Baseline for Requirement 3*

| File | Purpose & Explanation |
| :--- | :--- |
| **`src/yacc/parser.y`** | Your Laboratory 6 Yacc/Bison specification (107 numbered productions, 0 shift/reduce and 0 reduce/reduce conflicts), extended with the exact same `--quiet` and `--bench` CLI flags as `genai_parser.c` so both parsers can be timed identically. |
| **`src/yacc/parser.tab.c`** | Machine-generated C parser produced by GNU Bison 3.8.2 (`win_bison -d -v parser.y`) — **2,469 lines (92.2 KB)**. Implements the 232-state LALR(1) pushdown automaton using compressed static arrays (`yypact`, `yydefact`, `yytable`, `yycheck`, `yystos`, `yyr1`, `yyr2`) and a monolithic `switch (yyn)`. Used as the R3 comparison baseline. |
| **`src/yacc/parser.tab.h`** | Machine-generated C token header produced by GNU Bison (121 lines). Included by `lex.yy.c` when building `yacc_parser.exe`. |
| **`src/yacc/parser.output`** | Verbose Bison state-table report documenting all 107 grammar rules and all 232 LALR(1) states, proving **0 shift/reduce** and **0 reduce/reduce** conflicts (also used to inspect State 230 for `case`/`break` behavior). |

---

### Shared Scanner & Data Structures (`src/common/`)

| File | Purpose & Explanation |
| :--- | :--- |
| **`src/common/scanner.lxi`** | Flex lexical specification from Laboratory 6 with a 5-line preprocessor guard (`#ifdef USE_GENAI_PARSER #include "genai_parser.h" #else #include "parser.tab.h" #endif`). This ensures **both** `yacc_parser.exe` and `genai_parser.exe` use identical tokenization rules. |
| **`src/common/lex.yy.c`** | Flex-generated C lexical analyzer produced from `scanner.lxi` by `win_flex`. Compiled with `-Isrc/yacc` for `yacc_parser.exe` and with `-DUSE_GENAI_PARSER -Isrc/genai` for `genai_parser.exe`. |
| **`src/common/st.h`** | Header for the Hash Table Symbol Table (`ST_CAPACITY = 101`, open addressing with linear probing) and the upgraded dynamic `PIF` structure (`entries` pointer, `count`, `capacity`, `enabled`). |
| **`src/common/st.c`** | Implementation of Symbol Table (`st_init`, `st_hash`, `st_search`, `st_insert`, `st_pos`, `st_write_file`) and dynamically growing PIF (`pif_init`, `pif_free`, `genPIF` using `realloc`, `pif_write_file`). Upgrading PIF from Lab 6's fixed `4096` limit to dynamic `realloc` was necessary so large DSL benchmarks with millions of tokens do not overflow. |

---

### Validation Test Suite (`tests/`)

| File | Expected Result | What It Tests |
| :--- | :---: | :--- |
| **`tests/program1.cloud.txt`** | `PASS` (rc=0, 722 prods) | Original Lab 6 Test 1: cluster deployment script (`process`, `depends_on`, `group`, arrays, `try/catch`, `while`, `if/else`, `switch/case/default`, `for`, `not`, built-ins). |
| **`tests/program2.cloud.txt`** | `PASS` (rc=0, 462 prods) | Original Lab 6 Test 2: fleet health script (arithmetic precedence `* / - %`, nested `if/else`, compound `or`/`and`, loops). |
| **`tests/edge_cases_valid.cloud.txt`** | `PASS` (rc=0, 713 prods) | Custom stress test engineered to hit **all 107 / 107 grammar productions** in a single run, including parenthesized expressions inside conditions (`((a + 1) * (b - 2)) >= (a % 3)`), nested parenthesized conditions, early `break;` inside a `case`, `switch` without `default`, both `for_init` forms, and all array declaration variants. |
| **`tests/program3_errors.cloud.txt`** | `FAIL` (rc=1, line 2) | Original Lab 6 Test 3: malformed identifier (`123invalid_id`), leading zeros, bad strings, illegal operator `!`. |
| **`tests/edge_cases_syntax_err1.cloud.txt`** | `FAIL` (rc=1, line 3) | Missing semicolon after variable initialization (`int x = 10`). |
| **`tests/edge_cases_syntax_err2.cloud.txt`** | `FAIL` (rc=1, line 4) | Parenthesized arithmetic expression used as condition without relational operator (`if ((a + b))`). Validates `is_parenthesized_condition()` error path. |
| **`tests/edge_cases_syntax_err3.cloud.txt`** | `FAIL` (rc=1, line 4) | Empty `{}` block (`if (a == 1) {}`) — invalid because `statements_list` requires at least 1 statement. |
| **`tests/edge_cases_syntax_err4.cloud.txt`** | `FAIL` (rc=1, line 6) | Empty `case` body (`case 1: break;`) — validates that `case_statement` requires at least 1 statement before its terminating `break;`. |
| **`tests/edge_cases_syntax_err5.cloud.txt`** | `FAIL` (rc=1, line 3) | Unexpected trailing `}` after a valid program (`int a = 1; }`). This test discovered **BUG-01** (LALR(1) `$default` reduction ordering on rule 1). |

---

### Automation & Benchmark Tools (`tools/`)

| File | Purpose & Explanation |
| :--- | :--- |
| **`tools/generate_large_dsl.py`** | Python generator that creates syntactically valid Cloud Infrastructure DSL programs of arbitrary size by repeating a realistic 56-line DSL block (covering `try/catch`, `if/else`, `while`, `switch/case/default`, both `for` loops, arithmetic, and built-ins) while reusing a fixed pool of symbols so the `m = 101` Symbol Table never overflows. Used for R3.3 (generates 10k up to 1.21M lines). |
| **`tools/benchmark_compare.py`** | Unified Python evaluation harness supporting four modes (`--validate`, `--loc`, `--compile-bench`, `--exec-bench`, or `--all`): <br>• **`--validate`:** Runs all 9 test files through both parsers (Lex + PIF modes), compares outputs byte-for-byte, and verifies 107/107 rule coverage. <br>• **`--loc`:** Counts total LOC, SLOC, comments, blank lines, source bytes, `.o` object sizes, and `.exe` sizes. <br>• **`--compile-bench`:** Measures 5 runs each of `win_bison` codegen, `gcc -O2 -c` unit builds, and full links. <br>• **`--exec-bench`:** Generates 6 large DSL scales (`10k` to `1.21M` lines), verifies identical production count + 64-bit checksum, and times 5 interleaved runs per parser (plus full disk-I/O and PIF-mode runs on `50k` lines). Saves all metrics to `output/benchmark_results.json`. |

---

### Outputs & Binaries (`output/` and `bin/`)

| Path | Purpose & Explanation |
| :--- | :--- |
| **`output/benchmark_results.json`** | Machine-readable JSON snapshot of all validation results, LOC metrics, compilation times, and large-DSL execution timings cited in `Laboratory8_Documentation.md`. |
| **`output/*_{yacc,genai}_{prod,PIF,ST}.out`** | Generated parser outputs for each of the 9 validation tests (`program1`, `program2`, `edge_cases_valid`, `program3_errors`, `edge_cases_syntax_err1..5`), allowing direct `fc /b` or diff inspection between Yacc and GenAI. |
| **`output/*_{yacc,genai}_pifmode_prod.out`** | Production sequences produced when running both parsers in `--pif` mode on the valid tests, proving Lex-mode and PIF-mode equivalence. |
| **`output/bench_programs/`** *(gitignored)* | Temporary folder holding the large generated `.cloud.txt` benchmark files (`large_10k` .. `large_1200k`, up to 27.4 MB) regenerated automatically whenever `--exec-bench` runs. |
| **`bin/yacc_parser.exe` & `bin/genai_parser.exe`** *(gitignored)* | Compiled Windows executables built by `run_lab8.bat` (`gcc -O2`). |
| **`bin/parser.tab.o` & `bin/genai_parser.o`** *(gitignored)* | Compiled parser-only object files generated during `--loc` to compare machine-code size (`36.9 KB` vs. `60.0 KB`). |

---

## 3. Quick Live-Demo Cheat Sheet (For Lab Presentation)

If your professor asks for a live demo during grading, run these commands from `Laboratories\Laboratory_8\`:

1. **Rebuild both parsers and run full validation + LOC check (~5 seconds):**
   ```cmd
   run_lab8.bat --validate --loc
   ```
2. **Demonstrate manual side-by-side binary diff on `program1.cloud.txt`:**
   ```cmd
   bin\yacc_parser.exe --quiet tests\program1.cloud.txt output\demo_y.out output\demo_y.pif output\demo_y.st
   bin\genai_parser.exe --quiet tests\program1.cloud.txt output\demo_g.out output\demo_g.pif output\demo_g.st
   fc /b output\demo_y.out output\demo_g.out
   ```
3. **Run the full benchmark suite (compile time + up to 1.21M lines, ~2 minutes):**
   ```cmd
   run_lab8.bat
   ```
