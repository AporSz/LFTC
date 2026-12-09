#!/usr/bin/env python3
"""Requirement 3.2 — Automated Behavioral Comparison: GenAI C LL(1) vs Yacc/Bison LALR(1).

Compiles the untouched GenAI C parser (hw8/genAI/main.c), the untouched Yacc/Bison
parser (hw8/professional yacc/y.tab.c + lex.yy.c), and the Flex DSL scanner
(hw8/professional yacc/g2_lexer.c) into a temporary Linux/local directory, then
runs a comprehensive behavioral test suite covering:

  1. Existing sample program (hw8/PIF.csv + hw8/ST.csv)
  2. Minimal valid program (x = 10)
  3. Full-grammar coverage program (all 87/87 productions of hw8/g2.txt)
  4. Empty valid program (header-only PIF.csv + ST.csv)
  5. Teammate negative fixture (hw8/PIF_bad.csv — blank line + missing 'for')
  6. Five clean syntax errors (valid PIF/ST scanned from malformed DSL)
  7. ST.csv integrity checks (missing ST index, non-symbol ST index != -1)
  8. Right-recursion stress test (flat 10,000-statement list exposing Bison's
     YYMAXDEPTH=10000 stack exhaustion vs GenAI's acceptance)
  9. Exact row-by-row comparison of parse_tree_g2.csv for every accepted case

Outputs a concise console report and writes structured JSON to
hw8/testing/r3_behavioral_results.json.
"""

from __future__ import annotations

import csv
import json
import re
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

TESTING_DIR = Path(__file__).resolve().parent
HW8_DIR = TESTING_DIR.parent
GENAI_DIR = HW8_DIR / "genAI"
YACC_DIR = HW8_DIR / "professional yacc"

sys.dont_write_bytecode = True
sys.path.insert(0, str(TESTING_DIR))
import generate_large_dsl as dsl_gen


TRACE_LINE_RE = re.compile(r"^(\d+)\.\s+(.+)$")


def run_cmd(cmd: list[str], cwd: Path | None = None) -> tuple[int, str, str, float]:
    t0 = time.perf_counter()
    proc = subprocess.run(
        cmd,
        cwd=cwd,
        text=True,
        capture_output=True,
        check=False,
    )
    elapsed = time.perf_counter() - t0
    return proc.returncode, proc.stdout, proc.stderr, elapsed


def compile_binaries(build_dir: Path) -> tuple[Path, Path, Path]:
    genai_bin = build_dir / "c_parser"
    yacc_bin = build_dir / "hw8_parser"
    scanner_bin = build_dir / "g2_scanner"

    builds = [
        (
            "GenAI C parser",
            [
                "gcc", "-O2", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
                str(GENAI_DIR / "main.c"), "-o", str(genai_bin),
            ],
        ),
        (
            "Yacc/Bison parser",
            [
                "gcc", "-O2", "-D_POSIX_C_SOURCE=200809L",
                "-DHW8_PARSE_TREE_OPERATORS", "-std=c11",
                "-Wall", "-Wextra", "-Wpedantic",
                str(YACC_DIR / "y.tab.c"), str(YACC_DIR / "lex.yy.c"),
                "-o", str(yacc_bin),
            ],
        ),
        (
            "Flex g2 scanner",
            [
                "gcc", "-O2", "-D_POSIX_C_SOURCE=200809L", "-std=c11",
                "-Wall", "-Wextra", "-Wpedantic",
                str(YACC_DIR / "g2_lexer.c"), "-o", str(scanner_bin),
            ],
        ),
    ]

    for label, cmd in builds:
        rc, out, err, _ = run_cmd(cmd)
        if rc != 0:
            raise RuntimeError(f"Failed to compile {label}:\n{out}\n{err}")

    return genai_bin, yacc_bin, scanner_bin


def scan_dsl(scanner_bin: Path, source_text: str, work_dir: Path, stem: str) -> tuple[Path, Path]:
    src_path = work_dir / f"{stem}.dsl"
    pif_path = work_dir / f"{stem}_PIF.csv"
    st_path = work_dir / f"{stem}_ST.csv"
    src_path.write_text(source_text, encoding="utf-8")
    rc, out, err, _ = run_cmd([str(scanner_bin), str(src_path), str(pif_path), str(st_path)])
    if rc != 0:
        raise RuntimeError(f"g2_scanner failed on {stem}:\n{out}\n{err}")
    return pif_path, st_path


def count_pif_stats(pif_path: Path) -> tuple[int, int]:
    """Return (total_tokens, wrapper_tokens) where wrapper_tokens are id/number/string."""
    total = 0
    wrappers = 0
    with pif_path.open(newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            cat = row.get("Token/Category", "")
            if not cat:
                continue
            total += 1
            if cat in ("id", "number", "string"):
                wrappers += 1
    return total, wrappers


def read_parse_tree_rows(path: Path) -> list[tuple[int, str, int, int]]:
    expected = ["Index", "Symbol", "Father Index", "Right Sibling Index"]
    with path.open(newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != expected:
            raise ValueError(f"{path}: unexpected parse-tree CSV header {reader.fieldnames!r}")
        return [
            (
                int(row["Index"]),
                row["Symbol"],
                int(row["Father Index"]),
                int(row["Right Sibling Index"]),
            )
            for row in reader
        ]


def run_genai(genai_bin: Path, env_root: Path, pif_path: Path) -> dict:
    out_dir = env_root / "hw8" / "genAI"
    prod_csv = out_dir / "productions_g2.csv"
    tree_csv = out_dir / "parse_tree_g2.csv"
    prod_csv.unlink(missing_ok=True)
    tree_csv.unlink(missing_ok=True)

    rc, out, err, elapsed = run_cmd([str(genai_bin), "g2", str(pif_path)], cwd=env_root)

    productions: list[int] = []
    tree_rows = None
    if rc == 0 and prod_csv.exists():
        with prod_csv.open(newline="", encoding="utf-8") as f:
            for row in csv.DictReader(f):
                productions.append(int(row["Production Number"]))
    if rc == 0 and tree_csv.exists():
        tree_rows = read_parse_tree_rows(tree_csv)

    return {
        "exit_code": rc,
        "accepted": rc == 0,
        "elapsed_sec": round(elapsed, 6),
        "production_count": len(productions),
        "unique_productions": sorted(set(productions)),
        "productions_head": productions[:10],
        "productions_tail": productions[-5:],
        "tree_nodes": len(tree_rows) if tree_rows is not None else 0,
        "parse_tree_rows": tree_rows,
        "stdout": out.strip(),
        "stderr": err.strip(),
    }


def run_yacc(
    yacc_bin: Path, pif_path: Path, st_path: Path, tree_csv: Path
) -> dict:
    tree_csv.unlink(missing_ok=True)
    rc, out, err, elapsed = run_cmd([str(yacc_bin), "--pif", str(pif_path), str(st_path)])
    traces: list[str] = []
    for line in out.splitlines():
        m = TRACE_LINE_RE.match(line.strip())
        if m:
            traces.append(m.group(2))
    tree_rows = read_parse_tree_rows(tree_csv) if rc == 0 and tree_csv.exists() else None

    return {
        "exit_code": rc,
        "accepted": rc == 0,
        "elapsed_sec": round(elapsed, 6),
        "reduction_count": len(traces),
        "traces_head": traces[:10],
        "traces_tail": traces[-5:],
        "logical_op_traces": [t for t in traces if t.startswith("logical_op ->")],
        "tree_nodes": len(tree_rows) if tree_rows is not None else 0,
        "parse_tree_rows": tree_rows,
        "stderr": err.strip(),
    }


def prepare_genai_env(env_root: Path) -> None:
    (env_root / "hw8" / "genAI").mkdir(parents=True, exist_ok=True)
    for name in ("g1.txt", "g2.txt", "g3.txt", "input_for_g1.txt", "PIF.csv", "ST.csv", "PIF_bad.csv"):
        shutil.copy2(HW8_DIR / name, env_root / "hw8" / name)


def main() -> int:
    results: list[dict] = []

    with tempfile.TemporaryDirectory(prefix="hw8-r3-behavioral-") as tmp:
        tmp_root = Path(tmp)
        build_dir = tmp_root / "bin"
        build_dir.mkdir()
        env_root = tmp_root / "genai_env"
        prepare_genai_env(env_root)
        cases_dir = tmp_root / "cases"
        cases_dir.mkdir()

        genai_bin, yacc_bin, scanner_bin = compile_binaries(build_dir)
        print("Compiled GenAI C parser, Yacc/Bison parser, and Flex scanner cleanly.\n")

        def run_case(
            case_id: str,
            category: str,
            description: str,
            pif_path: Path,
            st_path: Path,
            expect_genai: bool,
            expect_yacc: bool,
            check_full_coverage: bool = False,
        ) -> None:
            tokens, wrappers = count_pif_stats(pif_path)
            g = run_genai(genai_bin, env_root, pif_path)
            y = run_yacc(
                yacc_bin,
                pif_path,
                st_path,
                yacc_bin.parent / "parse_tree_g2.csv",
            )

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

            entry = {
                "id": case_id,
                "category": category,
                "description": description,
                "tokens": tokens,
                "wrapper_tokens": wrappers,
                "expect_genai": expect_genai,
                "expect_yacc": expect_yacc,
                "genai": {
                    k: v
                    for k, v in g.items()
                    if k not in ("unique_productions", "parse_tree_rows")
                },
                "genai_unique_production_count": len(g["unique_productions"]),
                "yacc": {k: v for k, v in y.items() if k != "parse_tree_rows"},
                "derivation_count_invariant_holds": invariant_ok,
                "parse_tree_csv_match": parse_tree_csv_match,
                "coverage_missing_productions": coverage_missing,
                "status": "PASS" if ok else "FAIL",
            }
            results.append(entry)

            status = "PASS" if ok else "FAIL"
            print(f"[{status}] {case_id} ({category}): {description}")
            print(
                f"       GenAI: accepted={g['accepted']} prods={g['production_count']} "
                f"tree_nodes={g['tree_nodes']} time={g['elapsed_sec']:.4f}s"
                + (f" err={g['stderr']!r}" if g["stderr"] else "")
            )
            print(
                f"       Yacc : accepted={y['accepted']} reductions={y['reduction_count']} "
                f"tree_nodes={y['tree_nodes']} time={y['elapsed_sec']:.4f}s"
                + (f" err={y['stderr']!r}" if y["stderr"] else "")
            )
            if invariant_ok is not None:
                print(
                    f"       Count invariant: {g['production_count']} - {wrappers} "
                    f"== {y['reduction_count']} ({'OK' if invariant_ok else 'MISMATCH'})"
                )
                if parse_tree_csv_match:
                    print(
                        f"       Parse-tree CSV: exact row match "
                        f"({g['tree_nodes']} rows)"
                    )
                else:
                    print("       Parse-tree CSV: MISMATCH")
                    genai_rows = g["parse_tree_rows"] or []
                    yacc_rows = y["parse_tree_rows"] or []
                    for row_number, (genai_row, yacc_row) in enumerate(
                        zip(genai_rows, yacc_rows), start=1
                    ):
                        if genai_row != yacc_row:
                            print(
                                f"         First difference at row {row_number}: "
                                f"GenAI={genai_row!r}, Yacc={yacc_row!r}"
                            )
                            break
                    else:
                        if len(genai_rows) != len(yacc_rows):
                            print(
                                f"         Row counts differ: GenAI={len(genai_rows)}, "
                                f"Yacc={len(yacc_rows)}"
                            )
            if check_full_coverage:
                print(
                    f"       Grammar coverage: {len(g['unique_productions'])}/87 productions "
                    f"(missing: {coverage_missing})"
                )
                print(f"       Yacc logical_op traces: {y['logical_op_traces']}")
            print()

        # 1. Existing sample program (hw8/PIF.csv + hw8/ST.csv)
        run_case(
            "V1_existing_sample",
            "valid",
            "Standard hw8/input_for_g2.txt (PIF.csv + ST.csv)",
            HW8_DIR / "PIF.csv",
            HW8_DIR / "ST.csv",
            expect_genai=True,
            expect_yacc=True,
        )

        # 2. Minimal valid program (x = 10)
        pif_min, st_min = scan_dsl(scanner_bin, "x = 10\n", cases_dir, "minimal")
        run_case(
            "V2_minimal",
            "valid",
            "Minimal valid assignment: x = 10",
            pif_min,
            st_min,
            expect_genai=True,
            expect_yacc=True,
        )

        # 3. Full 87/87 grammar coverage program
        pif_cov, st_cov = scan_dsl(
            scanner_bin, dsl_gen.FULL_COVERAGE_PROGRAM, cases_dir, "full_coverage"
        )
        run_case(
            "V3_full_coverage",
            "valid",
            "Full grammar coverage exercising all 87 productions of g2.txt (incl. && and ||)",
            pif_cov,
            st_cov,
            expect_genai=True,
            expect_yacc=True,
            check_full_coverage=True,
        )

        # 4. Empty valid program
        pif_empty = cases_dir / "empty_PIF.csv"
        st_empty = cases_dir / "empty_ST.csv"
        pif_empty.write_text("Position,Token/Category,ST Index\n", encoding="utf-8")
        st_empty.write_text("ST Index,Lexeme\n", encoding="utf-8")
        run_case(
            "V4_empty_program",
            "valid",
            "Empty program (header-only PIF.csv + ST.csv -> statements -> epsilon)",
            pif_empty,
            st_empty,
            expect_genai=True,
            expect_yacc=True,
        )

        # 5. Teammate negative fixture: hw8/PIF_bad.csv (blank line 15 + missing 'for')
        run_case(
            "N1_PIF_bad_blank_line",
            "invalid-divergence",
            "hw8/PIF_bad.csv (deleted token row left as blank line 15)",
            HW8_DIR / "PIF_bad.csv",
            HW8_DIR / "ST.csv",
            expect_genai=False,
            expect_yacc=False,
        )

        # 6. Five clean syntax errors (no blank PIF rows)
        syntax_error_cases = [
            ("N2_missing_assign_op", "Missing '=' operator: x 10", "x 10\n"),
            ("N3_unclosed_brace", "Unclosed block brace: for i in 10 { x = i", "for i in 10 { x = i\n"),
            ("N4_load_missing_comma", "Missing comma in load(): load(img \"a.png\")", 'load(img "a.png")\n'),
            ("N5_invalid_prefix_plus", "Invalid unary '+': x = + 1", "x = + 1\n"),
            ("N6_orphan_else", "Orphan else block: else { x = 1 }", "else { x = 1 }\n"),
        ]
        for cid, desc, src in syntax_error_cases:
            pif_e, st_e = scan_dsl(scanner_bin, src, cases_dir, cid)
            run_case(cid, "invalid-syntax", desc, pif_e, st_e, expect_genai=False, expect_yacc=False)

        # 7. ST.csv integrity divergence tests
        pif_bad_st = cases_dir / "bad_st_index_PIF.csv"
        st_bad_st = cases_dir / "bad_st_index_ST.csv"
        pif_bad_st.write_text(
            'Position,Token/Category,ST Index\n0,"id",99\n1,"=",-1\n2,"number",0\n',
            encoding="utf-8",
        )
        st_bad_st.write_text('ST Index,Lexeme\n0,"10"\n', encoding="utf-8")
        run_case(
            "D1_missing_st_index",
            "divergence-st",
            "Valid token stream but id points to non-existent ST Index 99",
            pif_bad_st,
            st_bad_st,
            expect_genai=True,   # GenAI ignores ST.csv
            expect_yacc=False,   # Yacc validates ST Index against ST.csv
        )

        pif_nonsym_st = cases_dir / "nonsym_st_PIF.csv"
        st_nonsym_st = cases_dir / "nonsym_st_ST.csv"
        pif_nonsym_st.write_text(
            'Position,Token/Category,ST Index\n0,"id",0\n1,"=",0\n2,"number",1\n',
            encoding="utf-8",
        )
        st_nonsym_st.write_text('ST Index,Lexeme\n0,"x"\n1,"10"\n', encoding="utf-8")
        run_case(
            "D2_operator_with_st_index",
            "divergence-st",
            "Operator '=' has ST Index 0 instead of -1",
            pif_nonsym_st,
            st_nonsym_st,
            expect_genai=True,   # GenAI ignores ST Index column
            expect_yacc=False,   # Yacc requires ST Index == -1 for non-symbol tokens
        )

        # 8. Stress / right-recursion stack limit test (flat 10,000 statements)
        flat_10k = dsl_gen.generate_flat(10000)
        pif_10k, st_10k = scan_dsl(scanner_bin, flat_10k, cases_dir, "flat_10k")
        run_case(
            "S1_flat_10k_yymaxdepth",
            "divergence-stress",
            "Flat 10,000 top-level statements (exposes Bison YYMAXDEPTH=10000 stack exhaustion)",
            pif_10k,
            st_10k,
            expect_genai=True,   # GenAI heap-allocates tree & stack (slow O(N^2), but succeeds)
            expect_yacc=False,   # Bison fails with "Syntax error: memory exhausted"
        )

    out_json = TESTING_DIR / "r3_behavioral_results.json"
    out_json.write_text(json.dumps(results, indent=2), encoding="utf-8")

    passed = sum(1 for r in results if r["status"] == "PASS")
    print(f"Summary: {passed}/{len(results)} behavioral verification cases matched expectations.")
    print(f"Detailed results written to {out_json}")
    return 0 if passed == len(results) else 1


if __name__ == "__main__":
    raise SystemExit(main())
