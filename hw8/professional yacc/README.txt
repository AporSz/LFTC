HW8 Yacc/Flex files

This directory contains:

- parser.y: the Yacc parser that consumes PIF.csv and ST.csv.
- lexer.l: the Flex source scanner that generates PIF and ST CSV files.
- y.tab.c and y.tab.h: generated from parser.y.
- g2_lexer.c: generated from this directory's lexer.l.
- lex.yy.c: the PIF-reading Flex adapter generated from ../../hw6/lexer.l
  for use with parser.y. This is distinct from lexer.l, which scans DSL source.

Generate and run the Yacc parser from this directory:

  yacc -d -o y.tab.c parser.y
  flex -o lex.yy.c ../../hw6/lexer.l
  gcc -D_POSIX_C_SOURCE=200809L -DHW8_PARSE_TREE_OPERATORS \
    -std=c11 -Wall -Wextra -Wpedantic \
    y.tab.c lex.yy.c -o hw8_parser
  ./hw8_parser --pif ../PIF.csv ../ST.csv

After a successful parse, the parser writes parse_tree_g2.csv beside the
hw8_parser executable. Its CSV columns and father/right-sibling indices match
../genAI/parse_tree_g2.csv. The tree preserves the exact logical-operator
spelling from the PIF (and/or versus &&/||).

Run the automated comparison suite from the hw8 directory:

  python3 testing/compare_yacc.py

For every case accepted by both parsers, the suite compares the GenAI and Yacc
parse-tree CSVs row by row. Yacc does not write a production-sequence CSV; the
suite checks production/reduction counts separately.

The HW8_PARSE_TREE_OPERATORS define enables the PIF adapter's logical-operator
variant field for this parser. Without it, the shared HW6 adapter keeps its
original behavior.

Generate PIF/ST from DSL source with this directory's lexer.l:

  flex -o g2_lexer.c lexer.l
  gcc -D_POSIX_C_SOURCE=200809L -std=c11 -Wall -Wextra -Wpedantic \
    g2_lexer.c -o g2_scanner
  ./g2_scanner ../input_for_g2.txt PIF.generated.csv ST.generated.csv

Generated executables and CSV files in these examples are written in this
directory.
