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
  gcc -D_POSIX_C_SOURCE=200809L -std=c11 -Wall -Wextra -Wpedantic \
    y.tab.c lex.yy.c -o hw8_parser
  ./hw8_parser --pif ../PIF.csv ../ST.csv

Generate PIF/ST from DSL source with this directory's lexer.l:

  flex -o g2_lexer.c lexer.l
  gcc -D_POSIX_C_SOURCE=200809L -std=c11 -Wall -Wextra -Wpedantic \
    g2_lexer.c -o g2_scanner
  ./g2_scanner ../input_for_g2.txt PIF.generated.csv ST.generated.csv

Generated executables and CSV files in these examples are written in this
directory.
