Build from the hw8/genAI directory:

  gcc -std=c11 -Wall -Wextra -Wpedantic -g main.c -o c_parser

Run the standard grammars:

  ./c_parser g1
  ./c_parser g2

Test g3.txt against the normal PIF:

  ./c_parser g3

Test g2.txt against the PIF with a deleted token row:

  ./c_parser g2 ../PIF_bad.csv

The g3 and bad-PIF cases are expected to fail: g3 references the undefined
nonterminal <load>, and PIF_bad.csv omits a token from the program. The
optional PIF path is accepted for g2 and g3. Successful parses write
production and parse-tree CSV files in this directory; failed parses leave
existing output files untouched.

Run the complete test suite from the hw8 directory:

  python3 testing/compare_outputs.py

The script compiles the C parser, runs g1, the standard g2 PIF, a generated
simple mini-DSL PIF for "x = 10", g3, and PIF_bad.csv. It compares production
sequences and parse trees with the Python parser for valid inputs. Test files,
executables, and outputs are isolated in a temporary directory.

The Yacc parser and Flex source scanner are stored separately in
../professional yacc/; see that folder's README.txt for build commands.
