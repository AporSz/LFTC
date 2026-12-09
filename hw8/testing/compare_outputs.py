import csv
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path


TESTING_DIR = Path(__file__).resolve().parent
HW8_DIR = TESTING_DIR.parent
GENAI_DIR = HW8_DIR / "genAI"
C_SOURCE = GENAI_DIR / "main.c"

sys.dont_write_bytecode = True
sys.path.insert(0, str(HW8_DIR))
import main as python_parser
from utils import read_pif_tokens


def read_production_rows(path):
    with path.open(newline="", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        expected = {"Order", "Production Number"}
        if reader.fieldnames is None or not expected.issubset(reader.fieldnames):
            raise ValueError(f"{path}: unexpected production CSV header")
        rows = list(reader)

    for order, row in enumerate(rows, start=1):
        if int(row["Order"]) != order:
            raise ValueError(f"{path}: expected order {order}, got {row['Order']!r}")

    return [int(row["Production Number"]) for row in rows]


def read_tree_rows(path):
    with path.open(newline="", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        expected = {
            "Index",
            "Symbol",
            "Father Index",
            "Right Sibling Index",
        }
        if reader.fieldnames is None or not expected.issubset(reader.fieldnames):
            raise ValueError(f"{path}: unexpected parse-tree CSV header")

        return [
            (
                int(row["Index"]),
                row["Symbol"],
                int(row["Father Index"]),
                int(row["Right Sibling Index"]),
            )
            for row in reader
        ]


def write_python_outputs(output_dir, grammar, production_order, parse_tree):
    output_dir.mkdir(parents=True, exist_ok=True)
    production_path = output_dir / f"productions_{grammar}.csv"
    tree_path = output_dir / f"parse_tree_{grammar}.csv"

    with production_path.open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(["Order", "Production Number"])
        writer.writerows(
            (order, number)
            for order, number in enumerate(production_order, start=1)
        )

    with tree_path.open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(
            ["Index", "Symbol", "Father Index", "Right Sibling Index"]
        )
        writer.writerows(parse_tree.to_table())

    return production_path, tree_path


def python_result(grammar, input_root, pif_path=None):
    python_parser.load_grammar(grammar)
    if grammar == "g1":
        source = (input_root / "input_for_g1.txt").read_text(
            encoding="utf-8"
        ).strip()
        tokens = list(source)
        tokens.append("$")
    else:
        tokens = read_pif_tokens(pif_path or input_root / "PIF.csv")

    table = python_parser.create_parsetable()
    return python_parser.parse(tokens, table)


def compare_rows(label, python_rows, c_rows):
    matching = sum(
        python_row == c_row
        for python_row, c_row in zip(python_rows, c_rows)
    )
    total = max(len(python_rows), len(c_rows))
    if python_rows == c_rows:
        print(f"PASS {label}: {matching} out of {total} rows match")
        return True

    print(
        f"FAIL {label}: {matching} out of {total} rows match "
        f"(Python: {len(python_rows)}, C: {len(c_rows)})"
    )
    for row_number, (python_row, c_row) in enumerate(
        zip(python_rows, c_rows), start=1
    ):
        if python_row != c_row:
            print(f"  First difference at row {row_number}:")
            print(f"    Python: {python_row!r}")
            print(f"    C:      {c_row!r}")
            break
    else:
        if len(python_rows) > len(c_rows):
            print(f"  First missing C row: {python_rows[len(c_rows)]!r}")
        else:
            print(f"  First extra C row: {c_rows[len(python_rows)]!r}")
    return False


def clear_c_outputs(output_dir, grammar):
    for filename in (
        f"productions_{grammar}.csv",
        f"parse_tree_{grammar}.csv",
    ):
        (output_dir / filename).unlink(missing_ok=True)


def run_valid_case(
    name,
    grammar,
    binary,
    test_root,
    input_root,
    c_output_dir,
    python_output_dir,
    pif_relative_path=None,
    test_number=None,
):
    if test_number is not None:
        print(f"\n===== TEST {test_number}: {name} =====", flush=True)

    clear_c_outputs(c_output_dir, grammar)
    command = [str(binary), grammar]
    python_pif_path = None
    if pif_relative_path is not None:
        command.append(pif_relative_path)
        python_pif_path = test_root / pif_relative_path

    result = subprocess.run(
        command,
        cwd=test_root,
        text=True,
        capture_output=True,
        check=False,
    )
    if result.returncode != 0:
        print(f"FAIL {name}: C parser exited with {result.returncode}")
        if result.stdout:
            print(result.stdout.rstrip())
        if result.stderr:
            print(result.stderr.rstrip())
        return False
    print(f"PASS {name}: C parser accepted input")

    production_order, parse_tree = python_result(
        grammar, input_root, python_pif_path
    )
    python_productions, python_tree = write_python_outputs(
        python_output_dir / name, grammar, production_order, parse_tree
    )
    c_productions = c_output_dir / f"productions_{grammar}.csv"
    c_tree = c_output_dir / f"parse_tree_{grammar}.csv"

    return all(
        (
            compare_rows(
                f"{name} production sequence",
                read_production_rows(python_productions),
                read_production_rows(c_productions),
            ),
            compare_rows(
                f"{name} parse tree",
                read_tree_rows(python_tree),
                read_tree_rows(c_tree),
            ),
        )
    )


def run_invalid_case(
    name, command, expected_message, binary, test_root, output_dir, test_number=None
):
    if test_number is not None:
        print(f"\n===== TEST {test_number}: {name} =====", flush=True)

    grammar = command[0]
    clear_c_outputs(output_dir, grammar)
    result = subprocess.run(
        [str(binary), *command],
        cwd=test_root,
        text=True,
        capture_output=True,
        check=False,
    )
    output = result.stdout + result.stderr

    if result.returncode == 0:
        print(f"FAIL {name}: invalid input was accepted")
        return False
    if expected_message not in output:
        print(f"FAIL {name}: expected error containing {expected_message!r}")
        print(output.rstrip())
        return False
    if any(
        (output_dir / filename).exists()
        for filename in (
            f"productions_{grammar}.csv",
            f"parse_tree_{grammar}.csv",
        )
    ):
        print(f"FAIL {name}: parser wrote output files for invalid input")
        return False

    print(f"PASS {name}: rejected input with a useful error")
    print(f"  {expected_message}")
    return True


def prepare_fixtures(test_root):
    input_root = test_root / "hw8"
    c_output_dir = input_root / "genAI"
    input_root.mkdir(parents=True)
    c_output_dir.mkdir()

    for filename in (
        "g1.txt",
        "g2.txt",
        "g3.txt",
        "input_for_g1.txt",
        "PIF.csv",
        "PIF_bad.csv",
    ):
        shutil.copy2(HW8_DIR / filename, input_root / filename)

    simple_pif = input_root / "PIF_simple.csv"
    with simple_pif.open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(["Position", "Token/Category", "ST Index"])
        writer.writerows(
            (
                (0, "id", 0),
                (1, "=", -1),
                (2, "number", 1),
            )
        )
    return input_root, c_output_dir


def compile_c_parser(binary):
    command = [
        "gcc",
        "-std=c11",
        "-Wall",
        "-Wextra",
        "-Wpedantic",
        "-Werror",
        str(C_SOURCE),
        "-o",
        str(binary),
    ]
    result = subprocess.run(command, text=True, capture_output=True, check=False)
    if result.returncode == 0:
        print("PASS C parser compilation: no warnings")
        return True

    print("FAIL C parser compilation")
    if result.stdout:
        print(result.stdout.rstrip())
    if result.stderr:
        print(result.stderr.rstrip())
    return False


def main():
    if not C_SOURCE.is_file():
        print(f"ERROR: C parser source not found: {C_SOURCE}", file=sys.stderr)
        return 1

    try:
        with tempfile.TemporaryDirectory(prefix="hw8-parser-tests-") as temp:
            test_root = Path(temp)
            binary = test_root / "c_parser"
            if not compile_c_parser(binary):
                return 1
            input_root, c_output_dir = prepare_fixtures(test_root)
            python_output_dir = test_root / "python_outputs"

            checks = [
                run_valid_case(
                    "g1 sample",
                    "g1",
                    binary,
                    test_root,
                    input_root,
                    c_output_dir,
                    python_output_dir,
                    test_number=1,
                ),
                run_valid_case(
                    "g2 sample",
                    "g2",
                    binary,
                    test_root,
                    input_root,
                    c_output_dir,
                    python_output_dir,
                    test_number=2,
                ),
                run_valid_case(
                    "simple mini-DSL",
                    "g2",
                    binary,
                    test_root,
                    input_root,
                    c_output_dir,
                    python_output_dir,
                    "hw8/PIF_simple.csv",
                    test_number=3,
                ),
                run_invalid_case(
                    "g3",
                    ["g3"],
                    "Undefined nonterminal: <load>",
                    binary,
                    test_root,
                    c_output_dir,
                    test_number=4,
                ),
                run_invalid_case(
                    "PIF_bad",
                    ["g2", "hw8/PIF_bad.csv"],
                    "No parse-table entry",
                    binary,
                    test_root,
                    c_output_dir,
                    test_number=5,
                ),
            ]
    except (OSError, ValueError, KeyError) as error:
        print(f"ERROR: {error}", file=sys.stderr)
        return 1

    passed = sum(checks)
    print(f"\n{passed} out of {len(checks)} test cases passed")
    return 0 if all(checks) else 1


if __name__ == "__main__":
    raise SystemExit(main())
