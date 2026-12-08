# FLCD — Laboratory 8: GenAI Translation of the Mini-DSL Parser to C & Comparison with Yacc/Bison

## 1. Overview

This laboratory translates the **Cloud Infrastructure mini-DSL parser** (originally specified in Yacc/Bison in Laboratory 6 with **107 numbered productions** and **0 LALR(1) conflicts**) directly into standalone **C11** using Generative AI, validates the generated code against all 107 productions and negative syntax-error edge cases, and performs a rigorous **syntactic, behavioral, compile-time, execution-time, and LOC comparison** against GNU Bison's generated C output (`parser.tab.c` / `parser.tab.h`).

Both parsers link against the **exact same Flex lexical analyzer** (`src/common/scanner.lxi`) and **Symbol Table / PIF module** (`src/common/st.c`) for a strictly fair, apples-to-apples comparison.

---

## 2. Directory Structure

```text
Laboratory_8/
├── Lab8_2026.pdf                       # Official assignment statement
├── README.md                           # Quick start & results overview
├── run_lab8.bat                        # Automated build, validation & benchmark script
├── doc/
│   ├── Laboratory8_Documentation.md    # Complete deliverable doc (R1 prompts, R2 validation + bug report, R3 comparisons)
│   ├── SOLUTION_EXPLANATION.md         # Deep-dive technical walkthrough, proofs, benchmarks analysis & Q&A
│   └── FILE_GUIDE.md                   # File-by-file explanation & live demo cheat sheet
├── src/
│   ├── common/
│   │   ├── st.h / st.c                 # Shared Hash Table ST (m=101) & dynamic-capacity PIF
│   │   ├── scanner.lxi                 # Shared Flex specification (compiles for both Yacc & GenAI)
│   │   └── lex.yy.c                    # Flex-generated scanner C code
│   ├── yacc/
│   │   ├── parser.y                    # Reference Yacc/Bison 107-production grammar specification
│   │   ├── parser.tab.c / parser.tab.h # GNU Bison 3.8.2 generated C parser
│   │   └── parser.output               # LALR(1) automaton report (0 shift/reduce, 0 reduce/reduce)
│   └── genai/
│       ├── genai_parser.h              # GenAI-translated C header (drop-in replacement for parser.tab.h)
│       └── genai_parser.c              # GenAI-translated standalone C recursive-descent parser (1,209 LOC)
├── tests/
│   ├── program1.cloud.txt              # Lab 6 Test 1 (cluster deployment, 722 productions)
│   ├── program2.cloud.txt              # Lab 6 Test 2 (fleet health, 462 productions)
│   ├── program3_errors.cloud.txt       # Lab 6 Test 3 (lexical + syntax errors)
│   ├── edge_cases_valid.cloud.txt      # Full 107/107 grammar production coverage & edge cases
│   └── edge_cases_syntax_err1..5.cloud.txt # 5 targeted syntax error differential tests
├── tools/
│   ├── generate_large_dsl.py           # Large Cloud DSL program generator (10k to 1.21M+ lines)
│   └── benchmark_compare.py            # Validation, LOC, compile-time & execution-time benchmark harness
└── output/
    ├── benchmark_results.json          # Full recorded validation, LOC & benchmark measurements
    └── *_prod.out / *_PIF.out / *_ST.out # Differential test outputs for Yacc & GenAI
```

---

## 3. How to Build, Validate & Benchmark

### Automated Execution (Windows)
```cmd
cd Laboratories\Laboratory_8
run_lab8.bat
```

You can also run individual stages via `run_lab8.bat` arguments:
```cmd
run_lab8.bat --validate        REM Run 9-test differential validation + 107/107 coverage check
run_lab8.bat --loc             REM Run LOC & binary size comparison
run_lab8.bat --compile-bench   REM Run compilation-time comparison
run_lab8.bat --exec-bench      REM Run large-DSL execution benchmarks (10k .. 1.21M lines)
```

### Manual GCC Commands
```bash
# Build reference Yacc/Bison parser
gcc -O2 -Wall -Wno-unused-function -Isrc/common -Isrc/yacc -o bin/yacc_parser.exe src/yacc/parser.tab.c src/common/lex.yy.c src/common/st.c

# Build GenAI-translated C parser
gcc -O2 -Wall -Wextra -Wno-unused-function -DUSE_GENAI_PARSER -Isrc/common -Isrc/genai -o bin/genai_parser.exe src/genai/genai_parser.c src/common/lex.yy.c src/common/st.c

# Run either parser in Lex mode or PIF mode
./bin/genai_parser.exe tests/program1.cloud.txt output/prod.out output/PIF.out output/ST.out
./bin/genai_parser.exe --pif output/PIF.out output/prod_pif.out
```

---

## 4. Summary of Key Results

- **Validation (R2 & R3.2):** **9/9** differential tests passed (**107/107** grammar rules covered, **100% byte-identical** productions, PIF, ST, and stderr on both valid and error inputs).
- **Code Size (R3.4):** GenAI C (`1,289 LOC` / `1,081 SLOC`) is **50.2% smaller in LOC** (2.01× fewer lines) than Bison's generated C (`2,590 LOC` / `1,903 SLOC`).
- **Compilation Time (R3.3):** Bison's table-driven C compiles faster under `gcc -O2` (`1,836 ms` vs. `3,010 ms` parser unit) because GCC aggressively IPA-inlines the 40 `static` recursive functions in `genai_parser.c`.
- **Execution Time (R3.3):** On a **1,209,624-line** (`27.40 MB`, `6.91M tokens`, `9.70M productions`) generated Cloud DSL program, the GenAI C parser runs **1.23× faster** (`1,597.82 ms` vs. `1,972.03 ms`) with **identical** production count and checksum.

See [`doc/Laboratory8_Documentation.md`](doc/Laboratory8_Documentation.md) for the complete prompt sequence, bug report, syntactic comparison, and full experimental tables.
