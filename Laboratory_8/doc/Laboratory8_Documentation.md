# FLCD — Laboratory 8: GenAI Translation of the Mini-DSL Parser to C & Comparison with Yacc/Bison

- **Course:** Formal Languages and Compiler Design (FLCD)
- **Instructor:** Prof. Simona Motogna
- **Language:** Cloud Infrastructure Domain-Specific Language (Mini-DSL, 107 Grammar Productions)
- **Baseline Reference:** GNU Bison 3.8.2 (`win_bison`) + Flex (`win_flex`) LALR(1) Parser from Laboratory 6
- **GenAI Target:** Standalone C11 Parser (`genai_parser.c` / `genai_parser.h`) compiled with GCC 16.2.0 (`-O2 -Wall -Wextra`)

---

## Executive Summary

In Laboratory 6, the Cloud Infrastructure mini-DSL parser was specified declaratively in Yacc/Bison (`parser.y`, 572 lines, 107 numbered productions, 0 shift/reduce and 0 reduce/reduce conflicts) and compiled into C (`parser.tab.c` + `parser.tab.h`) by GNU Bison.

In Laboratory 8, we replaced the Yacc/Bison parser generator with a **GenAI-driven direct translation of `parser.y` to standalone C** (`src/genai/genai_parser.c` and `src/genai/genai_parser.h`), linked against the **exact same Flex lexical analyzer** (`src/common/scanner.lxi`) and **Symbol Table / PIF module** (`src/common/st.c`), and conducted a comprehensive validation and empirical comparison:

| Comparison Dimension | Yacc/Bison Output (`parser.tab.c/.h`) | GenAI C Parser (`genai_parser.c/.h`) | Key Finding |
| :--- | :---: | :---: | :--- |
| **Architecture (R3.1)** | Table-driven LALR(1) PDA | Recursive Descent + Lookahead Buffer | Textually distinct, **100% semantically equivalent** |
| **Behavioral Equivalence (R3.2)** | 9/9 tests, 107/107 rules | 9/9 tests, 107/107 rules | **Byte-for-byte identical** productions, PIF, ST & stderr |
| **Source Code Size (R3.4)** | **2,590 LOC** (1,903 SLOC, 97.1 KB) | **1,289 LOC** (1,081 SLOC, 38.2 KB) | GenAI is **50.2% smaller** (2.01× fewer LOC) |
| **Compiled Parser Object (`.o`)** | **36,903 B** | **59,980 B** | GCC `-O2` IPA-inlines recursive functions (+62.5% `.o`) |
| **Build Time (`-O2`, mean)** | **1,835.71 ms** unit / **7,206.46 ms** full+Bison | **3,010.12 ms** unit / **9,494.20 ms** full | Bison table C compiles faster under `-O2` |
| **Execution Time (1.21M lines / 6.91M tokens)** | **1,972.03 ms** (3.51M tok/s) | **1,597.82 ms** (4.33M tok/s) | GenAI runs **1.23× faster** (19.0% lower runtime) |

---

## Requirement 1: GenAI Translation Process & Sequence of Prompts

### 1.1 Translation Objective & Interface Contract

The input source specification is the Laboratory 6 Yacc/Bison parser ([`src/yacc/parser.y`](../src/yacc/parser.y)), which defines:
- 46 named terminal tokens (`INT_T = 258` through `STRING_CONST = 303`) plus single-character operators/separators (`;`, `:`, `,`, `(`, `)`, `[`, `]`, `{`, `}`, `=`, `+`, `-`, `*`, `/`, `%`, `<`, `>`).
- 107 sequentially numbered grammar productions (`emit(1)` .. `emit(107)`) recording the bottom-up reduction trace.
- Dual-mode lexing (`flex_yylex()` for `.cloud.txt` source files and `pif_yylex()` for `--pif` token tables), `yyerror()`, and the CLI driver `main()`.

To guarantee a fair, apples-to-apples comparison with Bison's output, the GenAI translation was constrained to produce a **drop-in C replacement** (`genai_parser.h` + `genai_parser.c`) exposing the exact same C ABI (`enum yytokentype`, `YYSTYPE`, `extern YYSTYPE yylval`, `int yyparse(void)`), allowing the exact same Flex scanner (`lex.yy.c`) to link against either parser via `-DUSE_GENAI_PARSER`.

### 1.2 Sequence of Prompts Provided to GenAI

The translation was performed systematically through a structured 5-prompt sequence:

#### Prompt 1 — Specification Analysis & Architecture Design
> *"Analyze our Yacc/Bison specification `parser.y` (555 lines, 107 numbered productions, 0 LALR(1) conflicts) and `parser.tab.h` for the Cloud Infrastructure DSL. Design a standalone C11 translation (`genai_parser.h` and `genai_parser.c`) that replaces Bison completely while remaining drop-in ABI-compatible with our Flex scanner `scanner.lxi` and Symbol Table `st.c`. Identify every grammar construct that is not strictly LL(1) (left recursion, multi-token lookahead, parenthesized condition vs. expression ambiguity, and `case` terminating `break;`) and propose how the C parser will preserve the exact bottom-up `emit(1)..emit(107)` order."*

**GenAI Output Summary:**
- Proposed a **recursive-descent C parser with iterative left-recursion loops and an expandable lookahead ring buffer** (`LookaheadToken { int tok; int line; }`).
- Demonstrated that every left-recursive rule (`statements_list`, `identifier_list`, `case_list`, `condition`, `expression`, `multiplicative_expr`) emits the exact same production sequence as LALR(1) when translated to a base-case call + post-order `emit(base)` followed by a `while` loop + post-order `emit(rec)`.
- Flagged the two non-LL(1) constructs requiring special handling:
  1. `simple_condition`: `'(' condition ')'` (rule 54) vs. `'(' expression ')' relation expression` (rule 52).
  2. `case_statement`: `CASE constant ':' statements_list BREAK ';'` (rule 40) vs. inner `break_statement: BREAK ';'` (rule 47).

#### Prompt 2 — Header & Core Lookahead Engine Generation
> *"Generate `src/genai/genai_parser.h` matching the exact token enum codes (`INT_T = 258 .. STRING_CONST = 303`), `YYSTYPE`, `yylval`, and `yyparse(void)` signature of `parser.tab.h`. Then implement the dynamic ring-buffer lookahead engine (`peek_tok(offset)`, `advance_tok()`, `cur_tok_line()`, `expect_tok()`) and token classification helpers in `src/genai/genai_parser.c`. Ensure `cur_tok_line()` preserves the exact line number of the current token even when `peek_tok(k)` pulls ahead from Flex."*

**GenAI Output Summary:**
- Generated [`src/genai/genai_parser.h`](../src/genai/genai_parser.h) (80 lines).
- Implemented `TokenBuffer` with dynamic capacity doubling (starting at 64 entries) storing `(tok, line)` pairs so peeking never corrupts reported syntax-error line numbers.

#### Prompt 3 — Disambiguating `simple_condition` and `case_statement`
> *"Implement the lookahead disambiguation helpers for the two non-LL(1) constructs in `parser.y`:
> (a) `is_parenthesized_condition()` for `simple_condition` when `peek_tok(0) == '('`, handling arbitrary parenthesis nesting such as `((a + b) * 2) == (c - 1)` vs. `(((a == 1) or (b == 2)))`.
> (b) `parse_statements_list(int stop_at_case_break)` matching Bison LALR(1) State 230: stop consuming statements on `BREAK ';'` inside a `case` only when the third token `peek_tok(2)` is `CASE`, `DEFAULT`, or `'}'`."*

**GenAI Output Summary:**
- Proved and implemented `is_parenthesized_condition()`: in the Cloud DSL grammar, `expression` never contains relational (`==`, `!=`, `<`, `<=`, `>`, `>=`) or logical (`and`, `or`, `not`) tokens, while every valid `condition` contains at least one. Scanning up to the matching `')'` resolves rule 54 vs. rule 52 in linear time without speculative backtracking or spurious `emit()` calls.
- Implemented `stop_at_case_break` with 3-token lookahead (`BREAK`, `';'`, `{CASE, DEFAULT, '}'}`), reproducing Bison State 230 exactly (including supporting early `break;` statements inside a `case` body and rejecting empty `case 1: break;`).

#### Prompt 4 — Translating All 107 Productions, `pif_yylex()`, and CLI Driver
> *"Translate all 40 nonterminals and all 107 numbered productions of `parser.y` into C functions in `src/genai/genai_parser.c`, emitting `emit(1)..emit(107)` at the exact reduction points. Integrate `yyparse()`, `yyerror()`, `pif_yylex()`, `yylex()`, and `main()` supporting Lex mode, `--pif` mode, `--quiet`, and `--bench` (with production count and rolling checksum for fast large-scale equivalence checks). Compile cleanly under `gcc -O2 -Wall -Wextra` with zero warnings."*

**GenAI Output Summary:**
- Produced the complete standalone [`src/genai/genai_parser.c`](../src/genai/genai_parser.c) (1,209 lines).
- Compiled cleanly on the first build with **0 errors and 0 warnings** under `-O2 -Wall -Wextra`.

#### Prompt 5 — Validation Fix & Large-Scale Benchmarking Infrastructure
> *"During differential testing, `edge_cases_syntax_err5.cloud.txt` (trailing `}` after a valid program) produced 9 reductions in Bison vs. 8 in `genai_parser.c`, and `st.h` had a static `MAX_PIF_CAPACITY = 4096` limit that overflows on large DSL benchmarks. Fix the LALR(1) default-reduction ordering in `parse_program()`, upgrade `PIF` in `src/common/st.c` to dynamic `realloc` growth, and build automated Python scripts (`generate_large_dsl.py` and `benchmark_compare.py`) to test 107/107 rule coverage and benchmark programs up to 1.2M+ lines."*

**GenAI Output Summary:**
- Fixed `parse_program()` to emit reduction `1` (`program -> statements_list`) before checking `peek_tok(0) != 0`, achieving 9/9 byte-for-byte test equivalence (including partial production traces on syntax errors).
- Upgraded `PIF` to dynamically resize and verified zero-mismatch parsing up to **1,209,624 lines (6,912,126 tokens, 9,698,547 productions)**.

---

## Requirement 2: Validation Process & Bug Report

### 2.1 Validation Methodology

Validation of the GenAI-translated C parser was conducted across five layers of verification:

1. **Static & Compiler Verification:** Compiled `genai_parser.c` with strict flags (`gcc -O2 -Wall -Wextra -DUSE_GENAI_PARSER`) alongside the shared Flex scanner (`lex.yy.c`) and Symbol Table (`st.c`), verifying zero compilation errors and zero warnings.
2. **Differential Testing Against Reference Programs (Lab 6 Suite):** Executed both `yacc_parser.exe` and `genai_parser.exe` on `program1.cloud.txt`, `program2.cloud.txt`, and `program3_errors.cloud.txt`, comparing exit codes, `productions.out`, `PIF.out`, `ST.out`, and `stderr` byte-for-byte.
3. **100% Grammar Production Coverage (`edge_cases_valid.cloud.txt`):** Crafted a dedicated stress program exercising every construct of the Cloud DSL and verified programmatically that all **107 / 107** production indices (`1..107`) were emitted identically by both parsers, including deeply nested parenthesized arithmetic expressions inside conditions (`((a + 1) * (b - 2)) >= (a % 3)`), nested parenthesized boolean conditions, all constant types, both `for_init` forms, array indexing in `assign_statement_nosemi`, and early `break;` statements inside `case` bodies.
4. **Dual-Mode Consistency (Lex Mode vs. `--pif` Mode):** Verified that parsing from `.cloud.txt` source and parsing from the generated `PIF.out` table produce byte-identical derivation sequences in both parsers.
5. **Negative / Syntax-Error Differential Suite (`err1..err5`) & Large-Scale Checksum Verification:** Tested 6 distinct invalid inputs (lexical + syntax errors, missing semicolons, invalid parenthesized condition without relation, empty `{}` block, empty `case` body, unexpected trailing token) and verified 64-bit polynomial rolling checksum identity across **6 generated large DSL benchmarks** up to **9,698,547 productions**.

### 2.2 Bug Report

All defects encountered during translation, validation, and benchmarking are documented below:

| Bug ID | Severity | Component | Discovery Stage | Symptom / Failure Observed | Root Cause | Resolution & Verification |
| :--- | :---: | :--- | :--- | :--- | :--- | :--- |
| **BUG-01** | **High** | `genai_parser.c` (`parse_program`) | Differential validation (`edge_cases_syntax_err5.cloud.txt`) | On `int a = 1; }` (trailing unexpected `}`), Bison emitted **9 productions** (`... 4 2 1`) before reporting `Parse error at line 3: syntax error`, whereas `genai_parser.c` emitted **8 productions** (`... 4 2`) without `1`. | In Bison's LALR(1) automaton, `program -> statements_list` is a `$default` reduction executed as soon as `statements_list` ends, *before* `$accept: program . $end` checks for EOF. Initial `parse_program()` checked `peek_tok(0) != 0` before calling `emit(1)`. | Reordered `parse_program()` to call `emit(1)` upon completing `parse_statements_list(0)` and then verify `peek_tok(0) == 0`. Re-validated: **9/9 identical productions** and exact stderr match. |
| **BUG-02** | **High** | `genai_parser.c` (`parse_simple_condition`) | Static grammar audit (Prompt 1–3) | Naive LL(1) dispatch on `'('` cannot distinguish `'(' condition ')'` (rule 54) from `'(' expression ')' relation expression` (rule 52), failing on `if ((a + b) == 10)` or nested `if (((a + 1) * 2) >= c)`. | Both `simple_condition` and `term` share the leading token `'('` with unbounded lookahead depth. | Implemented `is_parenthesized_condition()` using the expandable lookahead ring buffer to scan inside the balanced `'(' ... ')'` pair for relational/logical tokens. Verified on `edge_cases_valid.cloud.txt` and `edge_cases_syntax_err2.cloud.txt`. |
| **BUG-03** | **High** | `genai_parser.c` (`parse_statements_list`) | Static grammar audit & Bison State 230 check | Naive statement loop stops at any `BREAK` inside `case` (breaking early `break;` statements) or consumes the terminating `BREAK ';'` as a `break_statement` (rule 47), failing `case_statement` (rule 40). | `BREAK ';'` is both a valid `statement` (rule 47) and the terminator of `case_statement` (rule 40). Bison resolves this in State 230 by reducing rule 40 only on lookahead `{CASE, DEFAULT, '}'}`. | Added `stop_at_case_break` flag with 3-token lookahead (`peek(0)==BREAK && peek(1)==';' && peek(2) in {CASE, DEFAULT, '}'}`). Verified on both early `break;` (`edge_cases_valid`) and empty `case 1: break;` (`err4`). |
| **BUG-04** | **Medium** | `src/common/st.h`, `src/common/st.c` | Large-DSL benchmark scaling (R3.3) | Running programs larger than ~700 lines triggered `Error: PIF capacity exceeded` because Lab 6 defined a fixed `#define MAX_PIF_CAPACITY 4096`. | Static fixed-size array inside `struct PIF` could not hold hundreds of thousands of tokens. | Converted `PIF.entries` to a heap-allocated dynamic array doubling via `realloc` (starting at 4,096) with `pif_free()`, plus a `pif.enabled` flag for `--bench` mode. Verified on 6.91M tokens. |
| **BUG-05** | **Low** | `parser.y` & `genai_parser.c` (`main`) | First benchmark run | `--bench` summary line printed `TOKENS=0` even when parsing 3.45M tokens. | `pif_free(&pif_table)` reset `pif_table.count = 0` immediately before `printf("... TOKENS=%d", pif_table.count)`. | Cached `int total_tokens = pif_table.count;` prior to calling `pif_free(&pif_table)`. Re-verified exact token counts across all 6 scales (`57,726` up to `6,912,126`). |
| **BUG-06** | **Low** | `run_lab8.bat` | Automated batch script run | `echo` banner printed `'Large-DSL' is not recognized as an internal or external command`. | Unescaped `&` in Windows `cmd.exe` `echo` command treated `Large-DSL` as a chained shell command. | Escaped `&` as `^&` in `run_lab8.bat`. |

---

## Requirement 3: Comparison with Yacc/Bison Output

### 3.1 Syntactic Comparison (Textually Different, Semantically Equivalent)

Although `src/yacc/parser.tab.c` (Bison output) and `src/genai/genai_parser.c` (GenAI translation) implement the **exact same formal language and semantic actions**, their C source representations are fundamentally different:

| Architectural Aspect | Yacc/Bison Output (`parser.tab.c`) | GenAI C Translation (`genai_parser.c`) |
| :--- | :--- | :--- |
| **Parsing Algorithm** | Bottom-up **LALR(1)** shift-reduce pushdown automaton (232 states) | Top-down **Recursive Descent** with iterative left-recursion & ring-buffer lookahead |
| **Grammar Representation** | Encoded as 11 compressed static integer lookup tables (`yytranslate`, `yypact`, `yydefact`, `yypgoto`, `yydefgoto`, `yytable`, `yycheck`, `yystos`, `yyr1`, `yyr2`) | Encoded directly as 40 readable `static int parse_<nonterminal>(void)` C functions |
| **Stack Management** | Explicit software stacks (`yy_state_t yyssa[200]`, `YYSTYPE yyvsa[200]`) with dynamic relocation (`YYSTACK_RELOCATE`) | Native hardware C call stack (recursion depth bounded by syntactic nesting, not statement count) |
| **Semantic Action Dispatch** | Monolithic `switch (yyn)` block inside `yyparse()` containing 107 `case 2: .. case 108:` arms | Post-order `emit(k)` calls placed inline at the exact exit of each rule branch |
| **Readability & Maintainability** | Machine-generated boilerplate (`#line` directives, preprocessor macros, opaque state numbers); not meant for manual editing | Clean, modular C11 directly mirroring the grammar rules; trivial to debug with breakpoints or extend |
| **Error Handling** | State-table transition to `yyerrlab` with error-recovery machinery | Immediate propagation via `report_syntax_error()` returning `0` up the call stack |

#### Side-by-Side Example: `while_statement` (Rule 43) and `expression` (Rules 55–56)

**Bison-Generated `parser.tab.c` (table lookup + monolithic switch):**
```c
/* Encoded across yypact[], yytable[], yycheck[], yyr1[], yyr2[] ... */
case 44: /* while_statement: WHILE '(' condition ')' '{' statements_list '}' */
  { emit(43); }
  break;
case 56: /* expression: multiplicative_expr */
  { emit(55); }
  break;
case 57: /* expression: expression add_op multiplicative_expr */
  { emit(56); }
  break;
```

**GenAI-Translated `genai_parser.c` (explicit control flow + iterative left recursion):**
```c
/* 43: while_statement */
static int parse_while_statement(void) {
    if (!expect_tok(WHILE)) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_condition()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok('{')) return 0;
    if (!parse_statements_list(0)) return 0;
    if (!expect_tok('}')) return 0;
    emit(43);
    return 1;
}

/* 55 - 56: expression */
static int parse_expression(void) {
    if (!parse_multiplicative_expr()) return 0;
    emit(55);
    while (peek_tok(0) == '+' || peek_tok(0) == '-') {
        if (!parse_add_op()) return 0;
        if (!parse_multiplicative_expr()) return 0;
        emit(56);
    }
    return 1;
}
```

---

### 3.2 Behavioral Comparison (Compile & Run Results)

Both parsers were compiled with `gcc -O2` and executed across all 9 functional/error test cases (in both Lex mode and `--pif` mode) and all 6 large-scale generated benchmark programs:

| Test Case | Type | Exit Code (Yacc / GenAI) | Productions Emitted | `productions.out` | `PIF.out` & `ST.out` | `--pif` Mode | `stderr` Output | Result |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :--- | :---: |
| `program1.cloud.txt` | Valid (cluster deploy) | `0 / 0` | 722 | Identical | Identical | Identical | *(none)* | **PASS** |
| `program2.cloud.txt` | Valid (fleet health) | `0 / 0` | 462 | Identical | Identical | Identical | *(none)* | **PASS** |
| `edge_cases_valid.cloud.txt` | Valid (**107/107 rules**) | `0 / 0` | 713 | Identical | Identical | Identical | *(none)* | **PASS** |
| `program3_errors.cloud.txt` | Invalid (lex + syntax) | `1 / 1` | 10 | Identical | Identical | N/A | `Parse error at line 2: syntax error` | **PASS** |
| `edge_cases_syntax_err1.cloud.txt` | Invalid (missing `;`) | `1 / 1` | 5 | Identical | Identical | N/A | `Parse error at line 3: syntax error` | **PASS** |
| `edge_cases_syntax_err2.cloud.txt` | Invalid (`if ((a+b))`) | `1 / 1` | 26 | Identical | Identical | N/A | `Parse error at line 4: syntax error` | **PASS** |
| `edge_cases_syntax_err3.cloud.txt` | Invalid (empty `{}`) | `1 / 1` | 17 | Identical | Identical | N/A | `Parse error at line 4: syntax error` | **PASS** |
| `edge_cases_syntax_err4.cloud.txt` | Invalid (empty `case`) | `1 / 1` | 15 | Identical | Identical | N/A | `Parse error at line 6: syntax error` | **PASS** |
| `edge_cases_syntax_err5.cloud.txt` | Invalid (trailing `}`) | `1 / 1` | 9 | Identical | Identical | N/A | `Parse error at line 3: syntax error` | **PASS** |

**Behavioral Conclusion:** After resolving BUG-01, **zero behavioral differences** exist between the Bison LALR(1) parser and the GenAI C parser across every valid program (107/107 rules), every syntax/lexical error case, PIF-mode execution, and all large-scale inputs up to 9.7M productions.

---

### 3.3 Compilation & Execution Time Comparison

All timings were collected automatically via [`tools/benchmark_compare.py`](../tools/benchmark_compare.py) using Python's high-resolution monotonic clock (`time.perf_counter()`, 5 runs per measurement, interleaved Yacc/GenAI execution order to eliminate OS cache and thermal drift) on Windows 11 (x86_64) with GCC 16.2.0 (`-O2`) and GNU Bison 3.8.2 (`win_bison`).

#### A. Compilation Time Comparison (5 runs each)

| Build Stage | Mean (ms) | Median (ms) | Min (ms) | StdDev (ms) |
| :--- | :---: | :---: | :---: | :---: |
| 1. Bison code generation (`win_bison -d parser.y`) | 548.23 | 560.41 | 460.72 | 85.15 |
| 2. GCC parser unit only (`gcc -O2 -c parser.tab.c`) | **1,835.71** | **1,756.01** | **1,621.23** | 200.41 |
| 3. GCC parser unit only (`gcc -O2 -c genai_parser.c`) | 3,010.12 | 2,888.19 | 2,699.51 | 305.94 |
| 4. GCC full build (`parser.tab.c` + `lex.yy.c` + `st.c`) | 6,658.23 | 6,149.64 | 3,671.75 | 2,362.35 |
| 5. GCC full build (`genai_parser.c` + `lex.yy.c` + `st.c`) | 9,494.20 | 8,693.02 | 5,945.35 | 2,889.72 |
| **Total Yacc Pipeline (Bison codegen + GCC full)** | **7,206.46** | — | — | — |
| **Total GenAI Pipeline (GCC full only)** | **9,494.20** | — | — | — |

**Analysis of Compilation Time (Counter-Intuitive Compiler Optimization Effect):**
Even though `genai_parser.c` has **half as many source lines** as `parser.tab.c`, GCC `-O2` takes **1.64× longer** to compile `genai_parser.c` (`3,010 ms` vs. `1,836 ms`) and produces a larger object file (`59,980 B` vs. `36,903 B`):
- `parser.tab.c` consists primarily of **constant integer data arrays** (`.rodata`) plus a single dispatch loop inside `yyparse()`, which requires minimal interprocedural optimization.
- `genai_parser.c` defines **40 `static` mutually-recursive functions**. Under `-O2`, GCC's interprocedural optimizer (`-finline-small-functions`, `-fipa-cp`, branch prediction, and CFG simplification) aggressively inlines helper functions (`peek_tok`, `advance_tok`, `expect_tok`, `emit`, leaf nonterminals) into callers, spending more compile-time effort on register allocation and CFG analysis — **directly trading extra compile time for higher runtime throughput**.

#### B. Execution Time Comparison on Very Large Generated DSL Programs

Large syntactically valid Cloud Infrastructure DSL programs were generated with [`tools/generate_large_dsl.py`](../tools/generate_large_dsl.py) (repeating a rich 56-line Cloud DSL block containing `try/catch`, `while`, `if/else`, parenthesized conditions, `switch/case/default`, both `for` variants, array indexing, arithmetic precedence, and built-in calls, while staying within the `m = 101` Symbol Table capacity).

##### Table 1 — Pure Parsing & Lexing Throughput (`--bench` mode, 5 interleaved runs, 0 disk-output bottleneck)

| Dataset | Lines | File Size | Tokens | Productions | Yacc Mean (ms) | GenAI Mean (ms) | Speedup (Y/G) | GenAI Throughput | Checksum Match |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `large_10k` | 10,104 | 0.23 MB | 57,726 | 80,967 | 41.23 | 43.70 | 0.94× *(startup-bound)* | 1.32M tok/s | **IDENTICAL** |
| `large_50k` | 50,424 | 1.14 MB | 288,126 | 404,247 | 100.53 | **92.77** | **1.08×** | 3.11M tok/s | **IDENTICAL** |
| `large_150k` | 151,224 | 3.43 MB | 864,126 | 1,212,447 | 233.30 | **221.00** | **1.06×** | 3.91M tok/s | **IDENTICAL** |
| `large_300k` | 302,424 | 6.85 MB | 1,728,126 | 2,424,747 | 416.52 | **362.67** | **1.15×** | 4.76M tok/s | **IDENTICAL** |
| `large_600k` | 604,824 | 13.70 MB | 3,456,126 | 4,849,347 | 761.62 | **659.48** | **1.15×** | 5.24M tok/s | **IDENTICAL** |
| **`large_1200k`** | **1,209,624** | **27.40 MB** | **6,912,126** | **9,698,547** | **1,972.03** | **1,597.82** | **1.23×** | **4.33M tok/s** | **IDENTICAL** |

```mermaid
xychart-beta
    title "Execution Time vs. DSL Program Size (Lower is Faster)"
    x-axis ["10k", "50k", "150k", "300k", "600k", "1200k"]
    y-axis "Mean Execution Time (ms)" 0 --> 2100
    bar [41.23, 100.53, 233.30, 416.52, 761.62, 1972.03]
    bar [43.70, 92.77, 221.00, 362.67, 659.48, 1597.82]
```
*(First bar per scale: Yacc/Bison `yacc_parser.exe`; second bar per scale: GenAI C `genai_parser.exe`.)*

##### Table 2 — Full Disk-Output Mode & PIF-Stream Mode (`large_50k`: 50,424 lines, 288,126 tokens, 404,247 productions, 3 runs)

| Execution Mode | Yacc/Bison Mean (ms) | GenAI C Mean (ms) | Equivalence | Observation |
| :--- | :---: | :---: | :---: | :--- |
| **Full Disk-Output (`--quiet`)** *(writes `productions.out`, `PIF.out`, `ST.out`)* | **1,029.69** | 1,149.82 | Byte-identical (`prod`, `PIF`, `ST`) | Dominated by ~950 ms of `fprintf` disk I/O (~22 MB written), masking pure parser speed differences |
| **PIF-Stream Parsing (`--pif --bench`)** *(reads 288k-row `PIF.out`)* | 450.17 | **434.97** | Identical checksum & count | Dominated by `fgets`/`strcmp` PIF line parsing; GenAI retains a slight ~3.5% edge |

**Analysis of Runtime Performance:**
- On small inputs (`10k` lines), process launch overhead (~25–30 ms on Windows) dominates, making both parsers effectively tied (`41.2 ms` vs. `43.7 ms`).
- As input grows to **300k–1.21M lines** (1.7M–6.9M tokens), both parsers scale linearly ($O(n)$), and the GenAI recursive-descent C parser consistently outperforms Bison by **15%–23%** (**374 ms faster** at 1.21M lines!).
- Why? Because GCC `-O2` compiles direct function-call transitions and specialized `switch`/branch predictions in `genai_parser.c` into tight, branch-predictor-friendly machine code, avoiding Bison's per-token indirect table lookups (`yypact[yystate] + yytoken`, `yycheck[yyn]`, `yytable[yyn]`, `yyr1[yyn]`, `yyr2[yyn]`, `yystos[yystate]`) and explicit state-stack pointer updates on every shift and reduction.

---

### 3.4 Code Size Comparison (LOC & Binary Footprint)

Because Requirement 3.1 revealed substantial syntactic differences between Bison's generated code and the GenAI-translated C code, a detailed code-size comparison was performed across source lines, logical code lines (SLOC), source bytes, compiled object files, and linked executables:

| Artifact | Total LOC | SLOC (Code Only) | Comments | Blank | Source Bytes |
| :--- | :---: | :---: | :---: | :---: | :---: |
| `src/yacc/parser.y` *(input grammar spec)* | 572 | 413 | 75 | 84 | 19,832 B |
| `src/yacc/parser.tab.c` *(Bison generated)* | 2,469 | 1,830 | 280 | 359 | 92,219 B |
| `src/yacc/parser.tab.h` *(Bison generated)* | 121 | 73 | 31 | 17 | 4,878 B |
| **Yacc/Bison Generated Total (`.c` + `.h`)** | **2,590** | **1,903** | **311** | **376** | **97,097 B** |
| `src/genai/genai_parser.c` *(GenAI C)* | 1,209 | 1,015 | 87 | 107 | 36,095 B |
| `src/genai/genai_parser.h` *(GenAI C)* | 80 | 66 | 9 | 5 | 2,126 B |
| **GenAI Translated Total (`.c` + `.h`)** | **1,289** | **1,081** | **96** | **112** | **38,221 B** |
| **Difference (GenAI vs. Bison Generated)** | **−1,301 (−50.2%)** | **−822 (−43.2%)** | **−215** | **−264** | **−58,876 B (−60.6%)** |

| Compiled Artifact | Yacc/Bison | GenAI C | Delta |
| :--- | :---: | :---: | :---: |
| Parser Object File (`parser.tab.o` vs. `genai_parser.o`) | **36,903 B** | 59,980 B | +23,077 B (+62.5%) |
| Linked Executable (`yacc_parser.exe` vs. `genai_parser.exe`) | **107,324 B** | 122,075 B | +14,751 B (+13.7%) |

**Key Takeaway on Code Size:**
- **In source form**, the GenAI-translated C parser is **2.01× smaller in total LOC** (`1,289` vs. `2,590`) and **2.54× smaller in raw source bytes** (`38.2 KB` vs. `97.1 KB`), eliminating ~1,300 lines of Bison boilerplate, portability macros, and LALR(1) table arrays.
- **In compiled machine code (`-O2`)**, Bison's compact static tables occupy less `.text` space (`36.9 KB` `.o`) than GCC's inlined recursive-descent functions (`60.0 KB` `.o`) — a classic **space-time trade-off** where GenAI's larger optimized `.text` section yields **1.23× faster execution** on multi-million-token inputs.

---

## Conclusions

1. **Feasibility & Correctness:** GenAI successfully translated a complete 107-production LALR(1) Yacc/Bison mini-DSL parser into clean, standalone, warning-free C11 code that is **100% behaviorally identical** to GNU Bison across all 107 grammar rules, valid/invalid programs, and both Lex and PIF input modes.
2. **Importance of Rigorous Validation:** Subtle semantic differences—specifically LALR(1) `$default` reduction ordering on trailing-token errors (BUG-01), unbounded parenthesized condition lookahead (BUG-02), and Bison State 230 `case`/`break` disambiguation (BUG-03)—cannot be caught by happy-path testing alone and required targeted differential edge-case testing.
3. **Practical Trade-Offs vs. Yacc/Bison:**
   - **GenAI C excels in:** readability, source compactness (**50.2% fewer LOC**), zero dependency on external parser generators at build time, and peak runtime throughput (**1.15×–1.23× faster** on 300k–1.21M line inputs).
   - **Yacc/Bison excels in:** automatic formal conflict checking (mathematical proof of 0 shift/reduce and 0 reduce/reduce conflicts when the grammar evolves), faster `-O2` C compilation time, and smaller compiled object footprint.
