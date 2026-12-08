/*
 * Laboratory 8 - GenAI-Translated C Parser Implementation
 * Language: Cloud Infrastructure DSL
 *
 * Direct C translation of parser.y (107 grammar productions) without Yacc/Bison.
 * Architecture:
 *   - Recursive-descent parser with an expandable lookahead token buffer
 *   - Iterative loops for all left-recursive grammar rules, emitting production
 *     indices (1..107) in post-order so the derivation trace is 100% identical
 *     to the bottom-up LALR(1) reduction sequence produced by GNU Bison.
 *   - Bounded lookahead disambiguation for:
 *       (a) simple_condition '(' condition ')' vs expression relation expression
 *       (b) case_statement terminating BREAK ';' vs inner break_statement
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "st.h"
#include "genai_parser.h"

YYSTYPE yylval = 0;

int yylex(void);
void yyerror(const char *s);

extern int line_num;
extern FILE *yyin;
extern SymbolTable sym_table;
extern PIF pif_table;

/* Output file pointer for production indices */
FILE *prod_fp = NULL;

/* Runtime flags (identical CLI contract to reference Yacc/Bison parser) */
int pif_mode = 0;
int quiet_mode = 0;
int bench_mode = 0;
unsigned long long prod_count = 0;
unsigned long long prod_checksum = 0;

FILE *pif_in = NULL;
extern int flex_yylex(void);
int pif_yylex(void);

static inline void emit(int prodnum) {
    prod_count++;
    prod_checksum = prod_checksum * 131ULL + (unsigned long long)prodnum;
    if (!bench_mode) {
        if (prod_fp) fprintf(prod_fp, "%d ", prodnum);
        if (!quiet_mode) printf("%d ", prodnum);
    }
}

/* ================================================================== */
/*  Lookahead Token Ring Buffer (preserves exact per-token line_num)  */
/* ================================================================== */

typedef struct {
    int tok;
    int line;
} LookaheadToken;

typedef struct {
    LookaheadToken *data;
    size_t head;
    size_t count;
    size_t capacity;
    int eof_reached;
} TokenBuffer;

static TokenBuffer tok_buf = { NULL, 0, 0, 0, 0 };
static int has_syntax_error = 0;

static void tb_init(void) {
    tok_buf.capacity = 64;
    tok_buf.data = (LookaheadToken *)malloc(tok_buf.capacity * sizeof(LookaheadToken));
    tok_buf.head = 0;
    tok_buf.count = 0;
    tok_buf.eof_reached = 0;
}

static void tb_free(void) {
    free(tok_buf.data);
    tok_buf.data = NULL;
    tok_buf.head = 0;
    tok_buf.count = 0;
    tok_buf.capacity = 0;
    tok_buf.eof_reached = 0;
}

static void tb_grow(void) {
    size_t new_cap = tok_buf.capacity * 2;
    LookaheadToken *new_data = (LookaheadToken *)malloc(new_cap * sizeof(LookaheadToken));
    if (!new_data) {
        fprintf(stderr, "Fatal: Out of memory expanding parser lookahead buffer\n");
        exit(2);
    }
    for (size_t i = 0; i < tok_buf.count; i++) {
        new_data[i] = tok_buf.data[(tok_buf.head + i) % tok_buf.capacity];
    }
    free(tok_buf.data);
    tok_buf.data = new_data;
    tok_buf.head = 0;
    tok_buf.capacity = new_cap;
}

static void tb_fill_to(size_t needed) {
    while (tok_buf.count < needed && !tok_buf.eof_reached) {
        if (tok_buf.count == tok_buf.capacity) {
            tb_grow();
        }
        int t = yylex();
        size_t tail = (tok_buf.head + tok_buf.count) % tok_buf.capacity;
        tok_buf.data[tail].tok = t;
        tok_buf.data[tail].line = line_num;
        tok_buf.count++;
        if (t == 0) {
            tok_buf.eof_reached = 1;
        }
    }
}

static inline int peek_tok(size_t offset) {
    if (offset >= tok_buf.count) {
        tb_fill_to(offset + 1);
    }
    if (offset >= tok_buf.count) {
        return 0; /* YYEOF */
    }
    return tok_buf.data[(tok_buf.head + offset) % tok_buf.capacity].tok;
}

static inline int cur_tok_line(void) {
    if (tok_buf.count == 0) {
        tb_fill_to(1);
    }
    if (tok_buf.count == 0) {
        return line_num;
    }
    return tok_buf.data[tok_buf.head].line;
}

static inline void advance_tok(void) {
    if (tok_buf.count == 0) {
        tb_fill_to(1);
    }
    if (tok_buf.count > 0) {
        tok_buf.head = (tok_buf.head + 1) % tok_buf.capacity;
        tok_buf.count--;
    }
}

static int report_syntax_error(void) {
    if (!has_syntax_error) {
        has_syntax_error = 1;
        int saved_line = line_num;
        line_num = cur_tok_line();
        yyerror("syntax error");
        line_num = saved_line;
    }
    return 0;
}

static inline int expect_tok(int expected) {
    if (peek_tok(0) == expected) {
        advance_tok();
        return 1;
    }
    return report_syntax_error();
}

/* ================================================================== */
/*  Token Classification Helpers                                      */
/* ================================================================== */

static inline int is_simple_type(int tok) {
    return tok == INT_T || tok == STRING_T || tok == BOOLEAN_T ||
           tok == STATE_T || tok == IP_ADDRESS_T;
}

static inline int is_io_word(int tok) {
    return tok == PING_SERVER || tok == SPIN_UP_INSTANCE ||
           tok == KILL_INSTANCE || tok == LOG_ALERT;
}

static inline int is_process_word(int tok) {
    return tok == START || tok == STOP || tok == RESTART ||
           tok == ENABLE || tok == DISABLE;
}

static inline int is_builtin_word(int tok) {
    return tok == STATUS || tok == AUTOSTART;
}

static inline int is_relation(int tok) {
    return tok == EQ || tok == NE || tok == '<' ||
           tok == LE || tok == '>' || tok == GE;
}

static inline int is_statement_start(int tok) {
    return is_simple_type(tok) || tok == PROCESS_T || tok == GROUP_T ||
           tok == ID || is_io_word(tok) || is_process_word(tok) ||
           tok == IF || tok == SWITCH || tok == WHILE || tok == FOR ||
           tok == TRY || tok == BREAK || tok == CONTINUE || tok == WAIT_SECONDS;
}

/*
 * Disambiguates '(' condition ')' (rule 54) vs '(' expression ')' relation ... (rule 52).
 * In this grammar, expressions never contain relational operators (==, !=, <, <=, >, >=)
 * or logical operators (and, or, not), whereas every valid condition must contain at
 * least one relational operator or 'not'. Scanning inside the matching '(' ... ')'
 * pair decides rule 54 vs rule 52 deterministically for arbitrary nesting depth.
 */
static int is_parenthesized_condition(void) {
    if (peek_tok(0) != '(') return 0;
    int depth = 0;
    for (size_t i = 0; ; i++) {
        int t = peek_tok(i);
        if (t == 0) return 0;
        if (t == '(') {
            depth++;
        } else if (t == ')') {
            depth--;
            if (depth == 0) {
                return 0; /* Matching ')' reached with no relation/logical op inside */
            }
        } else if (is_relation(t) || t == NOT || t == AND || t == OR) {
            return 1;
        }
    }
}

/* ================================================================== */
/*  Forward Declarations of Grammar Nonterminals                      */
/* ================================================================== */

static int parse_program(void);
static int parse_statements_list(int stop_at_case_break);
static int parse_statement(void);
static int parse_declaration_statement(void);
static int parse_identifier_list(void);
static int parse_assign_statement(void);
static int parse_assign_statement_nosemi(void);
static int parse_io_statement(void);
static int parse_process_statement(void);
static int parse_wait_statement(void);
static int parse_if_statement(void);
static int parse_else_branch(void);
static int parse_switch_statement(void);
static int parse_case_list(void);
static int parse_case_statement(void);
static int parse_default_case(void);
static int parse_while_statement(void);
static int parse_for_statement(void);
static int parse_for_init(void);
static int parse_break_statement(void);
static int parse_continue_statement(void);
static int parse_try_statement(void);
static int parse_condition(void);
static int parse_simple_condition(void);
static int parse_expression(void);
static int parse_multiplicative_expr(void);
static int parse_term(void);
static int parse_builtin_call(void);
static int parse_type(void);
static int parse_simple_type(void);
static int parse_constant(void);
static int parse_boolean_constant(void);
static int parse_state_constant(void);
static int parse_io_reserved_word(void);
static int parse_process_reserved_word(void);
static int parse_builtin_reserved_word(void);
static int parse_add_op(void);
static int parse_mul_op(void);
static int parse_relation(void);
static int parse_logical_operator(void);

/* ================================================================== */
/*  Grammar Productions (strictly numbered 1 .. 107)                  */
/* ================================================================== */

/* 1: program -> statements_list */
static int parse_program(void) {
    if (!parse_statements_list(0)) return 0;
    /* Reduce program -> statements_list (default reduction in LALR(1)) before verifying EOF */
    emit(1);
    if (peek_tok(0) != 0) {
        return report_syntax_error();
    }
    return 1;
}

/* 2 - 3: statements_list -> statement | statements_list statement */
static int parse_statements_list(int stop_at_case_break) {
    if (!parse_statement()) return 0;
    emit(2);

    while (is_statement_start(peek_tok(0))) {
        if (stop_at_case_break && peek_tok(0) == BREAK && peek_tok(1) == ';') {
            int after = peek_tok(2);
            if (after == CASE || after == DEFAULT || after == '}') {
                /* Terminating BREAK ';' belongs to case_statement (rule 40) */
                break;
            }
        }
        if (!parse_statement()) return 0;
        emit(3);
    }
    return 1;
}

/* 4 - 15: statement */
static int parse_statement(void) {
    int tok = peek_tok(0);
    if (is_simple_type(tok) || tok == PROCESS_T || tok == GROUP_T) {
        if (!parse_declaration_statement()) return 0;
        emit(4);
        return 1;
    }
    if (tok == ID) {
        if (!parse_assign_statement()) return 0;
        emit(5);
        return 1;
    }
    if (is_io_word(tok)) {
        if (!parse_io_statement()) return 0;
        emit(6);
        return 1;
    }
    if (is_process_word(tok)) {
        if (!parse_process_statement()) return 0;
        emit(7);
        return 1;
    }
    switch (tok) {
        case IF:
            if (!parse_if_statement()) return 0;
            emit(8);
            return 1;
        case SWITCH:
            if (!parse_switch_statement()) return 0;
            emit(9);
            return 1;
        case WHILE:
            if (!parse_while_statement()) return 0;
            emit(10);
            return 1;
        case FOR:
            if (!parse_for_statement()) return 0;
            emit(11);
            return 1;
        case TRY:
            if (!parse_try_statement()) return 0;
            emit(12);
            return 1;
        case BREAK:
            if (!parse_break_statement()) return 0;
            emit(13);
            return 1;
        case CONTINUE:
            if (!parse_continue_statement()) return 0;
            emit(14);
            return 1;
        case WAIT_SECONDS:
            if (!parse_wait_statement()) return 0;
            emit(15);
            return 1;
        default:
            return report_syntax_error();
    }
}

/* 16 - 24: declaration_statement */
static int parse_declaration_statement(void) {
    int tok = peek_tok(0);

    if (is_simple_type(tok)) {
        if (!parse_type()) return 0;
        if (!expect_tok(ID)) return 0;
        if (peek_tok(0) == ';') {
            advance_tok();
            emit(16);
            return 1;
        }
        if (peek_tok(0) == '=') {
            advance_tok();
            if (!parse_expression()) return 0;
            if (!expect_tok(';')) return 0;
            emit(17);
            return 1;
        }
        return report_syntax_error();
    }

    if (tok == PROCESS_T) {
        advance_tok();
        if (peek_tok(0) == ID) {
            advance_tok();
            if (peek_tok(0) == ';') {
                advance_tok();
                emit(18);
                return 1;
            }
            if (peek_tok(0) == '{') {
                advance_tok();
                if (!expect_tok(DEPENDS_ON)) return 0;
                if (!expect_tok(':')) return 0;
                if (!parse_identifier_list()) return 0;
                if (!expect_tok('}')) return 0;
                if (!expect_tok(';')) return 0;
                emit(19);
                return 1;
            }
            return report_syntax_error();
        }
        if (peek_tok(0) == '[') {
            advance_tok();
            if (!expect_tok(NUMBER)) return 0;
            if (!expect_tok(']')) return 0;
            if (!expect_tok(ID)) return 0;
            if (peek_tok(0) == ';') {
                advance_tok();
                emit(21);
                return 1;
            }
            if (peek_tok(0) == '=') {
                advance_tok();
                if (!parse_expression()) return 0;
                if (!expect_tok(';')) return 0;
                emit(22);
                return 1;
            }
            return report_syntax_error();
        }
        return report_syntax_error();
    }

    if (tok == GROUP_T) {
        advance_tok();
        if (peek_tok(0) == ID) {
            advance_tok();
            if (!expect_tok('=')) return 0;
            if (!expect_tok('[')) return 0;
            if (!parse_identifier_list()) return 0;
            if (!expect_tok(']')) return 0;
            if (!expect_tok(';')) return 0;
            emit(20);
            return 1;
        }
        if (peek_tok(0) == '[') {
            advance_tok();
            if (!expect_tok(NUMBER)) return 0;
            if (!expect_tok(']')) return 0;
            if (!expect_tok(ID)) return 0;
            if (peek_tok(0) == ';') {
                advance_tok();
                emit(23);
                return 1;
            }
            if (peek_tok(0) == '=') {
                advance_tok();
                if (!parse_expression()) return 0;
                if (!expect_tok(';')) return 0;
                emit(24);
                return 1;
            }
            return report_syntax_error();
        }
        return report_syntax_error();
    }

    return report_syntax_error();
}

/* 25 - 26: identifier_list */
static int parse_identifier_list(void) {
    if (!expect_tok(ID)) return 0;
    emit(25);
    while (peek_tok(0) == ',') {
        advance_tok();
        if (!expect_tok(ID)) return 0;
        emit(26);
    }
    return 1;
}

/* 27 - 28: assign_statement */
static int parse_assign_statement(void) {
    if (!expect_tok(ID)) return 0;
    if (peek_tok(0) == '=') {
        advance_tok();
        if (!parse_expression()) return 0;
        if (!expect_tok(';')) return 0;
        emit(27);
        return 1;
    }
    if (peek_tok(0) == '[') {
        advance_tok();
        if (!parse_expression()) return 0;
        if (!expect_tok(']')) return 0;
        if (!expect_tok('=')) return 0;
        if (!parse_expression()) return 0;
        if (!expect_tok(';')) return 0;
        emit(28);
        return 1;
    }
    return report_syntax_error();
}

/* 29 - 30: assign_statement_nosemi */
static int parse_assign_statement_nosemi(void) {
    if (!expect_tok(ID)) return 0;
    if (peek_tok(0) == '=') {
        advance_tok();
        if (!parse_expression()) return 0;
        emit(29);
        return 1;
    }
    if (peek_tok(0) == '[') {
        advance_tok();
        if (!parse_expression()) return 0;
        if (!expect_tok(']')) return 0;
        if (!expect_tok('=')) return 0;
        if (!parse_expression()) return 0;
        emit(30);
        return 1;
    }
    return report_syntax_error();
}

/* 31: io_statement */
static int parse_io_statement(void) {
    if (!parse_io_reserved_word()) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_expression()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok(';')) return 0;
    emit(31);
    return 1;
}

/* 32: process_statement */
static int parse_process_statement(void) {
    if (!parse_process_reserved_word()) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_expression()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok(';')) return 0;
    emit(32);
    return 1;
}

/* 33: wait_statement */
static int parse_wait_statement(void) {
    if (!expect_tok(WAIT_SECONDS)) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_expression()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok(';')) return 0;
    emit(33);
    return 1;
}

/* 34: if_statement */
static int parse_if_statement(void) {
    if (!expect_tok(IF)) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_condition()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok('{')) return 0;
    if (!parse_statements_list(0)) return 0;
    if (!expect_tok('}')) return 0;
    if (!parse_else_branch()) return 0;
    emit(34);
    return 1;
}

/* 35 - 36: else_branch */
static int parse_else_branch(void) {
    if (peek_tok(0) == ELSE) {
        advance_tok();
        if (!expect_tok('{')) return 0;
        if (!parse_statements_list(0)) return 0;
        if (!expect_tok('}')) return 0;
        emit(35);
        return 1;
    }
    emit(36);
    return 1;
}

/* 37: switch_statement */
static int parse_switch_statement(void) {
    if (!expect_tok(SWITCH)) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_expression()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok('{')) return 0;
    if (!parse_case_list()) return 0;
    if (!parse_default_case()) return 0;
    if (!expect_tok('}')) return 0;
    emit(37);
    return 1;
}

/* 38 - 39: case_list */
static int parse_case_list(void) {
    if (!parse_case_statement()) return 0;
    emit(38);
    while (peek_tok(0) == CASE) {
        if (!parse_case_statement()) return 0;
        emit(39);
    }
    return 1;
}

/* 40: case_statement */
static int parse_case_statement(void) {
    if (!expect_tok(CASE)) return 0;
    if (!parse_constant()) return 0;
    if (!expect_tok(':')) return 0;
    if (!parse_statements_list(1)) return 0;
    if (!expect_tok(BREAK)) return 0;
    if (!expect_tok(';')) return 0;
    emit(40);
    return 1;
}

/* 41 - 42: default_case */
static int parse_default_case(void) {
    if (peek_tok(0) == DEFAULT) {
        advance_tok();
        if (!expect_tok(':')) return 0;
        if (!parse_statements_list(0)) return 0;
        emit(41);
        return 1;
    }
    emit(42);
    return 1;
}

/* 43: while_statement */
static int parse_while_statement(void) {
    if (!expect_tok(WHILE)) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_condition()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok('{')) return 0;
    if (!parse_statements_list(0)) return 0;
    if (!expect_tok('}')) return 0;
    emit(43);
    return 1;
}

/* 44: for_statement */
static int parse_for_statement(void) {
    if (!expect_tok(FOR)) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_for_init()) return 0;
    if (!parse_condition()) return 0;
    if (!expect_tok(';')) return 0;
    if (!parse_assign_statement_nosemi()) return 0;
    if (!expect_tok(')')) return 0;
    if (!expect_tok('{')) return 0;
    if (!parse_statements_list(0)) return 0;
    if (!expect_tok('}')) return 0;
    emit(44);
    return 1;
}

/* 45 - 46: for_init */
static int parse_for_init(void) {
    int tok = peek_tok(0);
    if (is_simple_type(tok) || tok == PROCESS_T || tok == GROUP_T) {
        if (!parse_declaration_statement()) return 0;
        emit(45);
        return 1;
    }
    if (tok == ID) {
        if (!parse_assign_statement()) return 0;
        emit(46);
        return 1;
    }
    return report_syntax_error();
}

/* 47: break_statement */
static int parse_break_statement(void) {
    if (!expect_tok(BREAK)) return 0;
    if (!expect_tok(';')) return 0;
    emit(47);
    return 1;
}

/* 48: continue_statement */
static int parse_continue_statement(void) {
    if (!expect_tok(CONTINUE)) return 0;
    if (!expect_tok(';')) return 0;
    emit(48);
    return 1;
}

/* 49: try_statement */
static int parse_try_statement(void) {
    if (!expect_tok(TRY)) return 0;
    if (!expect_tok('{')) return 0;
    if (!parse_statements_list(0)) return 0;
    if (!expect_tok('}')) return 0;
    if (!expect_tok(CATCH)) return 0;
    if (!expect_tok('{')) return 0;
    if (!parse_statements_list(0)) return 0;
    if (!expect_tok('}')) return 0;
    emit(49);
    return 1;
}

/* 50 - 51: condition */
static int parse_condition(void) {
    if (!parse_simple_condition()) return 0;
    emit(50);
    while (peek_tok(0) == AND || peek_tok(0) == OR) {
        if (!parse_logical_operator()) return 0;
        if (!parse_simple_condition()) return 0;
        emit(51);
    }
    return 1;
}

/* 52 - 54: simple_condition */
static int parse_simple_condition(void) {
    int tok = peek_tok(0);
    if (tok == NOT) {
        advance_tok();
        if (!expect_tok('(')) return 0;
        if (!parse_condition()) return 0;
        if (!expect_tok(')')) return 0;
        emit(53);
        return 1;
    }
    if (tok == '(' && is_parenthesized_condition()) {
        advance_tok();
        if (!parse_condition()) return 0;
        if (!expect_tok(')')) return 0;
        emit(54);
        return 1;
    }
    if (!parse_expression()) return 0;
    if (!parse_relation()) return 0;
    if (!parse_expression()) return 0;
    emit(52);
    return 1;
}

/* 55 - 56: expression */
static int parse_expression(void) {
    if (!parse_multiplicative_expr()) return 0;
    emit(55);
    while (peek_tok(0) == '+' || peek_tok(0) == '-') {
        if (!parse_add_op()) return 0;
        if (!parse_multiplicative_expr()) return 0;
        emit(56);
    }
    return 1;
}

/* 57 - 58: multiplicative_expr */
static int parse_multiplicative_expr(void) {
    if (!parse_term()) return 0;
    emit(57);
    while (peek_tok(0) == '*' || peek_tok(0) == '/' || peek_tok(0) == '%') {
        if (!parse_mul_op()) return 0;
        if (!parse_term()) return 0;
        emit(58);
    }
    return 1;
}

/* 59 - 66: term */
static int parse_term(void) {
    int tok = peek_tok(0);
    if (tok == ID) {
        advance_tok();
        if (peek_tok(0) == '[') {
            advance_tok();
            if (!parse_expression()) return 0;
            if (!expect_tok(']')) return 0;
            emit(60);
            return 1;
        }
        emit(59);
        return 1;
    }
    if (tok == NUMBER) {
        advance_tok();
        emit(61);
        return 1;
    }
    if (tok == STRING_CONST) {
        advance_tok();
        emit(62);
        return 1;
    }
    if (tok == TRUE_T || tok == FALSE_T) {
        if (!parse_boolean_constant()) return 0;
        emit(63);
        return 1;
    }
    if (tok == RUNNING_T || tok == STOPPED_T || tok == ERROR_T) {
        if (!parse_state_constant()) return 0;
        emit(64);
        return 1;
    }
    if (is_builtin_word(tok)) {
        if (!parse_builtin_call()) return 0;
        emit(65);
        return 1;
    }
    if (tok == '(') {
        advance_tok();
        if (!parse_expression()) return 0;
        if (!expect_tok(')')) return 0;
        emit(66);
        return 1;
    }
    return report_syntax_error();
}

/* 67: builtin_call */
static int parse_builtin_call(void) {
    if (!parse_builtin_reserved_word()) return 0;
    if (!expect_tok('(')) return 0;
    if (!parse_expression()) return 0;
    if (!expect_tok(')')) return 0;
    emit(67);
    return 1;
}

/* 68 - 69: type */
static int parse_type(void) {
    if (!parse_simple_type()) return 0;
    if (peek_tok(0) == '[') {
        advance_tok();
        if (!expect_tok(NUMBER)) return 0;
        if (!expect_tok(']')) return 0;
        emit(69);
        return 1;
    }
    emit(68);
    return 1;
}

/* 70 - 74: simple_type */
static int parse_simple_type(void) {
    switch (peek_tok(0)) {
        case INT_T:        advance_tok(); emit(70); return 1;
        case STRING_T:     advance_tok(); emit(71); return 1;
        case BOOLEAN_T:    advance_tok(); emit(72); return 1;
        case STATE_T:      advance_tok(); emit(73); return 1;
        case IP_ADDRESS_T: advance_tok(); emit(74); return 1;
        default:           return report_syntax_error();
    }
}

/* 75 - 78: constant */
static int parse_constant(void) {
    int tok = peek_tok(0);
    if (tok == NUMBER) {
        advance_tok();
        emit(75);
        return 1;
    }
    if (tok == STRING_CONST) {
        advance_tok();
        emit(76);
        return 1;
    }
    if (tok == TRUE_T || tok == FALSE_T) {
        if (!parse_boolean_constant()) return 0;
        emit(77);
        return 1;
    }
    if (tok == RUNNING_T || tok == STOPPED_T || tok == ERROR_T) {
        if (!parse_state_constant()) return 0;
        emit(78);
        return 1;
    }
    return report_syntax_error();
}

/* 79 - 80: boolean_constant */
static int parse_boolean_constant(void) {
    switch (peek_tok(0)) {
        case TRUE_T:  advance_tok(); emit(79); return 1;
        case FALSE_T: advance_tok(); emit(80); return 1;
        default:      return report_syntax_error();
    }
}

/* 81 - 83: state_constant */
static int parse_state_constant(void) {
    switch (peek_tok(0)) {
        case RUNNING_T: advance_tok(); emit(81); return 1;
        case STOPPED_T: advance_tok(); emit(82); return 1;
        case ERROR_T:   advance_tok(); emit(83); return 1;
        default:        return report_syntax_error();
    }
}

/* 84 - 87: io_reserved_word */
static int parse_io_reserved_word(void) {
    switch (peek_tok(0)) {
        case PING_SERVER:      advance_tok(); emit(84); return 1;
        case SPIN_UP_INSTANCE: advance_tok(); emit(85); return 1;
        case KILL_INSTANCE:    advance_tok(); emit(86); return 1;
        case LOG_ALERT:        advance_tok(); emit(87); return 1;
        default:               return report_syntax_error();
    }
}

/* 88 - 92: process_reserved_word */
static int parse_process_reserved_word(void) {
    switch (peek_tok(0)) {
        case START:   advance_tok(); emit(88); return 1;
        case STOP:    advance_tok(); emit(89); return 1;
        case RESTART: advance_tok(); emit(90); return 1;
        case ENABLE:  advance_tok(); emit(91); return 1;
        case DISABLE: advance_tok(); emit(92); return 1;
        default:      return report_syntax_error();
    }
}

/* 93 - 94: builtin_reserved_word */
static int parse_builtin_reserved_word(void) {
    switch (peek_tok(0)) {
        case STATUS:    advance_tok(); emit(93); return 1;
        case AUTOSTART: advance_tok(); emit(94); return 1;
        default:        return report_syntax_error();
    }
}

/* 95 - 96: add_op */
static int parse_add_op(void) {
    switch (peek_tok(0)) {
        case '+': advance_tok(); emit(95); return 1;
        case '-': advance_tok(); emit(96); return 1;
        default:  return report_syntax_error();
    }
}

/* 97 - 99: mul_op */
static int parse_mul_op(void) {
    switch (peek_tok(0)) {
        case '*': advance_tok(); emit(97); return 1;
        case '/': advance_tok(); emit(98); return 1;
        case '%': advance_tok(); emit(99); return 1;
        default:  return report_syntax_error();
    }
}

/* 100 - 105: relation */
static int parse_relation(void) {
    switch (peek_tok(0)) {
        case EQ:  advance_tok(); emit(100); return 1;
        case NE:  advance_tok(); emit(101); return 1;
        case '<': advance_tok(); emit(102); return 1;
        case LE:  advance_tok(); emit(103); return 1;
        case '>': advance_tok(); emit(104); return 1;
        case GE:  advance_tok(); emit(105); return 1;
        default:  return report_syntax_error();
    }
}

/* 106 - 107: logical_operator */
static int parse_logical_operator(void) {
    switch (peek_tok(0)) {
        case AND: advance_tok(); emit(106); return 1;
        case OR:  advance_tok(); emit(107); return 1;
        default:  return report_syntax_error();
    }
}

/* ================================================================== */
/*  yyparse() Entry Point                                             */
/* ================================================================== */

int yyparse(void) {
    has_syntax_error = 0;
    tb_init();
    int ok = parse_program();
    tb_free();
    return (ok && !has_syntax_error) ? 0 : 1;
}

void yyerror(const char *s) {
    fprintf(stderr, "Parse error at line %d: %s\n", line_num, s);
}

/* ================================================================== */
/*  PIF File Lexer: reads tokens line-by-line from a PIF table        */
/* ================================================================== */

static char *trim_str(char *s) {
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') s++;
    if (*s == '\0') return s;
    char *end = s + strlen(s) - 1;
    while (end > s && (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')) {
        *end = '\0';
        end--;
    }
    return s;
}

int pif_yylex(void) {
    char buf[1024];
    while (fgets(buf, sizeof(buf), pif_in)) {
        if (buf[0] == '=' || buf[0] == '-' || strstr(buf, "Line") || strstr(buf, "Total Tokens"))
            continue;

        char *p1 = strchr(buf, '|');
        if (!p1) continue;
        char *p2 = strchr(p1 + 1, '|');
        if (!p2) continue;
        char *p3 = strchr(p2 + 1, '|');
        if (!p3) continue;

        *p1 = '\0';
        *p2 = '\0';
        *p3 = '\0';

        char *line_s   = trim_str(buf);
        char *token_s  = trim_str(p1 + 1);
        char *lexeme_s = trim_str(p3 + 1);

        if (line_s[0] != '\0') {
            line_num = atoi(line_s);
        }

        if (strcmp(token_s, "id") == 0) return ID;

        if (strcmp(token_s, "const") == 0) {
            if (strcmp(lexeme_s, "true") == 0) return TRUE_T;
            if (strcmp(lexeme_s, "false") == 0) return FALSE_T;
            if (strcmp(lexeme_s, "RUNNING") == 0) return RUNNING_T;
            if (strcmp(lexeme_s, "STOPPED") == 0) return STOPPED_T;
            if (strcmp(lexeme_s, "ERROR") == 0) return ERROR_T;
            if (lexeme_s[0] == '"') return STRING_CONST;
            return NUMBER;
        }

        if (strcmp(token_s, "int") == 0) return INT_T;
        if (strcmp(token_s, "string") == 0) return STRING_T;
        if (strcmp(token_s, "boolean") == 0) return BOOLEAN_T;
        if (strcmp(token_s, "process") == 0) return PROCESS_T;
        if (strcmp(token_s, "state") == 0) return STATE_T;
        if (strcmp(token_s, "group") == 0) return GROUP_T;
        if (strcmp(token_s, "ip_address") == 0) return IP_ADDRESS_T;

        if (strcmp(token_s, "depends_on") == 0) return DEPENDS_ON;
        if (strcmp(token_s, "if") == 0) return IF;
        if (strcmp(token_s, "else") == 0) return ELSE;
        if (strcmp(token_s, "switch") == 0) return SWITCH;
        if (strcmp(token_s, "case") == 0) return CASE;
        if (strcmp(token_s, "default") == 0) return DEFAULT;
        if (strcmp(token_s, "while") == 0) return WHILE;
        if (strcmp(token_s, "for") == 0) return FOR;
        if (strcmp(token_s, "break") == 0) return BREAK;
        if (strcmp(token_s, "continue") == 0) return CONTINUE;
        if (strcmp(token_s, "try") == 0) return TRY;
        if (strcmp(token_s, "catch") == 0) return CATCH;
        if (strcmp(token_s, "wait_seconds") == 0) return WAIT_SECONDS;

        if (strcmp(token_s, "ping_server") == 0) return PING_SERVER;
        if (strcmp(token_s, "spin_up_instance") == 0) return SPIN_UP_INSTANCE;
        if (strcmp(token_s, "kill_instance") == 0) return KILL_INSTANCE;
        if (strcmp(token_s, "log_alert") == 0) return LOG_ALERT;
        if (strcmp(token_s, "start") == 0) return START;
        if (strcmp(token_s, "stop") == 0) return STOP;
        if (strcmp(token_s, "restart") == 0) return RESTART;
        if (strcmp(token_s, "enable") == 0) return ENABLE;
        if (strcmp(token_s, "disable") == 0) return DISABLE;
        if (strcmp(token_s, "status") == 0) return STATUS;
        if (strcmp(token_s, "autostart") == 0) return AUTOSTART;

        if (strcmp(token_s, "and") == 0) return AND;
        if (strcmp(token_s, "or") == 0) return OR;
        if (strcmp(token_s, "not") == 0) return NOT;

        if (strcmp(token_s, "==") == 0) return EQ;
        if (strcmp(token_s, "!=") == 0) return NE;
        if (strcmp(token_s, "<=") == 0) return LE;
        if (strcmp(token_s, ">=") == 0) return GE;

        if (strlen(token_s) == 1) {
            return (unsigned char)token_s[0];
        }
    }
    return 0; /* EOF */
}

/* yylex dispatcher */
int yylex(void) {
    if (pif_mode) {
        return pif_yylex();
    }
    return flex_yylex();
}

/* ================================================================== */
/*  Main Entry Point                                                  */
/* ================================================================== */

int main(int argc, char **argv) {
    const char *input_file = NULL;
    const char *prod_file  = "productions.out";
    const char *pif_file   = "PIF.out";
    const char *st_file    = "ST.out";

    int pos_arg = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--pif") == 0 || strcmp(argv[i], "-p") == 0) {
            pif_mode = 1;
        } else if (strcmp(argv[i], "--quiet") == 0 || strcmp(argv[i], "-q") == 0) {
            quiet_mode = 1;
        } else if (strcmp(argv[i], "--bench") == 0 || strcmp(argv[i], "-b") == 0) {
            bench_mode = 1;
            quiet_mode = 1;
        } else {
            if (pos_arg == 0) {
                input_file = argv[i];
                pos_arg++;
            } else if (pos_arg == 1) {
                prod_file = argv[i];
                pos_arg++;
            } else if (pos_arg == 2) {
                pif_file = argv[i];
                pos_arg++;
            } else if (pos_arg == 3) {
                st_file = argv[i];
                pos_arg++;
            }
        }
    }

    if (!input_file) {
        input_file = pif_mode ? "PIF.out" : "program1.cloud.txt";
    }

    FILE *in_fp = fopen(input_file, "r");
    if (!in_fp) {
        fprintf(stderr, "Error: Cannot open input file '%s'\n", input_file);
        return 1;
    }

    if (!bench_mode) {
        prod_fp = fopen(prod_file, "w");
        if (!prod_fp) {
            fprintf(stderr, "Error: Cannot open output productions file '%s'\n", prod_file);
            fclose(in_fp);
            return 1;
        }
    }

    if (pif_mode) {
        pif_in = in_fp;
        if (!quiet_mode) printf("Parsing from PIF input: '%s' ...\n", input_file);
    } else {
        yyin = in_fp;
        st_init(&sym_table);
        pif_init(&pif_table);
        if (bench_mode) pif_table.enabled = 0;
        if (!quiet_mode) printf("Parsing source program: '%s' (Lex + GenAI C) ...\n", input_file);
    }

    int result = yyparse();

    if (!bench_mode) {
        if (!quiet_mode) printf("\n");
        fprintf(prod_fp, "\n");
        fclose(prod_fp);
    }
    fclose(in_fp);

    int total_tokens = pif_table.count;
    if (!pif_mode) {
        if (!bench_mode) {
            pif_write_file(&pif_table, pif_file);
            st_write_file(&sym_table, st_file);
        }
        pif_free(&pif_table);
    }

    if (bench_mode) {
        printf("RESULT=%d PRODUCTIONS=%llu CHECKSUM=%llu TOKENS=%d\n",
               result, prod_count, prod_checksum, total_tokens);
    } else if (!quiet_mode) {
        if (result == 0) {
            printf("Parsing completed successfully (0 syntax errors).\n");
            printf("Production sequence saved to '%s'.\n", prod_file);
            if (!pif_mode) {
                printf("Generated PIF: '%s' (%d tokens), ST: '%s' (%d symbols).\n",
                       pif_file, pif_table.count, st_file, sym_table.count);
            }
        } else {
            printf("Parsing finished with syntax errors.\n");
        }
    }

    return result;
}
