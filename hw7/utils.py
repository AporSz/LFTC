import csv
import re
from pathlib import Path


def read_terminals(grammar_path):
    terminals = []
    terminal_pattern = re.compile(r'<[^>]+>|"[^"]*"|[^\s|]+')

    with grammar_path.open(encoding="utf-8") as grammar_file:
        for line in grammar_file:
            line = line.strip()
            if not line:
                continue
            if "::=" in line:
                _, rhs = line.split("::=", 1)
            elif line.startswith("|"):
                rhs = line[1:]
            else:
                raise ValueError(f"Invalid grammar line: {line}")

            for symbol in terminal_pattern.findall(rhs):
                if symbol.startswith("<") or symbol == "epsilon":
                    continue
                terminal = symbol[1:-1] if symbol.startswith('"') else symbol
                if terminal not in terminals:
                    terminals.append(terminal)

    return terminals


def _split_alternatives(rhs):
    alternatives = []
    current = []
    in_quotes = False

    for character in rhs:
        if character == '"':
            in_quotes = not in_quotes
        if character == "|" and not in_quotes:
            alternatives.append("".join(current).strip())
            current = []
        else:
            current.append(character)

    alternatives.append("".join(current).strip())
    return alternatives

def get_nonterminals(PRODUCTIONS, TERMINALS):
    nonterminals = []
    for lhs, rhs in PRODUCTIONS:
        if lhs not in TERMINALS:
            nonterminals.append(lhs)

    return nonterminals

def read_productions(grammar_path: Path) -> list[tuple[str, tuple[str, ...]]]:
    productions = []
    current_lhs = None
    symbol_pattern = re.compile(r'<[^>]+>|"[^"]*"|[^\s]+')

    with grammar_path.open(encoding="utf-8") as grammar_file:
        for line_number, raw_line in enumerate(grammar_file, start=1):
            line = raw_line.strip()
            if not line:
                continue

            if "::=" in line:
                current_lhs, rhs = line.split("::=", 1)
                current_lhs = current_lhs.strip()
                rhs = rhs.strip()
                if not re.fullmatch(r'<[^>]+>', current_lhs):
                    raise ValueError(
                        f"Invalid non-terminal on line {line_number}: {current_lhs}"
                    )
            elif line.startswith("|"):
                if current_lhs is None:
                    raise ValueError(
                        f"Alternative without a production on line {line_number}"
                    )
                rhs = line[1:].strip()
            else:
                raise ValueError(f"Invalid grammar line {line_number}: {line}")

            for alternative in _split_alternatives(rhs):
                if alternative == "epsilon":
                    productions.append((current_lhs, ()))
                    continue

                symbols = symbol_pattern.findall(alternative)
                if not symbols or "epsilon" in symbols:
                    raise ValueError(
                        f"Invalid production alternative on line {line_number}: "
                        f"{alternative}"
                    )

                parsed_symbols = tuple(
                    symbol[1:-1] if symbol.startswith('"') else symbol
                    for symbol in symbols
                )
                productions.append((current_lhs, parsed_symbols))

    return productions

def read_pif_tokens(pif_path):
    tokens = []

    with pif_path.open(newline="", encoding="utf-8") as pif_file:
        for row in csv.DictReader(pif_file):
            tokens.append(row["Token/Category"])

    tokens.append("$")
    return tokens
