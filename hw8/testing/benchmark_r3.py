#!/usr/bin/env python3
"""Requirement 3.3 & 3.4 — Compilation, Execution, Memory & LOC Benchmark Suite.

Compares the GenAI C LL(1) parser (hw8/genAI/main.c) against the GNU Bison
3.8.2 LALR(1) parser with parse-tree output (hw8/professional yacc/y.tab.c +
lex.yy.c) in native Linux /tmp (avoiding WSL 9P filesystem overhead).

Measurements recorded:
  1. Compilation time (gcc -O2 and gcc -O0, 5 runs each) and per-object
     breakdown, plus binary sizes.
  2. Execution time — Track A (Flat statement scaling: 500, 1k, 2k, 5k, 9k, 10k):
     empirically demonstrates GenAI's O(N^2) ancestor-walk slowdown AND Bison's
     YYMAXDEPTH=10000 stack exhaustion at 10,000 flat statements.
  3. Execution time — Track B (Hierarchical structured programs: 10k, 50k, 100k,
     200k statements organized into functions -> for/if blocks -> statements):
     keeps statement-list depth bounded so both parsers complete cleanly and scale
     linearly. Measures GenAI (writes productions + parse-tree CSVs) vs Yacc
     (redirected to a trace file and to /dev/null for stdout comparisons; Yacc
     also writes its parse-tree CSV beside the executable),
     plus peak RSS via GNU time or Python's resource usage when /usr/bin/time is
     unavailable. The benchmark report records Yacc trace size, not tree CSV size.
  4. Exact `wc -l`, non-blank LOC, and SLOC (excluding comments/blank lines) for
     all hand-written and generated files (Requirement 3.4).
  5. Saves a representative large test sample (10,000 structured statements: .dsl,
     PIF.csv, ST.csv) in hw8/testing/sample_large/ for submission deliverables.

Results are written to hw8/testing/r3_benchmark_results.json.
"""

from __future__ import annotations

import csv
import json
import os
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time
import warnings
from pathlib import Path

TESTING_DIR = Path(__file__).resolve().parent
HW8_DIR = TESTING_DIR.parent
LFTC_DIR = HW8_DIR.parent
GENAI_DIR = HW8_DIR / "genAI"
YACC_DIR = HW8_DIR / "professional yacc"

sys.dont_write_bytecode = True
sys.path.insert(0, str(TESTING_DIR))
import generate_large_dsl as dsl_gen


def stats(samples: list[float]) -> dict:
    return {
        "runs": len(samples),
        "samples_sec": [round(x, 6) for x in samples],
        "median_sec": round(statistics.median(samples), 6),
        "mean_sec": round(statistics.mean(samples), 6),
        "min_sec": round(min(samples), 6),
        "max_sec": round(max(samples), 6),
        "stdev_sec": round(statistics.stdev(samples), 6) if len(samples) > 1 else 0.0,
    }


def timed_run(
    cmd: list[str],
    cwd: Path | None = None,
    stdout_target: Path | str | None = None,
) -> tuple[int, float, str]:
    """Run cmd and return (returncode, elapsed_sec, stderr)."""
    out_file = None
    try:
        if stdout_target == "/dev/null":
            stdout_handle = subprocess.DEVNULL
        elif isinstance(stdout_target, Path):
            out_file = stdout_target.open("wb")
            stdout_handle = out_file
        else:
            stdout_handle = subprocess.DEVNULL

        t0 = time.perf_counter()
        proc = subprocess.run(
            cmd,
            cwd=cwd,
            stdout=stdout_handle,
            stderr=subprocess.PIPE,
            check=False,
        )
        elapsed = time.perf_counter() - t0
        return proc.returncode, elapsed, proc.stderr.decode("utf-8", errors="replace").strip()
    finally:
        if out_file is not None:
            out_file.close()


def measure_peak_rss_kb(
    cmd: list[str],
    cwd: Path | None = None,
    stdout_target: Path | str = "/dev/null",
) -> tuple[int, int | None, float | None]:
    """Measure command RSS and CPU time, using /usr/bin/time when available."""
    time_binary = Path("/usr/bin/time")
    if not time_binary.is_file():
        warnings.warn(
            "/usr/bin/time is unavailable; using Python's per-child resource "
            "usage for RSS and CPU measurements.",
            RuntimeWarning,
            stacklevel=1,
        )
        return measure_peak_rss_with_resource(cmd, cwd, stdout_target)

    out_file = None
    try:
        if stdout_target == "/dev/null":
            stdout_handle = subprocess.DEVNULL
        elif isinstance(stdout_target, Path):
            out_file = stdout_target.open("wb")
            stdout_handle = out_file
        else:
            stdout_handle = subprocess.DEVNULL

        proc = subprocess.run(
            [str(time_binary), "-v", *cmd],
            cwd=cwd,
            stdout=stdout_handle,
            stderr=subprocess.PIPE,
            check=False,
        )
        err_text = proc.stderr.decode("utf-8", errors="replace")
        rss_match = re.search(r"Maximum resident set size \(kbytes\):\s*(\d+)", err_text)
        user_match = re.search(r"User time \(seconds\):\s*([0-9.]+)", err_text)
        sys_match = re.search(r"System time \(seconds\):\s*([0-9.]+)", err_text)
        rss_kb = int(rss_match.group(1)) if rss_match else None
        cpu_sec = (
            round(float(user_match.group(1)) + float(sys_match.group(1)), 4)
            if user_match and sys_match
            else None
        )
        return proc.returncode, rss_kb, cpu_sec
    finally:
        if out_file is not None:
            out_file.close()


def measure_peak_rss_with_resource(
    cmd: list[str],
    cwd: Path | None,
    stdout_target: Path | str,
) -> tuple[int, int | None, float | None]:
    """Measure one child in an isolated Python process using RUSAGE_CHILDREN."""
    target = (
        str(stdout_target.resolve())
        if isinstance(stdout_target, Path)
        else "/dev/null"
    )
    worker = """
import json
import resource
import subprocess
import sys

args = json.loads(sys.argv[1])
if args["stdout_target"] == "/dev/null" or args["stdout_target"] is None:
    stdout_handle = subprocess.DEVNULL
else:
    stdout_handle = open(args["stdout_target"], "wb")

try:
    child = subprocess.run(
        args["cmd"],
        cwd=args["cwd"],
        stdout=stdout_handle,
        stderr=subprocess.PIPE,
        check=False,
    )
finally:
    if stdout_handle not in (None, subprocess.DEVNULL):
        stdout_handle.close()

usage = resource.getrusage(resource.RUSAGE_CHILDREN)
print(json.dumps({
    "returncode": child.returncode,
    "max_rss_kb": usage.ru_maxrss,
    "cpu_sec": usage.ru_utime + usage.ru_stime,
    "stderr": child.stderr.decode("utf-8", errors="replace"),
}))
"""
    args = json.dumps(
        {
            "cmd": cmd,
            "cwd": str(cwd) if cwd is not None else None,
            "stdout_target": target,
        }
    )
    proc = subprocess.run(
        [sys.executable, "-c", worker, args],
        text=True,
        capture_output=True,
        check=False,
    )
    if proc.returncode != 0:
        raise RuntimeError(
            "Python resource-based RSS measurement failed:\n"
            f"{proc.stderr.strip()}"
        )

    measurement = json.loads(proc.stdout)
    return (
        int(measurement["returncode"]),
        int(measurement["max_rss_kb"]),
        round(float(measurement["cpu_sec"]), 4),
    )


def measure_compile_suite(work_dir: Path, runs: int = 5) -> dict:
    """Copy C sources into local /tmp and time compilation."""
    src_dir = work_dir / "src"
    src_dir.mkdir(parents=True, exist_ok=True)
    for src, dst_name in (
        (GENAI_DIR / "main.c", "main.c"),
        (YACC_DIR / "y.tab.c", "y.tab.c"),
        (YACC_DIR / "y.tab.h", "y.tab.h"),
        (YACC_DIR / "lex.yy.c", "lex.yy.c"),
        (YACC_DIR / "g2_lexer.c", "g2_lexer.c"),
    ):
        shutil.copy2(src, src_dir / dst_name)

    bin_dir = work_dir / "bin"
    bin_dir.mkdir(parents=True, exist_ok=True)

    targets = {
        "genai_O2": [
            "gcc", "-O2", "-std=c11", "-Wall", "-Wextra", "-Wpedantic",
            str(src_dir / "main.c"), "-o", str(bin_dir / "c_parser_O2"),
        ],
        "yacc_full_O2": [
            "gcc", "-O2", "-D_POSIX_C_SOURCE=200809L", "-std=c11",
            "-Wall", "-Wextra", "-Wpedantic",
            str(src_dir / "y.tab.c"), str(src_dir / "lex.yy.c"),
            "-o", str(bin_dir / "hw8_parser_O2"),
        ],
        "genai_O0": [
            "gcc", "-O0", "-std=c11", "-Wall", "-Wextra", "-Wpedantic",
            str(src_dir / "main.c"), "-o", str(bin_dir / "c_parser_O0"),
        ],
        "yacc_full_O0": [
            "gcc", "-O0", "-D_POSIX_C_SOURCE=200809L", "-std=c11",
            "-Wall", "-Wextra", "-Wpedantic",
            str(src_dir / "y.tab.c"), str(src_dir / "lex.yy.c"),
            "-o", str(bin_dir / "hw8_parser_O0"),
        ],
        "genai_obj_O2": [
            "gcc", "-O2", "-std=c11", "-Wall", "-Wextra", "-Wpedantic",
            "-c", str(src_dir / "main.c"), "-o", str(bin_dir / "main.o"),
        ],
        "yacc_tab_obj_O2": [
            "gcc", "-O2", "-D_POSIX_C_SOURCE=200809L", "-std=c11",
            "-Wall", "-Wextra", "-Wpedantic",
            "-c", str(src_dir / "y.tab.c"), "-o", str(bin_dir / "y.tab.o"),
        ],
        "yacc_lex_obj_O2": [
            "gcc", "-O2", "-D_POSIX_C_SOURCE=200809L", "-std=c11",
            "-Wall", "-Wextra", "-Wpedantic",
            "-c", str(src_dir / "lex.yy.c"), "-o", str(bin_dir / "lex.yy.o"),
        ],
    }

    compile_results: dict[str, dict] = {}
    for name, cmd in targets.items():
        # Warmup run
        rc, _, err = timed_run(cmd, cwd=src_dir)
        if rc != 0:
            raise RuntimeError(f"Compile failed for {name}: {err}")
        samples = []
        for _ in range(runs):
            rc, dt, err = timed_run(cmd, cwd=src_dir)
            if rc != 0:
                raise RuntimeError(f"Compile failed for {name}: {err}")
            samples.append(dt)
        compile_results[name] = stats(samples)
        print(
            f"  compile {name:16s}: median={compile_results[name]['median_sec']:.4f}s "
            f"(mean={compile_results[name]['mean_sec']:.4f}s)",
            flush=True,
        )

    # Also compile g2_scanner once
    rc, _, err = timed_run(
        [
            "gcc", "-O2", "-D_POSIX_C_SOURCE=200809L", "-std=c11",
            "-Wall", "-Wextra", "-Wpedantic",
            str(src_dir / "g2_lexer.c"), "-o", str(bin_dir / "g2_scanner"),
        ],
        cwd=src_dir,
    )
    if rc != 0:
        raise RuntimeError(f"Failed to compile g2_scanner: {err}")

    # Binary sizes (unstripped and stripped copies)
    binaries = {}
    for label, path in (
        ("genai_O2", bin_dir / "c_parser_O2"),
        ("yacc_full_O2", bin_dir / "hw8_parser_O2"),
    ):
        stripped = path.with_suffix(".stripped")
        shutil.copy2(path, stripped)
        subprocess.run(["strip", str(stripped)], check=True)
        binaries[label] = {
            "unstripped_bytes": path.stat().st_size,
            "stripped_bytes": stripped.stat().st_size,
        }

    return {
        "timings": compile_results,
        "binaries": binaries,
        "bin_paths": {
            "genai": str(bin_dir / "c_parser_O2"),
            "yacc": str(bin_dir / "hw8_parser_O2"),
            "scanner": str(bin_dir / "g2_scanner"),
        },
    }


def strip_c_comments_sloc(text: str) -> int:
    """Approximate SLOC for C/Yacc/Flex files: non-blank lines outside /* */ and //."""
    in_block = False
    count = 0
    for raw in text.splitlines():
        line = raw
        out = []
        i = 0
        n = len(line)
        while i < n:
            if in_block:
                end = line.find("*/", i)
                if end == -1:
                    i = n
                else:
                    in_block = False
                    i = end + 2
            else:
                if line[i : i + 2] == "/*":
                    in_block = True
                    i += 2
                elif line[i : i + 2] == "//":
                    break
                else:
                    out.append(line[i])
                    i += 1
        if "".join(out).strip():
            count += 1
    return count


def strip_py_sloc(text: str) -> int:
    count = 0
    for raw in text.splitlines():
        s = raw.strip()
        if s and not s.startswith("#"):
            count += 1
    return count


def measure_loc() -> dict:
    entries = [
        ("python_main", HW8_DIR / "main.py", "py"),
        ("python_utils", HW8_DIR / "utils.py", "py"),
        ("python_parse_tree", HW8_DIR / "parse_tree.py", "py"),
        ("grammar_g2", HW8_DIR / "g2.txt", "txt"),
        ("genai_main_c", GENAI_DIR / "main.c", "c"),
        ("yacc_parser_y", YACC_DIR / "parser.y", "c"),
        ("yacc_pif_lexer_l", LFTC_DIR / "hw6" / "lexer.l", "c"),
        ("yacc_source_lexer_l", YACC_DIR / "lexer.l", "c"),
        ("yacc_y_tab_c", YACC_DIR / "y.tab.c", "c"),
        ("yacc_y_tab_h", YACC_DIR / "y.tab.h", "c"),
        ("yacc_lex_yy_c", YACC_DIR / "lex.yy.c", "c"),
        ("yacc_g2_lexer_c", YACC_DIR / "g2_lexer.c", "c"),
    ]
    data: dict[str, dict] = {}
    for key, path, kind in entries:
        text = path.read_text(encoding="utf-8", errors="replace")
        # wc -l counts newline characters; splitlines counts lines
        wc_proc = subprocess.run(["wc", "-l", str(path)], text=True, capture_output=True, check=True)
        wc_lines = int(wc_proc.stdout.strip().split()[0])
        total_lines = len(text.splitlines())
        nonblank = sum(1 for l in text.splitlines() if l.strip())
        if kind == "c":
            sloc = strip_c_comments_sloc(text)
        elif kind == "py":
            sloc = strip_py_sloc(text)
        else:
            sloc = nonblank
        data[key] = {
            "path": str(path.relative_to(LFTC_DIR)),
            "bytes": path.stat().st_size,
            "wc_l": wc_lines,
            "total_lines": total_lines,
            "nonblank_lines": nonblank,
            "sloc": sloc,
        }
    return data


def count_csv_rows(path: Path) -> int:
    with path.open("rb") as f:
        # Subtract 1 for header row
        return max(0, sum(1 for _ in f) - 1)


def count_pif_tokens_and_wrappers(pif_path: Path) -> tuple[int, int]:
    total = 0
    wrappers = 0
    with pif_path.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            cat = row["Token/Category"]
            total += 1
            if cat in ("id", "number", "string"):
                wrappers += 1
    return total, wrappers


def benchmark_dataset(
    label: str,
    dsl_text: str,
    work_dir: Path,
    genai_bin: Path,
    yacc_bin: Path,
    scanner_bin: Path,
    genai_env: Path,
    runs: int,
    measure_rss: bool = True,
    save_sample_dir: Path | None = None,
) -> dict:
    ds_dir = work_dir / "datasets" / label
    ds_dir.mkdir(parents=True, exist_ok=True)
    dsl_path = ds_dir / f"{label}.dsl"
    pif_path = ds_dir / f"{label}_PIF.csv"
    st_path = ds_dir / f"{label}_ST.csv"
    dsl_path.write_text(dsl_text, encoding="utf-8")

    # Scan with g2_scanner
    rc, scan_dt, err = timed_run([str(scanner_bin), str(dsl_path), str(pif_path), str(st_path)])
    if rc != 0:
        raise RuntimeError(f"g2_scanner failed on {label}: {err}")

    tokens, wrappers = count_pif_tokens_and_wrappers(pif_path)
    st_entries = count_csv_rows(st_path)
    dsl_lines = len(dsl_text.splitlines())

    if save_sample_dir is not None:
        save_sample_dir.mkdir(parents=True, exist_ok=True)
        shutil.copy2(dsl_path, save_sample_dir / f"{label}.dsl")
        shutil.copy2(pif_path, save_sample_dir / f"{label}_PIF.csv")
        shutil.copy2(st_path, save_sample_dir / f"{label}_ST.csv")

    # --- Run GenAI C parser ---
    genai_out_dir = genai_env / "hw8" / "genAI"
    prod_csv = genai_out_dir / "productions_g2.csv"
    tree_csv = genai_out_dir / "parse_tree_g2.csv"

    genai_samples: list[float] = []
    genai_ok = True
    genai_err = ""
    genai_prods = 0
    genai_tree_nodes = 0
    genai_rss_kb = None
    prod_csv_bytes = 0
    tree_csv_bytes = 0
    genai_cpu_sec = None

    if runs > 0:
        for i in range(runs):
            prod_csv.unlink(missing_ok=True)
            tree_csv.unlink(missing_ok=True)
            rc, dt, err = timed_run([str(genai_bin), "g2", str(pif_path)], cwd=genai_env)
            if rc != 0:
                genai_ok = False
                genai_err = err
                break
            genai_samples.append(dt)
            if i == 0:
                genai_prods = count_csv_rows(prod_csv)
                genai_tree_nodes = count_csv_rows(tree_csv)
                prod_csv_bytes = prod_csv.stat().st_size
                tree_csv_bytes = tree_csv.stat().st_size

        if genai_ok and measure_rss:
            _, genai_rss_kb, genai_cpu_sec = measure_peak_rss_kb(
                [str(genai_bin), "g2", str(pif_path)], cwd=genai_env
            )

    # --- Run Yacc/Bison parser (stdout -> file, AND stdout -> /dev/null) ---
    yacc_trace_file = ds_dir / f"{label}_yacc_trace.txt"
    yacc_file_samples: list[float] = []
    yacc_null_samples: list[float] = []
    yacc_ok = True
    yacc_err = ""
    yacc_reductions = 0
    yacc_trace_bytes = 0
    yacc_rss_kb = None
    yacc_cpu_sec = None

    for i in range(runs):
        rc, dt, err = timed_run(
            [str(yacc_bin), "--pif", str(pif_path), str(st_path)],
            stdout_target=yacc_trace_file,
        )
        if rc != 0:
            yacc_ok = False
            yacc_err = err
            break
        yacc_file_samples.append(dt)
        if i == 0:
            yacc_trace_bytes = yacc_trace_file.stat().st_size
            # Header + "Parsing completed successfully." = 2 non-trace lines
            with yacc_trace_file.open("rb") as tf:
                yacc_reductions = max(0, sum(1 for _ in tf) - 2)

    if yacc_ok:
        for _ in range(runs):
            rc, dt, err = timed_run(
                [str(yacc_bin), "--pif", str(pif_path), str(st_path)],
                stdout_target="/dev/null",
            )
            if rc != 0:
                yacc_ok = False
                yacc_err = err
                break
            yacc_null_samples.append(dt)

    if yacc_ok:
        _, yacc_rss_kb, yacc_cpu_sec = measure_peak_rss_kb(
            [str(yacc_bin), "--pif", str(pif_path), str(st_path)],
            stdout_target="/dev/null",
        )

    invariant_ok = (
        (genai_prods - wrappers) == yacc_reductions
        if (genai_ok and yacc_ok)
        else None
    )

    result = {
        "label": label,
        "dsl_lines": dsl_lines,
        "dsl_bytes": dsl_path.stat().st_size,
        "pif_bytes": pif_path.stat().st_size,
        "tokens": tokens,
        "wrapper_tokens": wrappers,
        "st_entries": st_entries,
        "scan_sec": round(scan_dt, 6),
        "genai": {
            "accepted": genai_ok,
            "error": genai_err,
            "productions": genai_prods,
            "tree_nodes": genai_tree_nodes,
            "output_csv_bytes": prod_csv_bytes + tree_csv_bytes,
            "peak_rss_kb": genai_rss_kb,
            "cpu_sec": genai_cpu_sec,
            "timing": stats(genai_samples) if genai_samples else None,
        },
        "yacc": {
            "accepted": yacc_ok,
            "error": yacc_err,
            "reductions": yacc_reductions,
            "trace_bytes": yacc_trace_bytes,
            "peak_rss_kb": yacc_rss_kb,
            "cpu_sec": yacc_cpu_sec,
            "timing_to_file": stats(yacc_file_samples) if yacc_file_samples else None,
            "timing_to_devnull": stats(yacc_null_samples) if yacc_null_samples else None,
        },
        "count_invariant_holds": invariant_ok,
    }

    g_med = f"{result['genai']['timing']['median_sec']:.4f}s" if genai_ok else f"FAIL ({genai_err})"
    y_file_med = (
        f"{result['yacc']['timing_to_file']['median_sec']:.4f}s"
        if yacc_ok
        else f"FAIL ({yacc_err})"
    )
    y_null_med = (
        f"{result['yacc']['timing_to_devnull']['median_sec']:.4f}s"
        if yacc_ok
        else "FAIL"
    )
    print(
        f"  {label:18s} | tokens={tokens:8d} | GenAI={g_med:12s} "
        f"| Yacc(file)={y_file_med:12s} | Yacc(null)={y_null_med:10s} "
        f"| inv={invariant_ok}",
        flush=True,
    )
    return result


def main() -> int:
    print("=== Requirement 3.3 & 3.4 Benchmark Suite ===\n", flush=True)

    loc_data = measure_loc()
    print("Measured LOC/SLOC for all 12 files.\n", flush=True)

    with tempfile.TemporaryDirectory(prefix="hw8-r3-bench-") as tmp:
        work_dir = Path(tmp)
        genai_env = work_dir / "genai_env"
        (genai_env / "hw8" / "genAI").mkdir(parents=True)
        for name in ("g1.txt", "g2.txt", "g3.txt", "input_for_g1.txt", "PIF.csv"):
            shutil.copy2(HW8_DIR / name, genai_env / "hw8" / name)

        print("--- Phase 1: Compilation-Time Benchmarks (5 runs + warmup) ---", flush=True)
        compile_data = measure_compile_suite(work_dir, runs=5)
        genai_bin = Path(compile_data["bin_paths"]["genai"])
        yacc_bin = Path(compile_data["bin_paths"]["yacc"])
        scanner_bin = Path(compile_data["bin_paths"]["scanner"])

        print("\n--- Phase 2: Track A — Flat Statement Scaling (Algorithmic Diagnostic) ---", flush=True)
        track_a: list[dict] = []
        for n_stmts, n_runs, do_rss in (
            (500, 3, True),
            (1000, 3, True),
            (2000, 3, True),
            (4000, 1, False),
            (8000, 1, False),
            (10000, 1, False),
        ):
            dsl_text = dsl_gen.generate_flat(n_stmts)
            track_a.append(
                benchmark_dataset(
                    f"flat_{n_stmts}",
                    dsl_text,
                    work_dir,
                    genai_bin,
                    yacc_bin,
                    scanner_bin,
                    genai_env,
                    runs=n_runs,
                    measure_rss=do_rss,
                )
            )

        print("\n--- Phase 3: Track B — Hierarchical Very Large Programs (Fair Scaling) ---", flush=True)
        track_b: list[dict] = []
        sample_dir = TESTING_DIR / "sample_large"
        for n_stmts, n_runs in ((10000, 5), (50000, 5), (100000, 3), (200000, 3)):
            dsl_text = dsl_gen.generate_blocked(n_stmts, block_size=50, blocks_per_func=40)
            track_b.append(
                benchmark_dataset(
                    f"structured_{n_stmts}",
                    dsl_text,
                    work_dir,
                    genai_bin,
                    yacc_bin,
                    scanner_bin,
                    genai_env,
                    runs=n_runs,
                    measure_rss=True,
                    save_sample_dir=sample_dir if n_stmts == 10000 else None,
                )
            )

    # Collect environment info
    gcc_ver = subprocess.run(["gcc", "--version"], text=True, capture_output=True, check=True).stdout.splitlines()[0]
    uname = subprocess.run(["uname", "-srm"], text=True, capture_output=True, check=True).stdout.strip()
    cpu_model = ""
    if Path("/proc/cpuinfo").exists():
        for line in Path("/proc/cpuinfo").read_text(encoding="utf-8", errors="replace").splitlines():
            if line.startswith("model name"):
                cpu_model = line.split(":", 1)[1].strip()
                break

    payload = {
        "environment": {
            "os": uname,
            "cpu": cpu_model,
            "gcc": gcc_ver,
            "filesystem": "WSL2 native ext4 (/tmp)",
        },
        "loc": loc_data,
        "compilation": {
            "timings": compile_data["timings"],
            "binaries": compile_data["binaries"],
        },
        "execution_track_a_flat": track_a,
        "execution_track_b_structured": track_b,
    }

    out_json = TESTING_DIR / "r3_benchmark_results.json"
    out_json.write_text(json.dumps(payload, indent=2), encoding="utf-8")
    print(f"\nAll benchmarks complete. Results written to {out_json}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
