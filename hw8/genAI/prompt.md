# Agent Prompt: Translate the HW8 Python Parser to C

## Objective

Work in `/home/apor/Documents/My_Things/UNI/LFTC/hw8/genAI`. Translate the
existing LL(1) parser in the parent directory's `main.py` into a working C
program. This task focuses only on HW8 Requirement 1: using GenAI to translate
the parser source code to C.

You may read files elsewhere in the HW8 project as needed, but put all results
of this task in `genAI/`: C source, headers, run instructions, test helpers,
and any generated output files. Use `genAI/main.c` as the entry point. Run
builds and commands from the `genAI/` directory, adjusting input paths to
reference the parent directory where necessary.

Do not modify the existing Python parser, grammars, input files, or other HW8
files outside `genAI/`. Do not undertake the assignment's separate
validation/bug-report or Yacc/ANTLR comparison requirements as part of this
task.

## Source files to inspect

Read these files before implementing. They are in the parent `hw8/` directory:

- `../main.py` — parser logic and current runtime behavior.
- `../utils.py` — grammar and PIF file formats.
- `../parse_tree.py` — parse-tree representation.
- `../g1.txt`, `../g2.txt` — supported grammars.
- `../input_for_g1.txt`, `../PIF.csv` — sample inputs.

Treat the Python implementation and these files as the source of truth. Do not
hard-code either grammar into the C parser.

## Translation requirements

Implement the same parsing pipeline as `main.py`:

1. Read a selected grammar. Support the existing grammar format: angle-bracket
   nonterminals, quoted terminals, alternatives separated by `|` (including
   alternatives on continuation lines), and `epsilon` for an empty RHS.
   Preserve production order and use 1-based production numbers.
2. Derive terminals and nonterminals from the grammar; calculate FIRST and
   FOLLOW sets; build the LL(1) parse table. Report a clear error if the table
   has a conflict.
3. Parse `g1` input as the character sequence in `input_for_g1.txt`. Parse
   `g2` input as token categories from the `Token/Category` column of
   `PIF.csv`, followed by `$`.
4. Build the father/right-sibling parse tree with the same conventions as
   `parse_tree.py`: indices start at 1, root father is `-1`, a child's father
   is its parent's index, right-sibling points to the next sibling, and absent
   links are `-1`.
5. Write the same result files and CSV headers as the Python program:
   - `productions_g1.csv` / `productions_g2.csv`:
     `Order,Production Number`
   - `parse_tree_g1.csv` / `parse_tree_g2.csv`:
     `Index,Symbol,Father Index,Right Sibling Index`
6. Support selecting either `g1` or `g2`. Provide a predictable, documented
   command-line invocation suitable for testing from `genAI/`, using parent
   directory paths for the existing grammars and inputs.

Use C11 and dynamic allocation for grammar data, sets, tokens, the parse stack,
and tree nodes. Check file operations and allocation failures, report invalid
input or missing parse-table entries, and release allocated memory. Avoid
fixed-size input buffers, silent fallback behavior, and infinite loops.

## Acceptance checks for this translation

The translation is complete when:

- From `genAI/`, `gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o c_parser`
  compiles the program without warnings.
- Running the program once with `g1` and once with `g2` on the checked-in
  sample inputs succeeds and produces all four CSV output files with the
  headers and columns listed above.
- The production sequence and tree rows are consistent with the corresponding
  behavior of `main.py` for those same inputs.
- Running with an invalid grammar choice or malformed input exits with a
  nonzero status and a useful error message.

Keep all new source and minimal run instructions inside `genAI/`. Do not add
benchmarks, Yacc/ANTLR comparisons, a bug report, or a broad testing framework.
At completion, report the files created, the compile/run commands, and whether
each acceptance check passed.
