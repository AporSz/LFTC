import csv
from copy import deepcopy
from pathlib import Path

if __package__:
    from .utils import read_terminals, read_productions, get_nonterminals, read_pif_tokens
    from .parse_tree import ParseTree
else:
    from utils import read_terminals, read_productions, get_nonterminals, read_pif_tokens
    from parse_tree import ParseTree

## implementing LL(1) parser

def load_grammar(grammar_name):
    global grammar_path, TERMINALS, PRODUCTIONS, NONTERMINALS

    grammar_path = Path(__file__).with_name(grammar_name + ".txt")
    TERMINALS = read_terminals(grammar_path)
    PRODUCTIONS = read_productions(grammar_path)
    NONTERMINALS = get_nonterminals(PRODUCTIONS, TERMINALS)


load_grammar("g2")

def first():
    f = {}
    for terminal in TERMINALS:
        f[terminal] = {terminal}

    for lhs, rhs in PRODUCTIONS:
        if lhs not in f:
            f[lhs] = set()

    alive = True

    while alive:
        f_new = deepcopy(f)

        for lhs, rhs in PRODUCTIONS:
            if not rhs:
                if lhs not in f_new:
                    f_new[lhs] = set()
                f_new[lhs].add("epsilon")
                continue

            for symbol in rhs:
                for value in f[symbol]:
                    if lhs not in f_new:
                        f_new[lhs] = set()
                    if value != "epsilon":
                        f_new[lhs].add(value)

                if "epsilon" not in f[symbol]:
                    break

            else:
                f_new[lhs].add("epsilon")

        if f_new == f:
            alive = False

        f = f_new

    return f

def follow():
    first_sets = first()

    l = {}
    for n in NONTERMINALS:
        l[n] = set()

    start_symbol = PRODUCTIONS[0][0]
    l[start_symbol].add("$")

    alive = True

    while alive:
        l_new = deepcopy(l)

        for n in NONTERMINALS:
            for lhs, rhs in PRODUCTIONS:
                for i, symbol in enumerate(rhs):
                    if symbol != n:
                        continue

                    suffix = rhs[i + 1:]
                    suffix_can_be_empty = True

                    for next_symbol in suffix:
                        for terminal in first_sets[next_symbol]:
                            if terminal != "epsilon":
                                l_new[n].add(terminal)

                        if "epsilon" not in first_sets[next_symbol]:
                            suffix_can_be_empty = False
                            break

                    if suffix_can_be_empty:
                        l_new[n].update(l[lhs])

        if l_new == l:
            alive = False

        l = l_new

    return l


def create_parsetable():
    first_sets = first()
    follow_sets = follow()
    parse_table = {}

    for nonterminal in NONTERMINALS:
        parse_table[nonterminal] = {}

    production_number = 1
    for lhs, rhs in PRODUCTIONS:
        first_of_rhs = set()
        rhs_can_be_empty = True

        for symbol in rhs:
            for terminal in first_sets[symbol]:
                if terminal != "epsilon":
                    first_of_rhs.add(terminal)

            if "epsilon" not in first_sets[symbol]:
                rhs_can_be_empty = False
                break

        if rhs_can_be_empty:
            first_of_rhs.add("epsilon")

        for terminal in first_of_rhs:
            if terminal == "epsilon":
                continue
            if terminal in parse_table[lhs]:
                existing = parse_table[lhs][terminal]
                raise ValueError(
                    f"LL(1) conflict for {lhs} with lookahead {terminal!r}: "
                    f"productions {existing} and {production_number}"
                )
            parse_table[lhs][terminal] = production_number

        if "epsilon" in first_of_rhs:
            for terminal in follow_sets[lhs]:
                if terminal in parse_table[lhs]:
                    existing = parse_table[lhs][terminal]
                    raise ValueError(
                        f"LL(1) conflict for {lhs} with lookahead {terminal!r}: "
                        f"productions {existing} and {production_number}"
                    )
                parse_table[lhs][terminal] = production_number

        production_number += 1

    return parse_table


def parse(tokens, parse_table):
    start_symbol = PRODUCTIONS[0][0]
    parse_tree = ParseTree(start_symbol)
    stack = [("$", -1), (start_symbol, 1)]
    production_order = []
    position = 0

    while len(stack) > 0:
        top, node_index = stack.pop()

        if position >= len(tokens):
            raise ValueError("PIF ended before the parser finished")

        lookahead = tokens[position]

        if top == "$":
            if lookahead != "$":
                raise ValueError(f"Unexpected token {lookahead!r} at end of parse")
            break

        if top in TERMINALS:
            if top != lookahead:
                raise ValueError(
                    f"Expected {top!r}, found {lookahead!r} at token {position}"
                )
            position += 1
            continue

        if top not in parse_table:
            raise ValueError(f"Unknown grammar symbol on stack: {top!r}")

        if lookahead not in parse_table[top]:
            raise ValueError(
                f"No parse-table entry for {top} with lookahead "
                f"{lookahead!r} at token {position}"
            )

        production_number = parse_table[top][lookahead]
        lhs, rhs = PRODUCTIONS[production_number - 1]

        if lhs != top:
            raise ValueError(
                f"Parse-table rule {production_number} does not expand {top}"
            )

        production_order.append(production_number)

        child_indices = parse_tree.add_children(node_index, rhs)
        for i in range(len(rhs) - 1, -1, -1):
            stack.append((rhs[i], child_indices[i]))

    if position != len(tokens) - 1:
        raise ValueError("Parser stopped before consuming all PIF tokens")

    return production_order, parse_tree


if __name__ == "__main__":
    print("Select a grammar:")
    print("1. g1 (seminar grammar)")
    print("2. g2 (Mini-DSL grammar)")
    selection = input("Enter 1 or 2: ").strip()

    if selection == "1":
        grammar_name = "g1"
    elif selection == "2":
        grammar_name = "g2"
    else:
        raise ValueError("Select 1 for g1 or 2 for g2")

    load_grammar(grammar_name)

    if grammar_name == "g1":
        input_path = Path(__file__).with_name("input_for_g1.txt")
        input_text = input_path.read_text(encoding="utf-8").strip()
        tokens = list(input_text)
        for token in tokens:
            if token not in TERMINALS:
                raise ValueError(f"Input for g1 contains unknown terminal {token!r}")
        tokens.append("$")
    else:
        input_path = Path(__file__).with_name("PIF.csv")
        tokens = read_pif_tokens(input_path)

    parse_table = create_parsetable()
    production_order, parse_tree = parse(tokens, parse_table)

    output_directory = Path(__file__).parent
    productions_path = output_directory / ("productions_" + grammar_name + ".csv")
    tree_path = output_directory / ("parse_tree_" + grammar_name + ".csv")

    with productions_path.open("w", newline="", encoding="utf-8") as output_file:
        writer = csv.writer(output_file)
        writer.writerow(["Order", "Production Number"])
        for order, production_number in enumerate(production_order, start=1):
            writer.writerow([order, production_number])

    with tree_path.open("w", newline="", encoding="utf-8") as output_file:
        writer = csv.writer(output_file)
        writer.writerow(
            ["Index", "Symbol", "Father Index", "Right Sibling Index"]
        )
        writer.writerows(parse_tree.to_table())

    print(f"Production sequence written to {productions_path}")
    print(f"Parse tree written to {tree_path}")