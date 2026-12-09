#!/usr/bin/env python3
"""Generate valid Mini-DSL (g2) programs for Requirement 3 testing & benchmarking.

Supports three generation modes:
  - full-coverage: exercises all 87 productions of hw8/g2.txt
  - flat:          N sequential top-level statements (exposes right-recursion scaling
                   in both GenAI's ancestor check and Bison's YYMAXDEPTH=10000 stack)
  - blocked:       N total statements grouped into blocks of fixed size (bounded
                   recursion depth, enabling fair head-to-head timing at 10k-100k+ stmts)

All identifiers match lexer.l's [A-Za-z][A-Za-z0-9]* rule (no underscores), and
the symbol pool is intentionally bounded so g2_scanner's linear symbol table and
lex.yy.c's ST-index cap stay fast and compact even at 100,000+ statements.
"""

from __future__ import annotations

import argparse
from pathlib import Path


FULL_COVERAGE_PROGRAM = """\
image img[1080, 1920]
array hist[256]
pixel rgb[255, 128, 0]
pixel rgba[10, 20, 30, 255]
load(img, "input.png")

function zeroParams() {
    x = 1
}

function blend(a, b, c) {
    res = (a + b - c) * 2 / 1
    if a == b and b != c or a < b && b <= c || a > 0 and c >= 1 {
        res = a + b
    } else {
        res = a - b
    }
    if a == 0 {
        res = 0
    }
    return res
}

function logOnly(v) {
    hist[0] = v
    return void
}

v0 = zeroParams()
v1 = blend(1, 2, 3)
v2 = logOnly(v1)
v3 = hist[0]
v4 = img[0][1]
img[(1 + 2)][0] = rgb
hist[1] = rgba

for row in img {
    for i in hist.size {
        hist[i] = row[i]
    }
}

for k in 10 {
    v1 = k
}

save(img, "output.png")
"""


# Rotate through 8 valid statement templates using a small fixed symbol pool.
# Every template is a single top-level (or block-body) <statement>.
STATEMENT_TEMPLATES = (
    "pixel pA[10, 20, 30]",
    "pixel pB[10, 20, 30, 255]",
    "array bufA[256]",
    "x = (a + b) * 2 - c / 1",
    "bufA[i] = a + b",
    "img[i][j] = pB",
    "y = blend(a, b)",
    "if a < b && b <= c || a != 0 { x = a + 1 } else { x = b - 1 }",
)

# Templates without nested blocks (for pure single-statement counting in flat mode
# and predictable inner-body statements in blocked mode).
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
    """Generate exactly num_statements top-level statements (no block nesting)."""
    lines: list[str] = []
    if num_statements >= 1:
        lines.append("image img[1080, 1920]")
    if num_statements >= 2:
        lines.append('load(img, "in.png")')
    if num_statements >= 3:
        lines.append("array bufA[256]")

    # Reserve 1 statement at the end for save() if num_statements >= 4
    body_count = max(0, num_statements - 4) if num_statements >= 4 else 0
    for idx in range(body_count):
        lines.append(SIMPLE_STATEMENT_TEMPLATES[idx % len(SIMPLE_STATEMENT_TEMPLATES)])

    if num_statements >= 4:
        lines.append('save(img, "out.png")')

    return "\n".join(lines) + "\n"


def generate_blocked(
    num_statements: int,
    block_size: int = 50,
    blocks_per_func: int = 40,
) -> str:
    """Generate ~num_statements total statements grouped hierarchically.

    Statements are organized into `function` definitions, each containing up to
    `blocks_per_func` `for`/`if` blocks, each containing up to `block_size`
    inner statements. Even at 200,000+ statements, the maximum statement-list
    depth stays bounded (~100-150), avoiding both Bison's YYMAXDEPTH=10000
    right-recursion stack exhaustion and GenAI's O(N^2) ancestor-walk blowup.
    """
    if block_size < 1 or blocks_per_func < 1:
        raise ValueError("block_size and blocks_per_func must be >= 1")

    lines: list[str] = [
        "image img[1080, 1920]",
        'load(img, "in.png")',
        "array bufA[256]",
        "pixel pB[10, 20, 30, 255]",
        "function blend(a, b) {",
        "    res = (a + b) * 2",
        "    return res",
        "}",
    ]
    emitted = 7

    remaining = max(0, num_statements - emitted - 1)  # leave 1 for save()
    func_idx = 0
    block_idx = 0

    while remaining > 0:
        # Open a new function block (uses a fixed pool of 16 function names to keep ST small)
        fname = f"stage{func_idx % 16}"
        lines.append(f"function {fname}(a, b, c) {{")
        remaining -= 1  # the function statement itself
        blocks_in_this_func = 0

        while remaining > 0 and blocks_in_this_func < blocks_per_func:
            inner = min(block_size, max(0, remaining - 1))
            kind = block_idx % 3
            if kind == 0:
                lines.append("    for i in bufA.size {")
            elif kind == 1:
                lines.append("    if a < b && b <= c || a != 0 {")
            else:
                lines.append("    for row in img {")
            remaining -= 1  # the enclosing for/if statement itself

            for j in range(inner):
                stmt = SIMPLE_STATEMENT_TEMPLATES[(block_idx + j) % len(SIMPLE_STATEMENT_TEMPLATES)]
                lines.append(f"        {stmt}")
            remaining -= inner

            if kind == 1 and remaining >= 2:
                lines.append("    } else {")
                lines.append("        x = a - b")
                lines.append("    }")
                remaining -= 1
            else:
                lines.append("    }")

            block_idx += 1
            blocks_in_this_func += 1

        lines.append("    return void")
        lines.append("}")
        func_idx += 1

    lines.append('save(img, "out.png")')
    return "\n".join(lines) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Generate valid HW8 Mini-DSL (g2) source programs."
    )
    parser.add_argument(
        "--mode",
        choices=("full-coverage", "flat", "blocked"),
        required=True,
        help="Generation mode.",
    )
    parser.add_argument(
        "--statements",
        type=int,
        default=10000,
        help="Target statement count for flat/blocked modes (default: 10000).",
    )
    parser.add_argument(
        "--block-size",
        type=int,
        default=100,
        help="Statements per block in blocked mode (default: 100).",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        required=True,
        help="Output .dsl file path.",
    )
    args = parser.parse_args()

    if args.mode == "full-coverage":
        content = FULL_COVERAGE_PROGRAM
    elif args.mode == "flat":
        content = generate_flat(args.statements)
    else:
        content = generate_blocked(args.statements, args.block_size)

    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(content, encoding="utf-8")
    print(f"Wrote {args.mode} DSL ({len(content.splitlines())} lines) to {args.output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
