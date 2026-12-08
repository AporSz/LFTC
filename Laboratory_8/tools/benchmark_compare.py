#!/usr/bin/env python3
"""
Laboratory 8 - Validation, LOC, Compilation & Execution Benchmark Harness
Compares the reference Yacc/Bison parser against the GenAI-translated C parser
for the Cloud Infrastructure mini-DSL.
"""

import argparse
import json
import os
import re
import statistics
import subprocess
import sys
import time

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LAB6_TOOLS = os.path.normpath(os.path.join(BASE_DIR, "..", "Laboratory_6", "tools"))
BIN_DIR = os.path.join(BASE_DIR, "bin")
SRC_DIR = os.path.join(BASE_DIR, "src")
TESTS_DIR = os.path.join(BASE_DIR, "tests")
OUT_DIR = os.path.join(BASE_DIR, "output")

YACC_EXE = os.path.join(BIN_DIR, "yacc_parser.exe")
GENAI_EXE = os.path.join(BIN_DIR, "genai_parser.exe")
WIN_BISON = os.path.join(LAB6_TOOLS, "win_bison.exe")

sys.path.insert(0, os.path.join(BASE_DIR, "tools"))
from generate_large_dsl import generate_program


def count_loc(filepath: str) -> dict:
    """Count total lines, non-blank lines, comment lines, SLOC, and bytes for a C/Yacc file."""
    with open(filepath, "r", encoding="utf-8", errors="replace") as f:
        lines = f.readlines()

    total = len(lines)
    blank = 0
    comment = 0
    code = 0
    in_block_comment = False

    for raw in lines:
        s = raw.strip()
        if not s:
            blank += 1
            continue

        if in_block_comment:
            comment += 1
            if "*/" in s:
                in_block_comment = False
            continue

        if s.startswith("//"):
            comment += 1
            continue

        if s.startswith("/*"):
            comment += 1
            if "*/" not in s[2:]:
                in_block_comment = True
            continue

        code += 1
        # Track block comment opening after code on same line
        idx = s.find("/*")
        if idx != -1 and "*/" not in s[idx + 2:]:
            in_block_comment = True

    return {
        "file": os.path.relpath(filepath, BASE_DIR),
        "total_lines": total,
        "blank_lines": blank,
        "comment_lines": comment,
        "sloc": code,
        "bytes": os.path.getsize(filepath),
    }


def run_validation() -> dict:
    print("\n" + "=" * 78)
    print("  REQUIREMENT 2 & 3.2: FUNCTIONAL & BEHAVIORAL EQUIVALENCE VALIDATION")
    print("=" * 78)
    os.makedirs(OUT_DIR, exist_ok=True)

    test_cases = [
        ("program1.cloud.txt", 0),
        ("program2.cloud.txt", 0),
        ("edge_cases_valid.cloud.txt", 0),
        ("program3_errors.cloud.txt", 1),
        ("edge_cases_syntax_err1.cloud.txt", 1),
        ("edge_cases_syntax_err2.cloud.txt", 1),
        ("edge_cases_syntax_err3.cloud.txt", 1),
        ("edge_cases_syntax_err4.cloud.txt", 1),
        ("edge_cases_syntax_err5.cloud.txt", 1),
    ]

    results = []
    all_passed = True

    for name, expected_rc in test_cases:
        stem = name.replace(".cloud.txt", "")
        src = os.path.join(TESTS_DIR, name)

        yp = os.path.join(OUT_DIR, f"{stem}_yacc_prod.out")
        ypif = os.path.join(OUT_DIR, f"{stem}_yacc_PIF.out")
        yst = os.path.join(OUT_DIR, f"{stem}_yacc_ST.out")

        gp = os.path.join(OUT_DIR, f"{stem}_genai_prod.out")
        gpif = os.path.join(OUT_DIR, f"{stem}_genai_PIF.out")
        gst = os.path.join(OUT_DIR, f"{stem}_genai_ST.out")

        r_y = subprocess.run([YACC_EXE, "--quiet", src, yp, ypif, yst], capture_output=True, text=True)
        r_g = subprocess.run([GENAI_EXE, "--quiet", src, gp, gpif, gst], capture_output=True, text=True)

        prod_y = open(yp, "rb").read()
        prod_g = open(gp, "rb").read()
        pif_y = open(ypif, "rb").read()
        pif_g = open(gpif, "rb").read()
        st_y = open(yst, "rb").read()
        st_g = open(gst, "rb").read()

        rc_ok = (r_y.returncode == expected_rc and r_g.returncode == expected_rc)
        prod_eq = (prod_y == prod_g)
        pif_eq = (pif_y == pif_g)
        st_eq = (st_y == st_g)
        err_eq = (r_y.stderr.strip() == r_g.stderr.strip())

        pif_mode_ok = True
        if expected_rc == 0:
            yp2 = os.path.join(OUT_DIR, f"{stem}_yacc_pifmode_prod.out")
            gp2 = os.path.join(OUT_DIR, f"{stem}_genai_pifmode_prod.out")
            ry2 = subprocess.run([YACC_EXE, "--pif", "--quiet", ypif, yp2], capture_output=True, text=True)
            rg2 = subprocess.run([GENAI_EXE, "--pif", "--quiet", gpif, gp2], capture_output=True, text=True)
            pif_mode_ok = (
                ry2.returncode == 0
                and rg2.returncode == 0
                and open(yp2, "rb").read() == prod_y
                and open(gp2, "rb").read() == prod_y
            )

        passed = rc_ok and prod_eq and err_eq and pif_mode_ok and (expected_rc != 0 or (pif_eq and st_eq))
        if not passed:
            all_passed = False

        n_prods = len(prod_y.decode(errors="replace").split())
        tag = "PASS" if passed else "FAIL"
        print(
            f"[{tag}] {name:34s} | rc(Y/G)={r_y.returncode}/{r_g.returncode} | "
            f"prods={n_prods:4d} eq={str(prod_eq):5s} | pif_eq={str(pif_eq):5s} | "
            f"st_eq={str(st_eq):5s} | pif_mode={str(pif_mode_ok):5s} | err_eq={str(err_eq):5s}"
        )
        if not err_eq:
            print(f"       Yacc  stderr: {r_y.stderr.strip()!r}")
            print(f"       GenAI stderr: {r_g.stderr.strip()!r}")
        if not prod_eq:
            py_t = prod_y.decode(errors="replace").split()
            pg_t = prod_g.decode(errors="replace").split()
            print(f"       Prod lengths: Yacc={len(py_t)}, GenAI={len(pg_t)}")
            for idx, (a, b) in enumerate(zip(py_t, pg_t)):
                if a != b:
                    print(f"       First diff at index {idx}: Yacc={a} vs GenAI={b}")
                    break

        results.append({
            "test": name,
            "expected_rc": expected_rc,
            "yacc_rc": r_y.returncode,
            "genai_rc": r_g.returncode,
            "productions": n_prods,
            "prod_identical": prod_eq,
            "pif_identical": pif_eq,
            "st_identical": st_eq,
            "pif_mode_identical": pif_mode_ok,
            "stderr_identical": err_eq,
            "yacc_stderr": r_y.stderr.strip(),
            "genai_stderr": r_g.stderr.strip(),
            "passed": passed,
        })

    # Verify 107/107 production coverage on edge_cases_valid.cloud.txt
    edge_prods = set(
        int(x)
        for x in open(os.path.join(OUT_DIR, "edge_cases_valid_genai_prod.out"), "r").read().split()
    )
    missing = sorted(set(range(1, 108)) - edge_prods)
    print(f"\nGrammar Rule Coverage (edge_cases_valid.cloud.txt): {len(edge_prods)}/107 productions covered (missing: {missing})")
    if missing:
        all_passed = False

    print(f"OVERALL VALIDATION STATUS: {'ALL PASSED' if all_passed else 'FAILED'}")
    return {
        "all_passed": all_passed,
        "coverage_count": len(edge_prods),
        "missing_rules": missing,
        "cases": results,
    }


def run_loc_comparison() -> dict:
    print("\n" + "=" * 78)
    print("  REQUIREMENT 3.4: CODE SIZE COMPARISON (LOC & BINARY SIZE)")
    print("=" * 78)

    files = {
        "yacc_spec": os.path.join(SRC_DIR, "yacc", "parser.y"),
        "yacc_tab_c": os.path.join(SRC_DIR, "yacc", "parser.tab.c"),
        "yacc_tab_h": os.path.join(SRC_DIR, "yacc", "parser.tab.h"),
        "genai_c": os.path.join(SRC_DIR, "genai", "genai_parser.c"),
        "genai_h": os.path.join(SRC_DIR, "genai", "genai_parser.h"),
        "common_lex_c": os.path.join(SRC_DIR, "common", "lex.yy.c"),
        "common_st_c": os.path.join(SRC_DIR, "common", "st.c"),
        "common_st_h": os.path.join(SRC_DIR, "common", "st.h"),
    }

    metrics = {k: count_loc(p) for k, p in files.items()}

    # Also build object files to compare compiled parser unit sizes
    yacc_obj = os.path.join(BIN_DIR, "parser.tab.o")
    genai_obj = os.path.join(BIN_DIR, "genai_parser.o")
    subprocess.run(
        ["gcc", "-O2", "-c", f"-I{os.path.join(SRC_DIR, 'common')}", f"-I{os.path.join(SRC_DIR, 'yacc')}",
         files["yacc_tab_c"], "-o", yacc_obj],
        check=True,
    )
    subprocess.run(
        ["gcc", "-O2", "-c", "-DUSE_GENAI_PARSER", f"-I{os.path.join(SRC_DIR, 'common')}", f"-I{os.path.join(SRC_DIR, 'genai')}",
         files["genai_c"], "-o", genai_obj],
        check=True,
    )

    yacc_gen_total = metrics["yacc_tab_c"]["total_lines"] + metrics["yacc_tab_h"]["total_lines"]
    yacc_gen_sloc = metrics["yacc_tab_c"]["sloc"] + metrics["yacc_tab_h"]["sloc"]
    yacc_gen_bytes = metrics["yacc_tab_c"]["bytes"] + metrics["yacc_tab_h"]["bytes"]

    genai_total = metrics["genai_c"]["total_lines"] + metrics["genai_h"]["total_lines"]
    genai_sloc = metrics["genai_c"]["sloc"] + metrics["genai_h"]["sloc"]
    genai_bytes = metrics["genai_c"]["bytes"] + metrics["genai_h"]["bytes"]

    print(f"{'Artifact':<30s} | {'Total':>7s} | {'SLOC':>7s} | {'Comments':>8s} | {'Blank':>6s} | {'Bytes':>9s}")
    print("-" * 78)
    for k in ["yacc_spec", "yacc_tab_c", "yacc_tab_h", "genai_c", "genai_h"]:
        m = metrics[k]
        print(f"{m['file']:<30s} | {m['total_lines']:>7d} | {m['sloc']:>7d} | {m['comment_lines']:>8d} | {m['blank_lines']:>6d} | {m['bytes']:>9,d}")
    print("-" * 78)
    print(f"{'Yacc/Bison Generated (.c+.h)':<30s} | {yacc_gen_total:>7d} | {yacc_gen_sloc:>7d} | {'':>8s} | {'':>6s} | {yacc_gen_bytes:>9,d}")
    print(f"{'GenAI Translated (.c+.h)':<30s} | {genai_total:>7d} | {genai_sloc:>7d} | {'':>8s} | {'':>6s} | {genai_bytes:>9,d}")
    print(f"Reduction (Total LOC): {(1 - genai_total / yacc_gen_total) * 100:.1f}% fewer lines ({yacc_gen_total / genai_total:.2f}x smaller)")
    print(f"Reduction (SLOC):      {(1 - genai_sloc / yacc_gen_sloc) * 100:.1f}% fewer SLOC  ({yacc_gen_sloc / genai_sloc:.2f}x smaller)")

    bin_sizes = {
        "yacc_obj_bytes": os.path.getsize(yacc_obj),
        "genai_obj_bytes": os.path.getsize(genai_obj),
        "yacc_exe_bytes": os.path.getsize(YACC_EXE),
        "genai_exe_bytes": os.path.getsize(GENAI_EXE),
    }
    print(f"\nCompiled Object Size : parser.tab.o = {bin_sizes['yacc_obj_bytes']:,} B  vs  genai_parser.o = {bin_sizes['genai_obj_bytes']:,} B")
    print(f"Compiled Binary Size : yacc_parser.exe = {bin_sizes['yacc_exe_bytes']:,} B  vs  genai_parser.exe = {bin_sizes['genai_exe_bytes']:,} B")

    return {
        "files": metrics,
        "yacc_generated_total_loc": yacc_gen_total,
        "yacc_generated_sloc": yacc_gen_sloc,
        "yacc_generated_bytes": yacc_gen_bytes,
        "genai_total_loc": genai_total,
        "genai_sloc": genai_sloc,
        "genai_bytes": genai_bytes,
        "binaries": bin_sizes,
    }


def time_cmd(cmd: list[str], cwd: str = None, runs: int = 5) -> dict:
    times_ms = []
    for _ in range(runs):
        t0 = time.perf_counter()
        res = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True)
        dt = (time.perf_counter() - t0) * 1000.0
        if res.returncode != 0:
            raise RuntimeError(f"Command failed: {cmd}\n{res.stderr}")
        times_ms.append(dt)
    return {
        "runs": runs,
        "times_ms": [round(x, 2) for x in times_ms],
        "mean_ms": round(statistics.mean(times_ms), 2),
        "median_ms": round(statistics.median(times_ms), 2),
        "min_ms": round(min(times_ms), 2),
        "max_ms": round(max(times_ms), 2),
        "stdev_ms": round(statistics.stdev(times_ms), 2) if len(times_ms) > 1 else 0.0,
    }


def run_compile_benchmark(runs: int = 5) -> dict:
    print("\n" + "=" * 78)
    print(f"  REQUIREMENT 3.3A: COMPILATION TIME COMPARISON ({runs} runs each)")
    print("=" * 78)

    yacc_dir = os.path.join(SRC_DIR, "yacc")
    genai_dir = os.path.join(SRC_DIR, "genai")
    common_dir = os.path.join(SRC_DIR, "common")

    bison_t = time_cmd([WIN_BISON, "-d", "parser.y"], cwd=yacc_dir, runs=runs)
    yacc_unit_t = time_cmd(
        ["gcc", "-O2", "-c", f"-I{common_dir}", f"-I{yacc_dir}",
         os.path.join(yacc_dir, "parser.tab.c"), "-o", os.path.join(BIN_DIR, "tmp_yacc.o")],
        runs=runs,
    )
    genai_unit_t = time_cmd(
        ["gcc", "-O2", "-c", "-DUSE_GENAI_PARSER", f"-I{common_dir}", f"-I{genai_dir}",
         os.path.join(genai_dir, "genai_parser.c"), "-o", os.path.join(BIN_DIR, "tmp_genai.o")],
        runs=runs,
    )
    yacc_full_t = time_cmd(
        ["gcc", "-O2", f"-I{common_dir}", f"-I{yacc_dir}",
         os.path.join(yacc_dir, "parser.tab.c"),
         os.path.join(common_dir, "lex.yy.c"),
         os.path.join(common_dir, "st.c"),
         "-o", os.path.join(BIN_DIR, "yacc_parser.exe")],
        runs=runs,
    )
    genai_full_t = time_cmd(
        ["gcc", "-O2", "-DUSE_GENAI_PARSER", f"-I{common_dir}", f"-I{genai_dir}",
         os.path.join(genai_dir, "genai_parser.c"),
         os.path.join(common_dir, "lex.yy.c"),
         os.path.join(common_dir, "st.c"),
         "-o", os.path.join(BIN_DIR, "genai_parser.exe")],
        runs=runs,
    )

    # Clean temp object files
    for f in ["tmp_yacc.o", "tmp_genai.o"]:
        p = os.path.join(BIN_DIR, f)
        if os.path.exists(p):
            os.remove(p)

    yacc_total_pipeline = round(bison_t["mean_ms"] + yacc_full_t["mean_ms"], 2)

    print(f"{'Build Stage':<42s} | {'Mean (ms)':>10s} | {'Median':>9s} | {'Min':>9s} | {'StdDev':>8s}")
    print("-" * 88)
    rows = [
        ("1. Bison codegen (win_bison -d parser.y)", bison_t),
        ("2. GCC parser unit only (parser.tab.c)", yacc_unit_t),
        ("3. GCC parser unit only (genai_parser.c)", genai_unit_t),
        ("4. GCC full build (Yacc + Lex + ST)", yacc_full_t),
        ("5. GCC full build (GenAI + Lex + ST)", genai_full_t),
    ]
    for label, d in rows:
        print(f"{label:<42s} | {d['mean_ms']:>10.2f} | {d['median_ms']:>9.2f} | {d['min_ms']:>9.2f} | {d['stdev_ms']:>8.2f}")
    print("-" * 88)
    print(f"Total Yacc pipeline (Bison + GCC full) : {yacc_total_pipeline:.2f} ms")
    print(f"Total GenAI pipeline (GCC full only)   : {genai_full_t['mean_ms']:.2f} ms  ({yacc_total_pipeline / genai_full_t['mean_ms']:.2f}x faster)")
    print(f"Parser-only GCC compile speedup        : {yacc_unit_t['mean_ms'] / genai_unit_t['mean_ms']:.2f}x faster (GenAI vs Bison C)")

    return {
        "bison_codegen": bison_t,
        "yacc_unit_gcc": yacc_unit_t,
        "genai_unit_gcc": genai_unit_t,
        "yacc_full_gcc": yacc_full_t,
        "genai_full_gcc": genai_full_t,
        "yacc_total_pipeline_mean_ms": yacc_total_pipeline,
    }


def parse_bench_line(stdout: str) -> dict:
    m = re.search(r"RESULT=(\d+)\s+PRODUCTIONS=(\d+)\s+CHECKSUM=(\d+)\s+TOKENS=(\d+)", stdout)
    if not m:
        raise ValueError(f"Unexpected bench output: {stdout!r}")
    return {
        "result": int(m.group(1)),
        "productions": int(m.group(2)),
        "checksum": int(m.group(3)),
        "tokens": int(m.group(4)),
    }


def run_exec_benchmark(runs: int = 5) -> dict:
    print("\n" + "=" * 78)
    print(f"  REQUIREMENT 3.3B: EXECUTION TIME ON LARGE DSL PROGRAMS ({runs} runs each)")
    print("=" * 78)

    bench_dir = os.path.join(OUT_DIR, "bench_programs")
    os.makedirs(bench_dir, exist_ok=True)

    # Multi-scale DSL programs (each block = 56 lines, ~360 tokens, ~800 productions)
    scales = [
        ("large_10k", 180),     # ~10,100 lines
        ("large_50k", 900),     # ~50,400 lines
        ("large_150k", 2700),   # ~151,200 lines
        ("large_300k", 5400),   # ~302,400 lines
        ("large_600k", 10800),  # ~604,800 lines
        ("large_1200k", 21600), # ~1,209,600 lines (~27.4 MB)
    ]

    exec_results = []

    print(f"{'Dataset':<12s} | {'Lines':>8s} | {'Size MB':>7s} | {'Tokens':>9s} | {'Yacc (ms)':>10s} | {'GenAI (ms)':>10s} | {'Ratio Y/G':>9s} | {'Equiv'}")
    print("-" * 92)

    for label, blocks in scales:
        src_path = os.path.join(bench_dir, f"{label}.cloud.txt")
        lines, size_bytes = generate_program(blocks, src_path)

        # Warmup run & equivalence check
        ry_w = subprocess.run([YACC_EXE, "--bench", src_path], capture_output=True, text=True, check=True)
        rg_w = subprocess.run([GENAI_EXE, "--bench", src_path], capture_output=True, text=True, check=True)
        info_y = parse_bench_line(ry_w.stdout)
        info_g = parse_bench_line(rg_w.stdout)
        equiv = (info_y == info_g and info_y["result"] == 0)
        if not equiv:
            raise RuntimeError(f"Equivalence mismatch on {label}: Yacc={info_y} vs GenAI={info_g}")

        # Interleaved timed runs to remove OS cache/thermal bias
        y_times = []
        g_times = []
        for i in range(runs):
            if i % 2 == 0:
                t0 = time.perf_counter()
                subprocess.run([YACC_EXE, "--bench", src_path], capture_output=True, check=True)
                y_times.append((time.perf_counter() - t0) * 1000.0)

                t0 = time.perf_counter()
                subprocess.run([GENAI_EXE, "--bench", src_path], capture_output=True, check=True)
                g_times.append((time.perf_counter() - t0) * 1000.0)
            else:
                t0 = time.perf_counter()
                subprocess.run([GENAI_EXE, "--bench", src_path], capture_output=True, check=True)
                g_times.append((time.perf_counter() - t0) * 1000.0)

                t0 = time.perf_counter()
                subprocess.run([YACC_EXE, "--bench", src_path], capture_output=True, check=True)
                y_times.append((time.perf_counter() - t0) * 1000.0)

        y_mean = statistics.mean(y_times)
        g_mean = statistics.mean(g_times)
        ratio = y_mean / g_mean if g_mean > 0 else 0.0

        print(
            f"{label:<12s} | {lines:>8,d} | {size_bytes / (1024*1024):>7.2f} | "
            f"{info_y['tokens']:>9,d} | {y_mean:>10.2f} | {g_mean:>10.2f} | "
            f"{ratio:>8.2f}x | {'IDENTICAL' if equiv else 'DIFF'}"
        )

        exec_results.append({
            "label": label,
            "blocks": blocks,
            "lines": lines,
            "size_bytes": size_bytes,
            "tokens": info_y["tokens"],
            "productions": info_y["productions"],
            "checksum": info_y["checksum"],
            "identical": equiv,
            "yacc_ms": {
                "times": [round(x, 2) for x in y_times],
                "mean": round(y_mean, 2),
                "median": round(statistics.median(y_times), 2),
                "min": round(min(y_times), 2),
                "stdev": round(statistics.stdev(y_times), 2) if runs > 1 else 0.0,
            },
            "genai_ms": {
                "times": [round(x, 2) for x in g_times],
                "mean": round(g_mean, 2),
                "median": round(statistics.median(g_times), 2),
                "min": round(min(g_times), 2),
                "stdev": round(statistics.stdev(g_times), 2) if runs > 1 else 0.0,
            },
            "ratio_yacc_over_genai": round(ratio, 3),
        })

    # Also test Full-Output Mode (writing productions.out, PIF.out, ST.out) on large_50k
    print("\n--- Full Disk-Output Mode (large_50k: writing productions.out, PIF.out, ST.out) ---")
    src_50k = os.path.join(bench_dir, "large_50k.cloud.txt")
    yp50 = os.path.join(bench_dir, "large_50k_yacc_prod.out")
    ypif50 = os.path.join(bench_dir, "large_50k_yacc_PIF.out")
    yst50 = os.path.join(bench_dir, "large_50k_yacc_ST.out")
    gp50 = os.path.join(bench_dir, "large_50k_genai_prod.out")
    gpif50 = os.path.join(bench_dir, "large_50k_genai_PIF.out")
    gst50 = os.path.join(bench_dir, "large_50k_genai_ST.out")

    y_io_times, g_io_times = [], []
    for _ in range(3):
        t0 = time.perf_counter()
        subprocess.run([YACC_EXE, "--quiet", src_50k, yp50, ypif50, yst50], check=True)
        y_io_times.append((time.perf_counter() - t0) * 1000.0)

        t0 = time.perf_counter()
        subprocess.run([GENAI_EXE, "--quiet", src_50k, gp50, gpif50, gst50], check=True)
        g_io_times.append((time.perf_counter() - t0) * 1000.0)

    io_prod_eq = (open(yp50, "rb").read() == open(gp50, "rb").read())
    io_pif_eq = (open(ypif50, "rb").read() == open(gpif50, "rb").read())
    io_st_eq = (open(yst50, "rb").read() == open(gst50, "rb").read())
    print(f"Full I/O large_50k : Yacc={statistics.mean(y_io_times):.2f} ms | GenAI={statistics.mean(g_io_times):.2f} ms | prod_eq={io_prod_eq} pif_eq={io_pif_eq} st_eq={io_st_eq}")

    # Also test PIF-mode parsing on the 50k PIF file
    print("\n--- PIF-Mode Parsing Benchmark (large_50k PIF input, --pif --bench) ---")
    y_pif_times, g_pif_times = [], []
    for _ in range(3):
        t0 = time.perf_counter()
        ryp = subprocess.run([YACC_EXE, "--pif", "--bench", ypif50], capture_output=True, text=True, check=True)
        y_pif_times.append((time.perf_counter() - t0) * 1000.0)

        t0 = time.perf_counter()
        rgp = subprocess.run([GENAI_EXE, "--pif", "--bench", ypif50], capture_output=True, text=True, check=True)
        g_pif_times.append((time.perf_counter() - t0) * 1000.0)

    pif_equiv = (parse_bench_line(ryp.stdout) == parse_bench_line(rgp.stdout))
    print(f"PIF-mode large_50k : Yacc={statistics.mean(y_pif_times):.2f} ms | GenAI={statistics.mean(g_pif_times):.2f} ms | equiv={pif_equiv}")

    # Remove huge temporary generated bench files (>20MB) only if requested; keep summary
    return {
        "scales_bench_mode": exec_results,
        "full_io_large_50k": {
            "yacc_mean_ms": round(statistics.mean(y_io_times), 2),
            "genai_mean_ms": round(statistics.mean(g_io_times), 2),
            "prod_identical": io_prod_eq,
            "pif_identical": io_pif_eq,
            "st_identical": io_st_eq,
        },
        "pif_mode_large_50k": {
            "yacc_mean_ms": round(statistics.mean(y_pif_times), 2),
            "genai_mean_ms": round(statistics.mean(g_pif_times), 2),
            "identical": pif_equiv,
        },
    }


def main():
    parser = argparse.ArgumentParser(description="Lab 8 Validation & Benchmark Suite")
    parser.add_argument("--all", action="store_true", help="Run all checks and benchmarks")
    parser.add_argument("--validate", action="store_true", help="Run functional validation suite")
    parser.add_argument("--loc", action="store_true", help="Run LOC & binary size comparison")
    parser.add_argument("--compile-bench", action="store_true", help="Run compilation time benchmark")
    parser.add_argument("--exec-bench", action="store_true", help="Run large-DSL execution benchmark")
    parser.add_argument("--runs", type=int, default=5, help="Number of timed repetitions per benchmark")
    args = parser.parse_args()

    if not any([args.all, args.validate, args.loc, args.compile_bench, args.exec_bench]):
        args.all = True

    report = {}
    if args.all or args.validate:
        report["validation"] = run_validation()
    if args.all or args.loc:
        report["loc"] = run_loc_comparison()
    if args.all or args.compile_bench:
        report["compile_bench"] = run_compile_benchmark(runs=args.runs)
    if args.all or args.exec_bench:
        report["exec_bench"] = run_exec_benchmark(runs=args.runs)

    os.makedirs(OUT_DIR, exist_ok=True)
    out_json = os.path.join(OUT_DIR, "benchmark_results.json")
    existing = {}
    if not args.all and os.path.exists(out_json):
        try:
            with open(out_json, "r", encoding="utf-8") as f:
                existing = json.load(f)
        except Exception:
            existing = {}
    existing.update(report)
    with open(out_json, "w", encoding="utf-8") as f:
        json.dump(existing, f, indent=2)
    print(f"\nSaved full JSON metrics to: {out_json}")

    if "validation" in report and not report["validation"]["all_passed"]:
        sys.exit(1)


if __name__ == "__main__":
    main()
