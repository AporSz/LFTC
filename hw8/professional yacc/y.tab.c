/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define yylex yylex_dispatch
int yylex_dispatch(void);
extern int pif_mode;
extern int lexical_errors;
int pif_open(const char *pif_path, const char *st_path);
void pif_close(void);

typedef struct TreeNode TreeNode;

struct TreeNode {
    char *symbol;
    TreeNode **children;
    size_t child_count;
    int index;
    int father_index;
    int right_sibling_index;
    TreeNode *allocated_next;
};

static TreeNode *allocated_nodes;
static TreeNode *tree_root;
static int tree_allocation_failed;
static int syntax_errors;
static int production_number;

static void trace(const char *production)
{
    printf("%d. %s\n", ++production_number, production);
}

static void *tree_allocate(size_t size)
{
    void *memory = malloc(size);
    if (memory == NULL) {
        fprintf(stderr, "Unable to allocate memory for parse tree\n");
        tree_allocation_failed = 1;
        return NULL;
    }
    return memory;
}

static char *tree_copy_string(const char *text)
{
    size_t length = strlen(text);
    char *copy = tree_allocate(length + 1);
    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}

static TreeNode *tree_node(const char *symbol, size_t child_count,
                           TreeNode *const children[])
{
    TreeNode *node = tree_allocate(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    *node = (TreeNode){0};
    node->symbol = tree_copy_string(symbol);
    if (node->symbol == NULL) {
        free(node);
        return NULL;
    }
    if (child_count > 0) {
        if (child_count > (size_t)-1 / sizeof(*node->children)) {
            fprintf(stderr, "Parse tree node has too many children\n");
            free(node->symbol);
            free(node);
            tree_allocation_failed = 1;
            return NULL;
        }
        node->children = tree_allocate(child_count * sizeof(*node->children));
        if (node->children == NULL) {
            free(node->symbol);
            free(node);
            return NULL;
        }
        for (size_t i = 0; i < child_count; i++) {
            if (children[i] == NULL) {
                fprintf(stderr, "Missing parse tree child for %s\n", symbol);
                free(node->children);
                free(node->symbol);
                free(node);
                tree_allocation_failed = 1;
                return NULL;
            }
            node->children[i] = children[i];
        }
    }
    node->child_count = child_count;
    node->right_sibling_index = -1;
    node->allocated_next = allocated_nodes;
    allocated_nodes = node;
    return node;
}

#define NODE0(name) tree_node((name), 0, NULL)
#define NODE1(name, a) tree_node((name), 1, (TreeNode *[]){(a)})
#define NODE2(name, a, b) tree_node((name), 2, (TreeNode *[]){(a), (b)})
#define NODE3(name, a, b, c) \
    tree_node((name), 3, (TreeNode *[]){(a), (b), (c)})
#define NODE4(name, a, b, c, d) \
    tree_node((name), 4, (TreeNode *[]){(a), (b), (c), (d)})
#define NODE5(name, a, b, c, d, e) \
    tree_node((name), 5, (TreeNode *[]){(a), (b), (c), (d), (e)})
#define NODE6(name, a, b, c, d, e, f) \
    tree_node((name), 6, (TreeNode *[]){(a), (b), (c), (d), (e), (f)})
#define NODE7(name, a, b, c, d, e, f, g) \
    tree_node((name), 7, (TreeNode *[]){(a), (b), (c), (d), (e), (f), (g)})
#define NODE8(name, a, b, c, d, e, f, g, h) \
    tree_node((name), 8, (TreeNode *[]){(a), (b), (c), (d), (e), (f), (g), (h)})
#define NODE9(name, a, b, c, d, e, f, g, h, i) \
    tree_node((name), 9, (TreeNode *[]){(a), (b), (c), (d), (e), (f), (g), (h), (i)})
#define LEAF(symbol) NODE0(symbol)
#define ID_NODE() NODE1("<id>", LEAF("id"))
#define NUMBER_NODE() NODE1("<number>", LEAF("number"))
#define STRING_NODE() NODE1("<string>", LEAF("string"))

typedef struct {
    TreeNode *node;
    int father_index;
} PendingNode;

static bool pending_push(PendingNode **items, size_t *count, size_t *capacity,
                         TreeNode *node, int father_index)
{
    if (*count == *capacity) {
        size_t new_capacity = *capacity == 0 ? 32 : *capacity * 2;
        PendingNode *new_items;
        if (new_capacity < *capacity ||
            new_capacity > (size_t)-1 / sizeof(**items)) {
            return false;
        }
        new_items = realloc(*items, new_capacity * sizeof(**items));
        if (new_items == NULL) {
            return false;
        }
        *items = new_items;
        *capacity = new_capacity;
    }
    (*items)[(*count)++] = (PendingNode){node, father_index};
    return true;
}

static bool ordered_append(TreeNode ***items, size_t *count, size_t *capacity,
                           TreeNode *node)
{
    if (*count == *capacity) {
        size_t new_capacity = *capacity == 0 ? 32 : *capacity * 2;
        TreeNode **new_items;
        if (new_capacity < *capacity ||
            new_capacity > (size_t)-1 / sizeof(**items)) {
            return false;
        }
        new_items = realloc(*items, new_capacity * sizeof(**items));
        if (new_items == NULL) {
            return false;
        }
        *items = new_items;
        *capacity = new_capacity;
    }
    (*items)[(*count)++] = node;
    return true;
}

static bool csv_write_symbol(FILE *output, const char *symbol)
{
    bool quote = strpbrk(symbol, ",\"\r\n") != NULL;
    if (quote && fputc('"', output) == EOF) {
        return false;
    }
    for (const char *p = symbol; *p != '\0'; p++) {
        if (*p == '"' && fputc('"', output) == EOF) {
            return false;
        }
        if (fputc((unsigned char)*p, output) == EOF) {
            return false;
        }
    }
    return !quote || fputc('"', output) != EOF;
}

static bool write_parse_tree(const char *path, TreeNode *root)
{
    PendingNode *pending = NULL;
    size_t pending_count = 0;
    size_t pending_capacity = 0;
    TreeNode **ordered = NULL;
    size_t ordered_count = 0;
    size_t ordered_capacity = 0;
    FILE *output = NULL;
    bool success = false;

    if (root == NULL ||
        !ordered_append(&ordered, &ordered_count, &ordered_capacity, root) ||
        !pending_push(&pending, &pending_count, &pending_capacity, root, -1)) {
        fprintf(stderr, "Unable to initialize parse-tree traversal\n");
        goto cleanup;
    }
    root->index = 1;
    root->father_index = -1;

    while (pending_count > 0) {
        PendingNode current = pending[--pending_count];
        if (current.node->child_count > (size_t)2147483647 - ordered_count) {
            fprintf(stderr, "Parse tree has too many nodes\n");
            goto cleanup;
        }
        for (size_t i = 0; i < current.node->child_count; i++) {
            TreeNode *child = current.node->children[i];
            child->index = (int)(ordered_count + 1);
            child->father_index = current.node->index;
            if (!ordered_append(&ordered, &ordered_count, &ordered_capacity,
                                child)) {
                fprintf(stderr, "Unable to index parse tree\n");
                goto cleanup;
            }
        }
        for (size_t i = current.node->child_count; i > 0; i--) {
            if (!pending_push(&pending, &pending_count, &pending_capacity,
                              current.node->children[i - 1],
                              current.node->index)) {
                fprintf(stderr, "Unable to traverse parse tree\n");
                goto cleanup;
            }
        }
        for (size_t i = 0; i + 1 < current.node->child_count; i++) {
            current.node->children[i]->right_sibling_index =
                current.node->children[i + 1]->index;
        }
    }

    output = fopen(path, "w");
    if (output == NULL) {
        perror(path);
        goto cleanup;
    }
    if (fprintf(output,
                "Index,Symbol,Father Index,Right Sibling Index\n") < 0) {
        goto cleanup;
    }
    for (size_t i = 0; i < ordered_count; i++) {
        TreeNode *node = ordered[i];
        if (fprintf(output, "%d,", node->index) < 0 ||
            !csv_write_symbol(output, node->symbol) ||
            fprintf(output, ",%d,%d\n", node->father_index,
                    node->right_sibling_index) < 0) {
            goto cleanup;
        }
    }
    success = !ferror(output);

cleanup:
    if (output != NULL && fclose(output) != 0) {
        perror(path);
        success = false;
    }
    free(pending);
    free(ordered);
    if (!success) {
        fprintf(stderr, "Unable to write parse tree: %s\n", path);
    }
    return success;
}

static void free_tree_nodes(void)
{
    while (allocated_nodes != NULL) {
        TreeNode *node = allocated_nodes;
        allocated_nodes = node->allocated_next;
        free(node->children);
        free(node->symbol);
        free(node);
    }
    tree_root = NULL;
}

void yyerror(const char *message)
{
    fprintf(stderr, "Syntax error: %s\n", message);
    ++syntax_errors;
}

#line 362 "y.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ID = 258,                      /* ID  */
    NUMBER = 259,                  /* NUMBER  */
    STRING = 260,                  /* STRING  */
    PLUS = 261,                    /* PLUS  */
    MINUS = 262,                   /* MINUS  */
    TIMES = 263,                   /* TIMES  */
    DIVIDE = 264,                  /* DIVIDE  */
    EQUALS = 265,                  /* EQUALS  */
    EQ = 266,                      /* EQ  */
    NE = 267,                      /* NE  */
    LT = 268,                      /* LT  */
    LE = 269,                      /* LE  */
    GT = 270,                      /* GT  */
    GE = 271,                      /* GE  */
    LPAREN = 272,                  /* LPAREN  */
    RPAREN = 273,                  /* RPAREN  */
    LBRACKET = 274,                /* LBRACKET  */
    RBRACKET = 275,                /* RBRACKET  */
    LBRACE = 276,                  /* LBRACE  */
    RBRACE = 277,                  /* RBRACE  */
    COMMA = 278,                   /* COMMA  */
    DOT = 279,                     /* DOT  */
    IMAGE = 280,                   /* IMAGE  */
    ARRAY = 281,                   /* ARRAY  */
    PIXEL = 282,                   /* PIXEL  */
    LOAD = 283,                    /* LOAD  */
    SAVE = 284,                    /* SAVE  */
    IF = 285,                      /* IF  */
    ELSE = 286,                    /* ELSE  */
    FOR = 287,                     /* FOR  */
    IN = 288,                      /* IN  */
    FUNCTION = 289,                /* FUNCTION  */
    RETURN = 290,                  /* RETURN  */
    VOID = 291,                    /* VOID  */
    SIZE = 292,                    /* SIZE  */
    AND = 293,                     /* AND  */
    OR = 294                       /* OR  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define ID 258
#define NUMBER 259
#define STRING 260
#define PLUS 261
#define MINUS 262
#define TIMES 263
#define DIVIDE 264
#define EQUALS 265
#define EQ 266
#define NE 267
#define LT 268
#define LE 269
#define GT 270
#define GE 271
#define LPAREN 272
#define RPAREN 273
#define LBRACKET 274
#define RBRACKET 275
#define LBRACE 276
#define RBRACE 277
#define COMMA 278
#define DOT 279
#define IMAGE 280
#define ARRAY 281
#define PIXEL 282
#define LOAD 283
#define SAVE 284
#define IF 285
#define ELSE 286
#define FOR 287
#define IN 288
#define FUNCTION 289
#define RETURN 290
#define VOID 291
#define SIZE 292
#define AND 293
#define OR 294

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 292 "parser.y"

    void *node;
    int token_variant;

#line 498 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_NUMBER = 4,                     /* NUMBER  */
  YYSYMBOL_STRING = 5,                     /* STRING  */
  YYSYMBOL_PLUS = 6,                       /* PLUS  */
  YYSYMBOL_MINUS = 7,                      /* MINUS  */
  YYSYMBOL_TIMES = 8,                      /* TIMES  */
  YYSYMBOL_DIVIDE = 9,                     /* DIVIDE  */
  YYSYMBOL_EQUALS = 10,                    /* EQUALS  */
  YYSYMBOL_EQ = 11,                        /* EQ  */
  YYSYMBOL_NE = 12,                        /* NE  */
  YYSYMBOL_LT = 13,                        /* LT  */
  YYSYMBOL_LE = 14,                        /* LE  */
  YYSYMBOL_GT = 15,                        /* GT  */
  YYSYMBOL_GE = 16,                        /* GE  */
  YYSYMBOL_LPAREN = 17,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 18,                    /* RPAREN  */
  YYSYMBOL_LBRACKET = 19,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 20,                  /* RBRACKET  */
  YYSYMBOL_LBRACE = 21,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 22,                    /* RBRACE  */
  YYSYMBOL_COMMA = 23,                     /* COMMA  */
  YYSYMBOL_DOT = 24,                       /* DOT  */
  YYSYMBOL_IMAGE = 25,                     /* IMAGE  */
  YYSYMBOL_ARRAY = 26,                     /* ARRAY  */
  YYSYMBOL_PIXEL = 27,                     /* PIXEL  */
  YYSYMBOL_LOAD = 28,                      /* LOAD  */
  YYSYMBOL_SAVE = 29,                      /* SAVE  */
  YYSYMBOL_IF = 30,                        /* IF  */
  YYSYMBOL_ELSE = 31,                      /* ELSE  */
  YYSYMBOL_FOR = 32,                       /* FOR  */
  YYSYMBOL_IN = 33,                        /* IN  */
  YYSYMBOL_FUNCTION = 34,                  /* FUNCTION  */
  YYSYMBOL_RETURN = 35,                    /* RETURN  */
  YYSYMBOL_VOID = 36,                      /* VOID  */
  YYSYMBOL_SIZE = 37,                      /* SIZE  */
  YYSYMBOL_AND = 38,                       /* AND  */
  YYSYMBOL_OR = 39,                        /* OR  */
  YYSYMBOL_YYACCEPT = 40,                  /* $accept  */
  YYSYMBOL_empty = 41,                     /* empty  */
  YYSYMBOL_program = 42,                   /* program  */
  YYSYMBOL_statements = 43,                /* statements  */
  YYSYMBOL_statement = 44,                 /* statement  */
  YYSYMBOL_init = 45,                      /* init  */
  YYSYMBOL_pixel_init_tail = 46,           /* pixel_init_tail  */
  YYSYMBOL_load = 47,                      /* load  */
  YYSYMBOL_save = 48,                      /* save  */
  YYSYMBOL_assign = 49,                    /* assign  */
  YYSYMBOL_assign_tail = 50,               /* assign_tail  */
  YYSYMBOL_assign_index_tail = 51,         /* assign_index_tail  */
  YYSYMBOL_if_stmt = 52,                   /* if_stmt  */
  YYSYMBOL_else_opt = 53,                  /* else_opt  */
  YYSYMBOL_for_stmt = 54,                  /* for_stmt  */
  YYSYMBOL_expression = 55,                /* expression  */
  YYSYMBOL_logical_expression = 56,        /* logical_expression  */
  YYSYMBOL_logical_expression_base = 57,   /* logical_expression_base  */
  YYSYMBOL_logical_expression_tail = 58,   /* logical_expression_tail  */
  YYSYMBOL_logical_op = 59,                /* logical_op  */
  YYSYMBOL_comparison_expression = 60,     /* comparison_expression  */
  YYSYMBOL_comparison_tail = 61,           /* comparison_tail  */
  YYSYMBOL_comp_op = 62,                   /* comp_op  */
  YYSYMBOL_arithmetic_expression = 63,     /* arithmetic_expression  */
  YYSYMBOL_arithmetic_expression_tail = 64, /* arithmetic_expression_tail  */
  YYSYMBOL_additive_operator = 65,         /* additive_operator  */
  YYSYMBOL_term = 66,                      /* term  */
  YYSYMBOL_term_tail = 67,                 /* term_tail  */
  YYSYMBOL_multiplicative_operator = 68,   /* multiplicative_operator  */
  YYSYMBOL_factor = 69,                    /* factor  */
  YYSYMBOL_factor_id_tail = 70,            /* factor_id_tail  */
  YYSYMBOL_function_call_tail = 71,        /* function_call_tail  */
  YYSYMBOL_second_index_opt = 72,          /* second_index_opt  */
  YYSYMBOL_index = 73,                     /* index  */
  YYSYMBOL_index_id_tail = 74,             /* index_id_tail  */
  YYSYMBOL_arguments_opt = 75,             /* arguments_opt  */
  YYSYMBOL_arguments = 76,                 /* arguments  */
  YYSYMBOL_arguments_tail = 77,            /* arguments_tail  */
  YYSYMBOL_function = 78,                  /* function  */
  YYSYMBOL_return_opt = 79,                /* return_opt  */
  YYSYMBOL_return_stmt = 80,               /* return_stmt  */
  YYSYMBOL_return_value = 81,              /* return_value  */
  YYSYMBOL_parameter_opt = 82,             /* parameter_opt  */
  YYSYMBOL_parameters = 83,                /* parameters  */
  YYSYMBOL_parameter_tail = 84             /* parameter_tail  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  40
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   159

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  40
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  45
/* YYNRULES -- Number of rules.  */
#define YYNRULES  84
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  186

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   294


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   321,   321,   325,   334,   339,   347,   349,   351,   353,
     355,   357,   359,   364,   370,   376,   385,   387,   392,   401,
     410,   415,   417,   422,   424,   429,   438,   440,   445,   454,
     459,   464,   469,   471,   476,   481,   489,   494,   496,   501,
     503,   505,   507,   509,   511,   516,   521,   523,   528,   530,
     535,   540,   542,   547,   549,   554,   556,   558,   563,   565,
     567,   572,   577,   579,   584,   586,   588,   593,   595,   600,
     602,   607,   612,   614,   619,   628,   630,   635,   640,   642,
     647,   649,   654,   659,   661
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "ID", "NUMBER",
  "STRING", "PLUS", "MINUS", "TIMES", "DIVIDE", "EQUALS", "EQ", "NE", "LT",
  "LE", "GT", "GE", "LPAREN", "RPAREN", "LBRACKET", "RBRACKET", "LBRACE",
  "RBRACE", "COMMA", "DOT", "IMAGE", "ARRAY", "PIXEL", "LOAD", "SAVE",
  "IF", "ELSE", "FOR", "IN", "FUNCTION", "RETURN", "VOID", "SIZE", "AND",
  "OR", "$accept", "empty", "program", "statements", "statement", "init",
  "pixel_init_tail", "load", "save", "assign", "assign_tail",
  "assign_index_tail", "if_stmt", "else_opt", "for_stmt", "expression",
  "logical_expression", "logical_expression_base",
  "logical_expression_tail", "logical_op", "comparison_expression",
  "comparison_tail", "comp_op", "arithmetic_expression",
  "arithmetic_expression_tail", "additive_operator", "term", "term_tail",
  "multiplicative_operator", "factor", "factor_id_tail",
  "function_call_tail", "second_index_opt", "index", "index_id_tail",
  "arguments_opt", "arguments", "arguments_tail", "function", "return_opt",
  "return_stmt", "return_value", "parameter_opt", "parameters",
  "parameter_tail", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-87)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      64,     2,     1,     7,    21,    25,    27,    26,    35,    44,
     -87,    52,   -87,    64,   -87,   -87,   -87,   -87,   -87,   -87,
     -87,    26,    28,   -87,    37,    39,    41,    61,    62,    22,
     -87,    26,    48,    12,   -87,    92,    56,    63,    40,    58,
     -87,   -87,   -87,   -87,    16,    63,    26,    60,    28,    28,
      28,    59,    72,    26,    28,   -87,   -87,   -87,    66,    64,
     -87,   -87,   -87,   -87,    26,   -87,   -87,   -87,   -87,   -87,
     -87,   -87,   -87,    26,   -87,   -87,   -87,   -87,    26,   -87,
     -87,   -87,   -87,    26,    28,    94,    73,    63,   -87,    56,
      81,     8,    77,    89,    88,   109,   110,   -87,    95,    99,
     -87,   102,   -87,   101,    12,   -87,    56,    63,   103,   105,
     -87,   108,   -87,   -87,    56,   -87,    63,    26,    28,   -87,
      28,   -87,    28,   111,   112,    26,   -87,   -87,   -87,   113,
     100,   -87,   -87,   -87,    64,   130,   -87,   -87,   114,   -87,
      56,   -87,   116,   117,   118,   -87,   -87,    95,    28,   -87,
     -87,   119,   -87,   -87,   122,   105,    64,   -87,   124,   -87,
      28,   -87,   125,    64,   -87,   -87,   104,    26,    14,   -87,
     126,    19,   -87,   127,   -87,   -87,   -87,    28,   -87,   -87,
     -87,   -87,   -87,   -87,   131,   -87
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       2,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       5,     0,     3,     2,     6,     7,     9,     8,    10,    11,
      12,     0,     0,    20,     0,     0,     0,     0,     0,     2,
      56,     0,     0,     2,    31,     2,     2,     2,     0,     0,
       1,     4,    21,    29,     2,     2,     0,     0,     0,     0,
       0,     0,     0,     2,     0,    60,    55,    58,     0,     2,
      34,    35,    33,    30,     0,    39,    40,    41,    42,    43,
      44,    38,    36,     0,    48,    49,    47,    45,     0,    53,
      54,    52,    50,     0,     0,     2,     0,     2,    64,     2,
       0,     0,     0,     0,     0,     0,     0,    70,     2,     0,
      69,     0,    57,     0,     2,    37,     2,     2,     0,     2,
      81,     0,    80,    67,     2,    65,     2,     0,     0,    22,
       0,    14,     0,     0,     0,     0,    73,    71,    61,     2,
       2,    32,    46,    51,     2,     0,    84,    82,     0,    68,
       2,    23,     0,     0,     0,    18,    19,     2,     0,    63,
      59,     0,    27,    25,     0,     2,     2,    66,     0,    13,
       0,    72,     0,     2,    28,    83,     2,     0,     0,    62,
       0,     0,    76,     0,    75,    24,    16,     0,    15,    26,
      79,    78,    77,    74,     0,    17
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -87,   -28,   -87,   -13,   -87,   -87,   -87,   -87,   -87,   -87,
     -87,   -87,   -87,   -87,   -87,   -51,   139,    83,    49,   -87,
     -87,   -87,   -87,   -20,   -86,   -87,    74,   -39,   -87,    71,
     115,   -87,   -87,   -35,   -87,   -87,   -87,     9,   -87,   -87,
     -87,   -87,   -87,   -87,     0
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    10,    11,    12,    13,    14,   178,    15,    16,    17,
      23,   119,    18,   153,    19,    42,    43,    33,    63,    64,
      34,    72,    73,    35,    77,    78,    36,    82,    83,    37,
      56,    57,   150,    47,    88,    99,   100,   127,    20,   173,
     174,   182,   111,   112,   137
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      41,    55,    98,   115,    24,    62,    89,    71,    76,    81,
      25,    58,    21,    92,    93,    94,    55,    81,   117,   101,
     132,    22,    29,    30,    26,    97,    90,   118,   139,    29,
      30,    44,    45,    53,   176,    54,    31,   177,    38,    53,
      86,    54,    27,    31,    28,    46,   103,    39,   114,   108,
      60,    61,    40,   105,   157,   180,    48,   110,    49,    81,
      50,    76,    74,    75,    51,    52,   141,     1,   133,    59,
     126,    79,    80,    84,   147,    85,    62,   140,    76,    81,
      91,   136,    95,   142,   102,   143,    76,   144,    81,     2,
       3,     4,     5,     6,     7,    96,     8,   109,     9,   116,
     120,   149,   152,    65,    66,    67,    68,    69,    70,   121,
     113,   122,    76,   162,   123,   124,   175,   128,   125,   126,
     181,   154,   129,   130,   134,   168,   138,   136,   135,   145,
     146,   151,   148,   155,   167,   156,   158,   159,   172,   171,
     163,   160,   184,   166,   164,   169,    32,   104,   179,   183,
     170,   185,   106,   131,   107,   165,   161,     0,     0,    87
};

static const yytype_int16 yycheck[] =
{
      13,    29,    53,    89,     3,    33,    45,    35,    36,    37,
       3,    31,    10,    48,    49,    50,    44,    45,    10,    54,
     106,    19,     3,     4,     3,    53,    46,    19,   114,     3,
       4,     3,     4,    17,    20,    19,    17,    23,     3,    17,
      24,    19,    17,    17,    17,    17,    59,     3,    87,    84,
      38,    39,     0,    73,   140,    36,    19,    85,    19,    87,
      19,    89,     6,     7,     3,     3,   117,     3,   107,    21,
      98,     8,     9,    33,   125,    17,   104,   116,   106,   107,
      20,   109,    23,   118,    18,   120,   114,   122,   116,    25,
      26,    27,    28,    29,    30,    23,    32,     3,    34,    18,
      23,   129,   130,    11,    12,    13,    14,    15,    16,    20,
      37,    23,   140,   148,     5,     5,   167,    18,    23,   147,
     171,   134,    20,    22,    21,   160,    18,   155,    23,    18,
      18,    31,    19,     3,    10,    21,    20,    20,   166,    35,
      21,    23,   177,   156,    22,    20,     7,    64,    22,    22,
     163,    20,    78,   104,    83,   155,   147,    -1,    -1,    44
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    25,    26,    27,    28,    29,    30,    32,    34,
      41,    42,    43,    44,    45,    47,    48,    49,    52,    54,
      78,    10,    19,    50,     3,     3,     3,    17,    17,     3,
       4,    17,    56,    57,    60,    63,    66,    69,     3,     3,
       0,    43,    55,    56,     3,     4,    17,    73,    19,    19,
      19,     3,     3,    17,    19,    41,    70,    71,    63,    21,
      38,    39,    41,    58,    59,    11,    12,    13,    14,    15,
      16,    41,    61,    62,     6,     7,    41,    64,    65,     8,
       9,    41,    67,    68,    33,    17,    24,    70,    74,    67,
      63,    20,    73,    73,    73,    23,    23,    41,    55,    75,
      76,    73,    18,    43,    57,    63,    66,    69,    73,     3,
      41,    82,    83,    37,    67,    64,    18,    10,    19,    51,
      23,    20,    23,     5,     5,    23,    41,    77,    18,    20,
      22,    58,    64,    67,    21,    23,    41,    84,    18,    64,
      67,    55,    73,    73,    73,    18,    18,    55,    19,    41,
      72,    31,    41,    53,    43,     3,    21,    64,    20,    20,
      23,    77,    73,    21,    22,    84,    43,    10,    73,    20,
      43,    35,    41,    79,    80,    55,    20,    23,    46,    22,
      36,    55,    81,    22,    73,    20
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    40,    41,    42,    43,    43,    44,    44,    44,    44,
      44,    44,    44,    45,    45,    45,    46,    46,    47,    48,
      49,    50,    50,    51,    51,    52,    53,    53,    54,    55,
      56,    57,    58,    58,    59,    59,    60,    61,    61,    62,
      62,    62,    62,    62,    62,    63,    64,    64,    65,    65,
      66,    67,    67,    68,    68,    69,    69,    69,    70,    70,
      70,    71,    72,    72,    73,    73,    73,    74,    74,    75,
      75,    76,    77,    77,    78,    79,    79,    80,    81,    81,
      82,    82,    83,    84,    84
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     7,     5,     9,     1,     3,     6,     6,
       2,     2,     4,     2,     5,     6,     4,     1,     7,     1,
       2,     1,     3,     1,     1,     1,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     2,     3,     1,     1,     1,
       2,     3,     1,     1,     1,     2,     1,     3,     1,     4,
       1,     3,     3,     1,     2,     3,     5,     2,     3,     1,
       1,     2,     3,     1,     9,     1,     1,     2,     1,     1,
       1,     1,     2,     3,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* empty: %empty  */
#line 321 "parser.y"
      { (yyval.node) = NULL; }
#line 1682 "y.tab.c"
    break;

  case 3: /* program: statements  */
#line 326 "parser.y"
      {
          (yyval.node) = NODE1("<program>", (yyvsp[0].node));
          tree_root = (yyval.node);
          trace("program -> statements");
      }
#line 1692 "y.tab.c"
    break;

  case 4: /* statements: statement statements  */
#line 335 "parser.y"
      {
          (yyval.node) = NODE2("<statements>", (yyvsp[-1].node), (yyvsp[0].node));
          trace("statements -> statement statements");
      }
#line 1701 "y.tab.c"
    break;

  case 5: /* statements: empty  */
#line 340 "parser.y"
      {
          (yyval.node) = NODE0("<statements>");
          trace("statements -> epsilon");
      }
#line 1710 "y.tab.c"
    break;

  case 6: /* statement: init  */
#line 348 "parser.y"
      { (yyval.node) = NODE1("<statement>", (yyvsp[0].node)); trace("statement -> init"); }
#line 1716 "y.tab.c"
    break;

  case 7: /* statement: load  */
#line 350 "parser.y"
      { (yyval.node) = NODE1("<statement>", (yyvsp[0].node)); trace("statement -> load"); }
#line 1722 "y.tab.c"
    break;

  case 8: /* statement: assign  */
#line 352 "parser.y"
      { (yyval.node) = NODE1("<statement>", (yyvsp[0].node)); trace("statement -> assign"); }
#line 1728 "y.tab.c"
    break;

  case 9: /* statement: save  */
#line 354 "parser.y"
      { (yyval.node) = NODE1("<statement>", (yyvsp[0].node)); trace("statement -> save"); }
#line 1734 "y.tab.c"
    break;

  case 10: /* statement: if_stmt  */
#line 356 "parser.y"
      { (yyval.node) = NODE1("<statement>", (yyvsp[0].node)); trace("statement -> if"); }
#line 1740 "y.tab.c"
    break;

  case 11: /* statement: for_stmt  */
#line 358 "parser.y"
      { (yyval.node) = NODE1("<statement>", (yyvsp[0].node)); trace("statement -> for"); }
#line 1746 "y.tab.c"
    break;

  case 12: /* statement: function  */
#line 360 "parser.y"
      { (yyval.node) = NODE1("<statement>", (yyvsp[0].node)); trace("statement -> function"); }
#line 1752 "y.tab.c"
    break;

  case 13: /* init: IMAGE ID LBRACKET index COMMA index RBRACKET  */
#line 365 "parser.y"
      {
          (yyval.node) = NODE7("<init>", LEAF("image"), ID_NODE(), LEAF("["),
                     (yyvsp[-3].node), LEAF(","), (yyvsp[-1].node), LEAF("]"));
          trace("init -> image ID [ index , index ]");
      }
#line 1762 "y.tab.c"
    break;

  case 14: /* init: ARRAY ID LBRACKET index RBRACKET  */
#line 371 "parser.y"
      {
          (yyval.node) = NODE5("<init>", LEAF("array"), ID_NODE(), LEAF("["),
                     (yyvsp[-1].node), LEAF("]"));
          trace("init -> array ID [ index ]");
      }
#line 1772 "y.tab.c"
    break;

  case 15: /* init: PIXEL ID LBRACKET index COMMA index COMMA index pixel_init_tail  */
#line 377 "parser.y"
      {
          (yyval.node) = NODE9("<init>", LEAF("pixel"), ID_NODE(), LEAF("["),
                     (yyvsp[-5].node), LEAF(","), (yyvsp[-3].node), LEAF(","), (yyvsp[-1].node), (yyvsp[0].node));
          trace("init -> pixel ID [ index , index , index pixel_init_tail");
      }
#line 1782 "y.tab.c"
    break;

  case 16: /* pixel_init_tail: RBRACKET  */
#line 386 "parser.y"
      { (yyval.node) = NODE1("<pixel_init_tail>", LEAF("]")); trace("pixel_init_tail -> ]"); }
#line 1788 "y.tab.c"
    break;

  case 17: /* pixel_init_tail: COMMA index RBRACKET  */
#line 388 "parser.y"
      { (yyval.node) = NODE3("<pixel_init_tail>", LEAF(","), (yyvsp[-1].node), LEAF("]")); trace("pixel_init_tail -> , index ]"); }
#line 1794 "y.tab.c"
    break;

  case 18: /* load: LOAD LPAREN ID COMMA STRING RPAREN  */
#line 393 "parser.y"
      {
          (yyval.node) = NODE6("<load>", LEAF("load"), LEAF("("), ID_NODE(),
                     LEAF(","), STRING_NODE(), LEAF(")"));
          trace("load -> load ( ID , string )");
      }
#line 1804 "y.tab.c"
    break;

  case 19: /* save: SAVE LPAREN ID COMMA STRING RPAREN  */
#line 402 "parser.y"
      {
          (yyval.node) = NODE6("<save>", LEAF("save"), LEAF("("), ID_NODE(),
                     LEAF(","), STRING_NODE(), LEAF(")"));
          trace("save -> save ( ID , string )");
      }
#line 1814 "y.tab.c"
    break;

  case 20: /* assign: ID assign_tail  */
#line 411 "parser.y"
      { (yyval.node) = NODE2("<assign>", ID_NODE(), (yyvsp[0].node)); trace("assign -> ID assign_tail"); }
#line 1820 "y.tab.c"
    break;

  case 21: /* assign_tail: EQUALS expression  */
#line 416 "parser.y"
      { (yyval.node) = NODE2("<assign_tail>", LEAF("="), (yyvsp[0].node)); trace("assign_tail -> = expression"); }
#line 1826 "y.tab.c"
    break;

  case 22: /* assign_tail: LBRACKET index RBRACKET assign_index_tail  */
#line 418 "parser.y"
      { (yyval.node) = NODE4("<assign_tail>", LEAF("["), (yyvsp[-2].node), LEAF("]"), (yyvsp[0].node)); trace("assign_tail -> [ index ] assign_index_tail"); }
#line 1832 "y.tab.c"
    break;

  case 23: /* assign_index_tail: EQUALS expression  */
#line 423 "parser.y"
      { (yyval.node) = NODE2("<assign_index_tail>", LEAF("="), (yyvsp[0].node)); trace("assign_index_tail -> = expression"); }
#line 1838 "y.tab.c"
    break;

  case 24: /* assign_index_tail: LBRACKET index RBRACKET EQUALS expression  */
#line 425 "parser.y"
      { (yyval.node) = NODE5("<assign_index_tail>", LEAF("["), (yyvsp[-3].node), LEAF("]"), LEAF("="), (yyvsp[0].node)); trace("assign_index_tail -> [ index ] = expression"); }
#line 1844 "y.tab.c"
    break;

  case 25: /* if_stmt: IF logical_expression LBRACE statements RBRACE else_opt  */
#line 430 "parser.y"
      {
          (yyval.node) = NODE6("<if>", LEAF("if"), (yyvsp[-4].node), LEAF("{"), (yyvsp[-2].node),
                     LEAF("}"), (yyvsp[0].node));
          trace("if -> if logical_expression { statements } else_opt");
      }
#line 1854 "y.tab.c"
    break;

  case 26: /* else_opt: ELSE LBRACE statements RBRACE  */
#line 439 "parser.y"
      { (yyval.node) = NODE4("<else_opt>", LEAF("else"), LEAF("{"), (yyvsp[-1].node), LEAF("}")); trace("else_opt -> else { statements }"); }
#line 1860 "y.tab.c"
    break;

  case 27: /* else_opt: empty  */
#line 441 "parser.y"
      { (yyval.node) = NODE0("<else_opt>"); trace("else_opt -> epsilon"); }
#line 1866 "y.tab.c"
    break;

  case 28: /* for_stmt: FOR ID IN index LBRACE statements RBRACE  */
#line 446 "parser.y"
      {
          (yyval.node) = NODE7("<for>", LEAF("for"), ID_NODE(), LEAF("in"),
                     (yyvsp[-3].node), LEAF("{"), (yyvsp[-1].node), LEAF("}"));
          trace("for -> for ID in index { statements }");
      }
#line 1876 "y.tab.c"
    break;

  case 29: /* expression: logical_expression  */
#line 455 "parser.y"
      { (yyval.node) = NODE1("<expression>", (yyvsp[0].node)); trace("expression -> logical_expression"); }
#line 1882 "y.tab.c"
    break;

  case 30: /* logical_expression: logical_expression_base logical_expression_tail  */
#line 460 "parser.y"
      { (yyval.node) = NODE2("<logical_expression>", (yyvsp[-1].node), (yyvsp[0].node)); trace("logical_expression -> logical_expression_base logical_expression_tail"); }
#line 1888 "y.tab.c"
    break;

  case 31: /* logical_expression_base: comparison_expression  */
#line 465 "parser.y"
      { (yyval.node) = NODE1("<logical_expression_base>", (yyvsp[0].node)); trace("logical_expression_base -> comparison_expression"); }
#line 1894 "y.tab.c"
    break;

  case 32: /* logical_expression_tail: logical_op logical_expression_base logical_expression_tail  */
#line 470 "parser.y"
      { (yyval.node) = NODE3("<logical_expression_tail>", (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); trace("logical_expression_tail -> logical_op logical_expression_base logical_expression_tail"); }
#line 1900 "y.tab.c"
    break;

  case 33: /* logical_expression_tail: empty  */
#line 472 "parser.y"
      { (yyval.node) = NODE0("<logical_expression_tail>"); trace("logical_expression_tail -> epsilon"); }
#line 1906 "y.tab.c"
    break;

  case 34: /* logical_op: AND  */
#line 477 "parser.y"
      {
          (yyval.node) = NODE1("<logical_op>", LEAF((yyvsp[0].token_variant) ? "&&" : "and"));
          trace("logical_op -> and");
      }
#line 1915 "y.tab.c"
    break;

  case 35: /* logical_op: OR  */
#line 482 "parser.y"
      {
          (yyval.node) = NODE1("<logical_op>", LEAF((yyvsp[0].token_variant) ? "||" : "or"));
          trace("logical_op -> or");
      }
#line 1924 "y.tab.c"
    break;

  case 36: /* comparison_expression: arithmetic_expression comparison_tail  */
#line 490 "parser.y"
      { (yyval.node) = NODE2("<comparison_expression>", (yyvsp[-1].node), (yyvsp[0].node)); trace("comparison_expression -> arithmetic_expression comparison_tail"); }
#line 1930 "y.tab.c"
    break;

  case 37: /* comparison_tail: comp_op arithmetic_expression  */
#line 495 "parser.y"
      { (yyval.node) = NODE2("<comparison_tail>", (yyvsp[-1].node), (yyvsp[0].node)); trace("comparison_tail -> comp_op arithmetic_expression"); }
#line 1936 "y.tab.c"
    break;

  case 38: /* comparison_tail: empty  */
#line 497 "parser.y"
      { (yyval.node) = NODE0("<comparison_tail>"); trace("comparison_tail -> epsilon"); }
#line 1942 "y.tab.c"
    break;

  case 39: /* comp_op: EQ  */
#line 502 "parser.y"
      { (yyval.node) = NODE1("<comp_op>", LEAF("==")); trace("comp_op -> =="); }
#line 1948 "y.tab.c"
    break;

  case 40: /* comp_op: NE  */
#line 504 "parser.y"
      { (yyval.node) = NODE1("<comp_op>", LEAF("!=")); trace("comp_op -> !="); }
#line 1954 "y.tab.c"
    break;

  case 41: /* comp_op: LT  */
#line 506 "parser.y"
      { (yyval.node) = NODE1("<comp_op>", LEAF("<")); trace("comp_op -> <"); }
#line 1960 "y.tab.c"
    break;

  case 42: /* comp_op: LE  */
#line 508 "parser.y"
      { (yyval.node) = NODE1("<comp_op>", LEAF("<=")); trace("comp_op -> <="); }
#line 1966 "y.tab.c"
    break;

  case 43: /* comp_op: GT  */
#line 510 "parser.y"
      { (yyval.node) = NODE1("<comp_op>", LEAF(">")); trace("comp_op -> >"); }
#line 1972 "y.tab.c"
    break;

  case 44: /* comp_op: GE  */
#line 512 "parser.y"
      { (yyval.node) = NODE1("<comp_op>", LEAF(">=")); trace("comp_op -> >="); }
#line 1978 "y.tab.c"
    break;

  case 45: /* arithmetic_expression: term arithmetic_expression_tail  */
#line 517 "parser.y"
      { (yyval.node) = NODE2("<arithmetic_expression>", (yyvsp[-1].node), (yyvsp[0].node)); trace("arithmetic_expression -> term arithmetic_expression_tail"); }
#line 1984 "y.tab.c"
    break;

  case 46: /* arithmetic_expression_tail: additive_operator term arithmetic_expression_tail  */
#line 522 "parser.y"
      { (yyval.node) = NODE3("<arithmetic_expression_tail>", (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); trace("arithmetic_expression_tail -> additive_operator term arithmetic_expression_tail"); }
#line 1990 "y.tab.c"
    break;

  case 47: /* arithmetic_expression_tail: empty  */
#line 524 "parser.y"
      { (yyval.node) = NODE0("<arithmetic_expression_tail>"); trace("arithmetic_expression_tail -> epsilon"); }
#line 1996 "y.tab.c"
    break;

  case 48: /* additive_operator: PLUS  */
#line 529 "parser.y"
      { (yyval.node) = NODE1("<additive_operator>", LEAF("+")); trace("additive_operator -> +"); }
#line 2002 "y.tab.c"
    break;

  case 49: /* additive_operator: MINUS  */
#line 531 "parser.y"
      { (yyval.node) = NODE1("<additive_operator>", LEAF("-")); trace("additive_operator -> -"); }
#line 2008 "y.tab.c"
    break;

  case 50: /* term: factor term_tail  */
#line 536 "parser.y"
      { (yyval.node) = NODE2("<term>", (yyvsp[-1].node), (yyvsp[0].node)); trace("term -> factor term_tail"); }
#line 2014 "y.tab.c"
    break;

  case 51: /* term_tail: multiplicative_operator factor term_tail  */
#line 541 "parser.y"
      { (yyval.node) = NODE3("<term_tail>", (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); trace("term_tail -> multiplicative_operator factor term_tail"); }
#line 2020 "y.tab.c"
    break;

  case 52: /* term_tail: empty  */
#line 543 "parser.y"
      { (yyval.node) = NODE0("<term_tail>"); trace("term_tail -> epsilon"); }
#line 2026 "y.tab.c"
    break;

  case 53: /* multiplicative_operator: TIMES  */
#line 548 "parser.y"
      { (yyval.node) = NODE1("<multiplicative_operator>", LEAF("*")); trace("multiplicative_operator -> *"); }
#line 2032 "y.tab.c"
    break;

  case 54: /* multiplicative_operator: DIVIDE  */
#line 550 "parser.y"
      { (yyval.node) = NODE1("<multiplicative_operator>", LEAF("/")); trace("multiplicative_operator -> /"); }
#line 2038 "y.tab.c"
    break;

  case 55: /* factor: ID factor_id_tail  */
#line 555 "parser.y"
      { (yyval.node) = NODE2("<factor>", ID_NODE(), (yyvsp[0].node)); trace("factor -> ID factor_id_tail"); }
#line 2044 "y.tab.c"
    break;

  case 56: /* factor: NUMBER  */
#line 557 "parser.y"
      { (yyval.node) = NODE1("<factor>", NUMBER_NODE()); trace("factor -> number"); }
#line 2050 "y.tab.c"
    break;

  case 57: /* factor: LPAREN arithmetic_expression RPAREN  */
#line 559 "parser.y"
      { (yyval.node) = NODE3("<factor>", LEAF("("), (yyvsp[-1].node), LEAF(")")); trace("factor -> ( arithmetic_expression )"); }
#line 2056 "y.tab.c"
    break;

  case 58: /* factor_id_tail: function_call_tail  */
#line 564 "parser.y"
      { (yyval.node) = NODE1("<factor_id_tail>", (yyvsp[0].node)); trace("factor_id_tail -> function_call_tail"); }
#line 2062 "y.tab.c"
    break;

  case 59: /* factor_id_tail: LBRACKET index RBRACKET second_index_opt  */
#line 566 "parser.y"
      { (yyval.node) = NODE4("<factor_id_tail>", LEAF("["), (yyvsp[-2].node), LEAF("]"), (yyvsp[0].node)); trace("factor_id_tail -> [ index ] second_index_opt"); }
#line 2068 "y.tab.c"
    break;

  case 60: /* factor_id_tail: empty  */
#line 568 "parser.y"
      { (yyval.node) = NODE0("<factor_id_tail>"); trace("factor_id_tail -> epsilon"); }
#line 2074 "y.tab.c"
    break;

  case 61: /* function_call_tail: LPAREN arguments_opt RPAREN  */
#line 573 "parser.y"
      { (yyval.node) = NODE3("<function_call_tail>", LEAF("("), (yyvsp[-1].node), LEAF(")")); trace("function_call_tail -> ( arguments_opt )"); }
#line 2080 "y.tab.c"
    break;

  case 62: /* second_index_opt: LBRACKET index RBRACKET  */
#line 578 "parser.y"
      { (yyval.node) = NODE3("<second_index_opt>", LEAF("["), (yyvsp[-1].node), LEAF("]")); trace("second_index_opt -> [ index ]"); }
#line 2086 "y.tab.c"
    break;

  case 63: /* second_index_opt: empty  */
#line 580 "parser.y"
      { (yyval.node) = NODE0("<second_index_opt>"); trace("second_index_opt -> epsilon"); }
#line 2092 "y.tab.c"
    break;

  case 64: /* index: ID index_id_tail  */
#line 585 "parser.y"
      { (yyval.node) = NODE2("<index>", ID_NODE(), (yyvsp[0].node)); trace("index -> ID index_id_tail"); }
#line 2098 "y.tab.c"
    break;

  case 65: /* index: NUMBER term_tail arithmetic_expression_tail  */
#line 587 "parser.y"
      { (yyval.node) = NODE3("<index>", NUMBER_NODE(), (yyvsp[-1].node), (yyvsp[0].node)); trace("index -> number term_tail arithmetic_expression_tail"); }
#line 2104 "y.tab.c"
    break;

  case 66: /* index: LPAREN arithmetic_expression RPAREN term_tail arithmetic_expression_tail  */
#line 589 "parser.y"
      { (yyval.node) = NODE5("<index>", LEAF("("), (yyvsp[-3].node), LEAF(")"), (yyvsp[-1].node), (yyvsp[0].node)); trace("index -> ( arithmetic_expression ) term_tail arithmetic_expression_tail"); }
#line 2110 "y.tab.c"
    break;

  case 67: /* index_id_tail: DOT SIZE  */
#line 594 "parser.y"
      { (yyval.node) = NODE2("<index_id_tail>", LEAF("."), LEAF("size")); trace("index_id_tail -> . size"); }
#line 2116 "y.tab.c"
    break;

  case 68: /* index_id_tail: factor_id_tail term_tail arithmetic_expression_tail  */
#line 596 "parser.y"
      { (yyval.node) = NODE3("<index_id_tail>", (yyvsp[-2].node), (yyvsp[-1].node), (yyvsp[0].node)); trace("index_id_tail -> factor_id_tail term_tail arithmetic_expression_tail"); }
#line 2122 "y.tab.c"
    break;

  case 69: /* arguments_opt: arguments  */
#line 601 "parser.y"
      { (yyval.node) = NODE1("<arguments_opt>", (yyvsp[0].node)); trace("arguments_opt -> arguments"); }
#line 2128 "y.tab.c"
    break;

  case 70: /* arguments_opt: empty  */
#line 603 "parser.y"
      { (yyval.node) = NODE0("<arguments_opt>"); trace("arguments_opt -> epsilon"); }
#line 2134 "y.tab.c"
    break;

  case 71: /* arguments: expression arguments_tail  */
#line 608 "parser.y"
      { (yyval.node) = NODE2("<arguments>", (yyvsp[-1].node), (yyvsp[0].node)); trace("arguments -> expression arguments_tail"); }
#line 2140 "y.tab.c"
    break;

  case 72: /* arguments_tail: COMMA expression arguments_tail  */
#line 613 "parser.y"
      { (yyval.node) = NODE3("<arguments_tail>", LEAF(","), (yyvsp[-1].node), (yyvsp[0].node)); trace("arguments_tail -> , expression arguments_tail"); }
#line 2146 "y.tab.c"
    break;

  case 73: /* arguments_tail: empty  */
#line 615 "parser.y"
      { (yyval.node) = NODE0("<arguments_tail>"); trace("arguments_tail -> epsilon"); }
#line 2152 "y.tab.c"
    break;

  case 74: /* function: FUNCTION ID LPAREN parameter_opt RPAREN LBRACE statements return_opt RBRACE  */
#line 620 "parser.y"
      {
          (yyval.node) = NODE9("<function>", LEAF("function"), ID_NODE(), LEAF("("),
                     (yyvsp[-5].node), LEAF(")"), LEAF("{"), (yyvsp[-2].node), (yyvsp[-1].node), LEAF("}"));
          trace("function -> function ID ( parameter_opt ) { statements return_opt }");
      }
#line 2162 "y.tab.c"
    break;

  case 75: /* return_opt: return_stmt  */
#line 629 "parser.y"
      { (yyval.node) = NODE1("<return_opt>", (yyvsp[0].node)); trace("return_opt -> return"); }
#line 2168 "y.tab.c"
    break;

  case 76: /* return_opt: empty  */
#line 631 "parser.y"
      { (yyval.node) = NODE0("<return_opt>"); trace("return_opt -> epsilon"); }
#line 2174 "y.tab.c"
    break;

  case 77: /* return_stmt: RETURN return_value  */
#line 636 "parser.y"
      { (yyval.node) = NODE2("<return>", LEAF("return"), (yyvsp[0].node)); trace("return -> return return_value"); }
#line 2180 "y.tab.c"
    break;

  case 78: /* return_value: expression  */
#line 641 "parser.y"
      { (yyval.node) = NODE1("<return_value>", (yyvsp[0].node)); trace("return_value -> expression"); }
#line 2186 "y.tab.c"
    break;

  case 79: /* return_value: VOID  */
#line 643 "parser.y"
      { (yyval.node) = NODE1("<return_value>", LEAF("void")); trace("return_value -> void"); }
#line 2192 "y.tab.c"
    break;

  case 80: /* parameter_opt: parameters  */
#line 648 "parser.y"
      { (yyval.node) = NODE1("<parameter_opt>", (yyvsp[0].node)); trace("parameter_opt -> parameters"); }
#line 2198 "y.tab.c"
    break;

  case 81: /* parameter_opt: empty  */
#line 650 "parser.y"
      { (yyval.node) = NODE0("<parameter_opt>"); trace("parameter_opt -> epsilon"); }
#line 2204 "y.tab.c"
    break;

  case 82: /* parameters: ID parameter_tail  */
#line 655 "parser.y"
      { (yyval.node) = NODE2("<parameters>", ID_NODE(), (yyvsp[0].node)); trace("parameters -> ID parameter_tail"); }
#line 2210 "y.tab.c"
    break;

  case 83: /* parameter_tail: COMMA ID parameter_tail  */
#line 660 "parser.y"
      { (yyval.node) = NODE3("<parameter_tail>", LEAF(","), ID_NODE(), (yyvsp[0].node)); trace("parameter_tail -> , ID parameter_tail"); }
#line 2216 "y.tab.c"
    break;

  case 84: /* parameter_tail: empty  */
#line 662 "parser.y"
      { (yyval.node) = NODE0("<parameter_tail>"); trace("parameter_tail -> epsilon"); }
#line 2222 "y.tab.c"
    break;


#line 2226 "y.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 665 "parser.y"


int main(int argc, char **argv)
{
    int parse_result;
    char output_path[4096];
    const char *program_name;
    const char *slash;
    size_t directory_length;

    if (argc != 4 || strcmp(argv[1], "--pif") != 0) {
        fprintf(stderr, "Usage: %s --pif PIF.csv ST.csv\n", argv[0]);
        return EXIT_FAILURE;
    }

    pif_mode = 1;
    if (pif_open(argv[2], argv[3]) != 0) {
        return EXIT_FAILURE;
    }

    printf("=== Production trace from PIF.csv ===\n");
    parse_result = yyparse();
    pif_close();

    if (parse_result != 0 || syntax_errors != 0 || lexical_errors != 0 ||
        tree_allocation_failed || tree_root == NULL) {
        if (tree_root == NULL && parse_result == 0 && syntax_errors == 0) {
            fprintf(stderr, "Parser completed without producing a parse tree\n");
        }
        free_tree_nodes();
        return EXIT_FAILURE;
    }

    program_name = argv[0];
    slash = strrchr(program_name, '/');
    directory_length = slash == NULL ? 0 : (size_t)(slash - program_name + 1);
    if (directory_length + strlen("parse_tree_g2.csv") >= sizeof(output_path)) {
        fprintf(stderr, "Parse-tree output path is too long\n");
        free_tree_nodes();
        return EXIT_FAILURE;
    }
    if (directory_length > 0) {
        memcpy(output_path, program_name, directory_length);
    }
    strcpy(output_path + directory_length, "parse_tree_g2.csv");

    if (!write_parse_tree(output_path, tree_root)) {
        free_tree_nodes();
        return EXIT_FAILURE;
    }
    printf("Parse tree written to %s\n", output_path);
    printf("Parsing completed successfully.\n");
    free_tree_nodes();
    return EXIT_SUCCESS;
}
