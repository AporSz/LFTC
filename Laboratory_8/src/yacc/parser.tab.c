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

/*
 * Laboratory 8 - Reference Yacc/Bison Parser (from Laboratory 6)
 * Language: Cloud Infrastructure DSL
 *
 * Each semantic action records/prints the production index (1..107)
 * applied during LALR(1) reduction, producing the derivation sequence.
 *
 * Supports:
 *   - Standard Lex+Yacc mode (source .cloud.txt input)
 *   - PIF mode (--pif <pif_file>)
 *   - Quiet mode (--quiet / -q): suppresses stdout production trace (still writes files)
 *   - Benchmark mode (--bench / -b): disables file output & PIF buffering to isolate pure parse time
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "st.h"

int yylex(void);
void yyerror(const char *s);

extern int line_num;
extern FILE *yyin;
extern SymbolTable sym_table;
extern PIF pif_table;

/* Output file pointer for production indices */
FILE *prod_fp = NULL;

/* Runtime flags */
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

#line 122 "parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT_T = 3,                      /* INT_T  */
  YYSYMBOL_STRING_T = 4,                   /* STRING_T  */
  YYSYMBOL_BOOLEAN_T = 5,                  /* BOOLEAN_T  */
  YYSYMBOL_PROCESS_T = 6,                  /* PROCESS_T  */
  YYSYMBOL_STATE_T = 7,                    /* STATE_T  */
  YYSYMBOL_GROUP_T = 8,                    /* GROUP_T  */
  YYSYMBOL_IP_ADDRESS_T = 9,               /* IP_ADDRESS_T  */
  YYSYMBOL_DEPENDS_ON = 10,                /* DEPENDS_ON  */
  YYSYMBOL_IF = 11,                        /* IF  */
  YYSYMBOL_ELSE = 12,                      /* ELSE  */
  YYSYMBOL_SWITCH = 13,                    /* SWITCH  */
  YYSYMBOL_CASE = 14,                      /* CASE  */
  YYSYMBOL_DEFAULT = 15,                   /* DEFAULT  */
  YYSYMBOL_WHILE = 16,                     /* WHILE  */
  YYSYMBOL_FOR = 17,                       /* FOR  */
  YYSYMBOL_BREAK = 18,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 19,                  /* CONTINUE  */
  YYSYMBOL_TRY = 20,                       /* TRY  */
  YYSYMBOL_CATCH = 21,                     /* CATCH  */
  YYSYMBOL_WAIT_SECONDS = 22,              /* WAIT_SECONDS  */
  YYSYMBOL_PING_SERVER = 23,               /* PING_SERVER  */
  YYSYMBOL_SPIN_UP_INSTANCE = 24,          /* SPIN_UP_INSTANCE  */
  YYSYMBOL_KILL_INSTANCE = 25,             /* KILL_INSTANCE  */
  YYSYMBOL_LOG_ALERT = 26,                 /* LOG_ALERT  */
  YYSYMBOL_START = 27,                     /* START  */
  YYSYMBOL_STOP = 28,                      /* STOP  */
  YYSYMBOL_RESTART = 29,                   /* RESTART  */
  YYSYMBOL_ENABLE = 30,                    /* ENABLE  */
  YYSYMBOL_DISABLE = 31,                   /* DISABLE  */
  YYSYMBOL_STATUS = 32,                    /* STATUS  */
  YYSYMBOL_AUTOSTART = 33,                 /* AUTOSTART  */
  YYSYMBOL_AND = 34,                       /* AND  */
  YYSYMBOL_OR = 35,                        /* OR  */
  YYSYMBOL_NOT = 36,                       /* NOT  */
  YYSYMBOL_TRUE_T = 37,                    /* TRUE_T  */
  YYSYMBOL_FALSE_T = 38,                   /* FALSE_T  */
  YYSYMBOL_RUNNING_T = 39,                 /* RUNNING_T  */
  YYSYMBOL_STOPPED_T = 40,                 /* STOPPED_T  */
  YYSYMBOL_ERROR_T = 41,                   /* ERROR_T  */
  YYSYMBOL_EQ = 42,                        /* EQ  */
  YYSYMBOL_NE = 43,                        /* NE  */
  YYSYMBOL_LE = 44,                        /* LE  */
  YYSYMBOL_GE = 45,                        /* GE  */
  YYSYMBOL_ID = 46,                        /* ID  */
  YYSYMBOL_NUMBER = 47,                    /* NUMBER  */
  YYSYMBOL_STRING_CONST = 48,              /* STRING_CONST  */
  YYSYMBOL_49_ = 49,                       /* ';'  */
  YYSYMBOL_50_ = 50,                       /* '='  */
  YYSYMBOL_51_ = 51,                       /* '{'  */
  YYSYMBOL_52_ = 52,                       /* ':'  */
  YYSYMBOL_53_ = 53,                       /* '}'  */
  YYSYMBOL_54_ = 54,                       /* '['  */
  YYSYMBOL_55_ = 55,                       /* ']'  */
  YYSYMBOL_56_ = 56,                       /* ','  */
  YYSYMBOL_57_ = 57,                       /* '('  */
  YYSYMBOL_58_ = 58,                       /* ')'  */
  YYSYMBOL_59_ = 59,                       /* '+'  */
  YYSYMBOL_60_ = 60,                       /* '-'  */
  YYSYMBOL_61_ = 61,                       /* '*'  */
  YYSYMBOL_62_ = 62,                       /* '/'  */
  YYSYMBOL_63_ = 63,                       /* '%'  */
  YYSYMBOL_64_ = 64,                       /* '<'  */
  YYSYMBOL_65_ = 65,                       /* '>'  */
  YYSYMBOL_YYACCEPT = 66,                  /* $accept  */
  YYSYMBOL_program = 67,                   /* program  */
  YYSYMBOL_statements_list = 68,           /* statements_list  */
  YYSYMBOL_statement = 69,                 /* statement  */
  YYSYMBOL_declaration_statement = 70,     /* declaration_statement  */
  YYSYMBOL_identifier_list = 71,           /* identifier_list  */
  YYSYMBOL_assign_statement = 72,          /* assign_statement  */
  YYSYMBOL_assign_statement_nosemi = 73,   /* assign_statement_nosemi  */
  YYSYMBOL_io_statement = 74,              /* io_statement  */
  YYSYMBOL_process_statement = 75,         /* process_statement  */
  YYSYMBOL_wait_statement = 76,            /* wait_statement  */
  YYSYMBOL_if_statement = 77,              /* if_statement  */
  YYSYMBOL_else_branch = 78,               /* else_branch  */
  YYSYMBOL_switch_statement = 79,          /* switch_statement  */
  YYSYMBOL_case_list = 80,                 /* case_list  */
  YYSYMBOL_case_statement = 81,            /* case_statement  */
  YYSYMBOL_default_case = 82,              /* default_case  */
  YYSYMBOL_while_statement = 83,           /* while_statement  */
  YYSYMBOL_for_statement = 84,             /* for_statement  */
  YYSYMBOL_for_init = 85,                  /* for_init  */
  YYSYMBOL_break_statement = 86,           /* break_statement  */
  YYSYMBOL_continue_statement = 87,        /* continue_statement  */
  YYSYMBOL_try_statement = 88,             /* try_statement  */
  YYSYMBOL_condition = 89,                 /* condition  */
  YYSYMBOL_simple_condition = 90,          /* simple_condition  */
  YYSYMBOL_expression = 91,                /* expression  */
  YYSYMBOL_multiplicative_expr = 92,       /* multiplicative_expr  */
  YYSYMBOL_term = 93,                      /* term  */
  YYSYMBOL_builtin_call = 94,              /* builtin_call  */
  YYSYMBOL_type = 95,                      /* type  */
  YYSYMBOL_simple_type = 96,               /* simple_type  */
  YYSYMBOL_constant = 97,                  /* constant  */
  YYSYMBOL_boolean_constant = 98,          /* boolean_constant  */
  YYSYMBOL_state_constant = 99,            /* state_constant  */
  YYSYMBOL_io_reserved_word = 100,         /* io_reserved_word  */
  YYSYMBOL_process_reserved_word = 101,    /* process_reserved_word  */
  YYSYMBOL_builtin_reserved_word = 102,    /* builtin_reserved_word  */
  YYSYMBOL_add_op = 103,                   /* add_op  */
  YYSYMBOL_mul_op = 104,                   /* mul_op  */
  YYSYMBOL_relation = 105,                 /* relation  */
  YYSYMBOL_logical_operator = 106          /* logical_operator  */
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
#define YYFINAL  59
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   448

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  66
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  41
/* YYNRULES -- Number of rules.  */
#define YYNRULES  108
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  232

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   303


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
       2,     2,     2,     2,     2,     2,     2,    63,     2,     2,
      57,    58,    61,    59,    56,    60,     2,    62,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    52,    49,
      64,    50,    65,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    54,     2,    55,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    51,     2,    53,     2,     2,     2,     2,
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
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    90,    90,    95,    96,   101,   102,   103,   104,   105,
     106,   107,   108,   109,   110,   111,   112,   117,   118,   119,
     120,   121,   122,   123,   124,   125,   130,   131,   136,   137,
     142,   143,   148,   153,   158,   163,   168,   169,   174,   179,
     180,   185,   190,   191,   196,   201,   206,   207,   212,   217,
     222,   227,   228,   233,   234,   235,   240,   241,   246,   247,
     252,   253,   254,   255,   256,   257,   258,   259,   264,   269,
     270,   275,   276,   277,   278,   279,   284,   285,   286,   287,
     292,   293,   298,   299,   300,   305,   306,   307,   308,   313,
     314,   315,   316,   317,   322,   323,   328,   329,   334,   335,
     336,   341,   342,   343,   344,   345,   346,   351,   352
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
  "\"end of file\"", "error", "\"invalid token\"", "INT_T", "STRING_T",
  "BOOLEAN_T", "PROCESS_T", "STATE_T", "GROUP_T", "IP_ADDRESS_T",
  "DEPENDS_ON", "IF", "ELSE", "SWITCH", "CASE", "DEFAULT", "WHILE", "FOR",
  "BREAK", "CONTINUE", "TRY", "CATCH", "WAIT_SECONDS", "PING_SERVER",
  "SPIN_UP_INSTANCE", "KILL_INSTANCE", "LOG_ALERT", "START", "STOP",
  "RESTART", "ENABLE", "DISABLE", "STATUS", "AUTOSTART", "AND", "OR",
  "NOT", "TRUE_T", "FALSE_T", "RUNNING_T", "STOPPED_T", "ERROR_T", "EQ",
  "NE", "LE", "GE", "ID", "NUMBER", "STRING_CONST", "';'", "'='", "'{'",
  "':'", "'}'", "'['", "']'", "','", "'('", "')'", "'+'", "'-'", "'*'",
  "'/'", "'%'", "'<'", "'>'", "$accept", "program", "statements_list",
  "statement", "declaration_statement", "identifier_list",
  "assign_statement", "assign_statement_nosemi", "io_statement",
  "process_statement", "wait_statement", "if_statement", "else_branch",
  "switch_statement", "case_list", "case_statement", "default_case",
  "while_statement", "for_statement", "for_init", "break_statement",
  "continue_statement", "try_statement", "condition", "simple_condition",
  "expression", "multiplicative_expr", "term", "builtin_call", "type",
  "simple_type", "constant", "boolean_constant", "state_constant",
  "io_reserved_word", "process_reserved_word", "builtin_reserved_word",
  "add_op", "mul_op", "relation", "logical_operator", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-55)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-42)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     356,   -55,   -55,   -55,   -21,   -55,    12,   -55,   -54,   -14,
     -12,     7,    31,    33,    38,    77,   -55,   -55,   -55,   -55,
     -55,   -55,   -55,   -55,   -55,    15,   115,   356,   -55,   -55,
     -55,   -55,   -55,   -55,   -55,   -55,   -55,   -55,   -55,   -55,
     -55,   113,   110,    87,   123,    -3,   125,   142,   149,    91,
     136,    91,    13,   -55,   -55,   356,   136,   136,   136,   -55,
     -55,   -19,   159,   136,   136,   -55,   198,   162,   184,   185,
     -55,   -55,   186,   -55,   -55,   -55,   -55,   -55,   216,   -55,
     -55,    91,   -23,   -55,    98,   127,   -55,   -55,   -55,   -55,
     215,   136,   170,   -11,   -55,   -55,    91,    68,   202,     8,
      90,   -55,   136,   220,   234,   266,   250,   258,   261,   288,
      91,   136,    -8,    -4,   -55,   -55,   285,    91,   -55,   -55,
     -55,   -55,   -55,   -55,   -55,   -55,   136,   136,   -55,   -55,
     -55,   136,   136,   298,   315,   317,     2,   318,   322,   -55,
     347,    51,   -55,   350,   352,   261,    97,   -55,   155,   103,
      -6,   111,   -55,   -55,   356,   -55,   127,   329,   -55,   361,
     394,   356,   378,   374,   -55,   136,   -55,   -55,   -55,   -43,
     -55,   136,   377,   381,   -55,   136,   -55,   -55,   196,   -55,
      65,   408,   -55,   228,   137,   370,   356,    58,   380,    60,
     -55,   -55,    76,   418,   -55,   -55,   379,   -55,   -55,   382,
     -55,   383,   -55,   136,   136,   384,   260,   -55,   -55,   -55,
     -55,   386,   -55,   356,   356,   -55,   329,   126,   356,   -55,
     356,   387,   356,   388,   292,   324,   390,   136,   -55,   -55,
      -9,   329
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    71,    72,    73,     0,    74,     0,    75,     0,     0,
       0,     0,     0,     0,     0,     0,    85,    86,    87,    88,
      89,    90,    91,    92,    93,     0,     0,     2,     3,     5,
       6,     7,     8,    16,     9,    10,    11,    12,    14,    15,
      13,     0,    69,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    48,    49,     0,     0,     0,     0,     1,
       4,     0,     0,     0,     0,    19,     0,     0,     0,     0,
      94,    95,     0,    80,    81,    82,    83,    84,    60,    62,
      63,     0,     0,    51,     0,    56,    58,    66,    64,    65,
       0,     0,     0,     0,    46,    47,     0,     0,     0,     0,
       0,    17,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   107,   108,     0,     0,   101,   102,
     104,   106,    96,    97,   103,   105,     0,     0,    98,    99,
     100,     0,     0,     0,     0,     0,     0,     0,     0,    28,
       0,     0,    70,     0,     0,     0,     0,    26,     0,     0,
       0,     0,    55,    67,     0,    52,    57,    53,    59,     0,
       0,     0,     0,     0,    34,     0,    18,    32,    33,     0,
      22,     0,     0,     0,    24,     0,    54,    61,     0,    68,
       0,    43,    39,     0,     0,     0,     0,     0,     0,     0,
      21,    27,     0,    37,    76,    77,     0,    78,    79,     0,
      40,     0,    44,     0,     0,     0,     0,    29,    20,    23,
      25,     0,    35,     0,     0,    38,    30,     0,     0,    50,
       0,     0,    42,     0,     0,     0,     0,     0,    45,    36,
      48,    31
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -55,   -55,   -53,   -27,   389,   287,   391,   -55,   -55,   -55,
     -55,   -55,   -55,   -55,   -55,   259,   -55,   -55,   -55,   -55,
     -55,   -55,   -55,   -47,   325,   -49,   319,   313,   -55,   -55,
     -55,   -55,   267,   268,   -55,   -55,   -55,   -55,   -55,   -55,
     -55
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    26,    27,    28,    29,   148,    30,   185,    31,    32,
      33,    34,   212,    35,   181,   182,   201,    36,    37,    96,
      38,    39,    40,    82,    83,    84,    85,    86,    87,    41,
      42,   196,    88,    89,    43,    44,    90,   126,   131,   127,
     117
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      60,    92,    97,    49,    93,   -41,   -41,    98,    99,   100,
     188,   114,   115,   173,   104,   105,     1,     2,     3,     4,
       5,     6,     7,   114,   115,    45,   114,   115,   114,   115,
     101,   102,   113,    46,   112,   116,   114,   115,   118,   119,
     120,   121,   133,    50,   -41,    51,    65,   135,    66,   136,
     152,   162,   176,   141,   153,   122,   123,   139,    47,    25,
     124,   125,   151,   150,    52,    57,    48,   122,   123,    58,
      60,     1,     2,     3,     4,     5,     6,     7,   157,     8,
      53,     9,    54,   159,    10,    11,    12,    13,    14,    55,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
     166,   178,    73,    74,    75,    76,    77,   207,   183,   209,
     122,   123,   194,   195,    25,    59,   187,   122,   123,   122,
     123,   137,   189,    70,    71,   210,   192,    72,    73,    74,
      75,    76,    77,   206,    56,   122,   123,    78,    79,    80,
     118,   119,   120,   121,    63,   140,   170,   171,    81,   122,
     123,    60,   174,   175,   216,   217,    60,   122,   123,    61,
     221,   222,   124,   125,    62,   224,   177,   225,    70,    71,
     122,   123,    67,    73,    74,    75,    76,    77,   231,    60,
      64,   223,    78,    79,    80,   122,   123,   203,   128,   129,
     130,   204,    68,    91,    60,    60,    69,    60,    60,     1,
       2,     3,     4,     5,     6,     7,   103,     8,   106,     9,
     172,   173,    10,    11,    12,    13,    14,   107,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,   134,   122,
     123,     1,     2,     3,     4,     5,     6,     7,   108,     8,
     109,     9,    25,   110,    10,    11,    12,    13,    14,   193,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
     138,   122,   123,     1,     2,     3,     4,     5,     6,     7,
     111,     8,   132,     9,    25,   142,    10,    11,    12,    13,
      14,   202,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,   143,   122,   123,     1,     2,     3,     4,     5,
       6,     7,   145,     8,   146,     9,    25,   147,    10,    11,
      12,    13,    14,   219,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,   144,   122,   123,     1,     2,     3,
       4,     5,     6,     7,   149,     8,   154,     9,    25,   163,
      10,    11,    12,    13,    14,   228,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,   153,   122,   123,     1,
       2,     3,     4,     5,     6,     7,   160,     8,   161,     9,
      25,   164,    10,    11,    12,    13,    14,   229,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,   122,   123,
       1,     2,     3,     4,     5,     6,     7,   165,     8,   167,
       9,   168,    25,    10,    11,   226,    13,    14,   180,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,   179,
     122,   123,   180,   199,   184,   186,   190,   191,   205,   208,
     211,   213,   169,    25,   214,   218,   215,   220,   227,   230,
     200,    94,   155,    95,   158,   156,     0,   197,   198
};

static const yytype_int16 yycheck[] =
{
      27,    50,    55,    57,    51,    14,    15,    56,    57,    58,
      53,    34,    35,    56,    63,    64,     3,     4,     5,     6,
       7,     8,     9,    34,    35,    46,    34,    35,    34,    35,
      49,    50,    81,    54,    81,    58,    34,    35,    42,    43,
      44,    45,    91,    57,    53,    57,    49,    58,    51,    96,
      58,    49,    58,   102,    58,    59,    60,    49,    46,    46,
      64,    65,   111,   110,    57,    50,    54,    59,    60,    54,
      97,     3,     4,     5,     6,     7,     8,     9,   127,    11,
      49,    13,    49,   132,    16,    17,    18,    19,    20,    51,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      49,   154,    37,    38,    39,    40,    41,    49,   161,    49,
      59,    60,    47,    48,    46,     0,   165,    59,    60,    59,
      60,    53,   171,    32,    33,    49,   175,    36,    37,    38,
      39,    40,    41,   186,    57,    59,    60,    46,    47,    48,
      42,    43,    44,    45,    57,    55,    49,    50,    57,    59,
      60,   178,    49,    50,   203,   204,   183,    59,    60,    46,
     213,   214,    64,    65,    54,   218,    55,   220,    32,    33,
      59,    60,    47,    37,    38,    39,    40,    41,   227,   206,
      57,    55,    46,    47,    48,    59,    60,    50,    61,    62,
      63,    54,    50,    57,   221,   222,    47,   224,   225,     3,
       4,     5,     6,     7,     8,     9,    47,    11,    10,    13,
      55,    56,    16,    17,    18,    19,    20,    55,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    58,    59,
      60,     3,     4,     5,     6,     7,     8,     9,    54,    11,
      55,    13,    46,    57,    16,    17,    18,    19,    20,    53,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      58,    59,    60,     3,     4,     5,     6,     7,     8,     9,
      54,    11,    57,    13,    46,    55,    16,    17,    18,    19,
      20,    53,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    58,    59,    60,     3,     4,     5,     6,     7,
       8,     9,    52,    11,    46,    13,    46,    46,    16,    17,
      18,    19,    20,    53,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    58,    59,    60,     3,     4,     5,
       6,     7,     8,     9,    46,    11,    51,    13,    46,    21,
      16,    17,    18,    19,    20,    53,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    58,    59,    60,     3,
       4,     5,     6,     7,     8,     9,    51,    11,    51,    13,
      46,    49,    16,    17,    18,    19,    20,    53,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    59,    60,
       3,     4,     5,     6,     7,     8,     9,    50,    11,    49,
      13,    49,    46,    16,    17,    18,    19,    20,    14,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    58,
      59,    60,    14,    15,    46,    51,    49,    46,    58,    49,
      12,    52,   145,    46,    52,    51,    53,    51,    50,    49,
     181,    52,   117,    52,   131,   126,    -1,   180,   180
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,     5,     6,     7,     8,     9,    11,    13,
      16,    17,    18,    19,    20,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    46,    67,    68,    69,    70,
      72,    74,    75,    76,    77,    79,    83,    84,    86,    87,
      88,    95,    96,   100,   101,    46,    54,    46,    54,    57,
      57,    57,    57,    49,    49,    51,    57,    50,    54,     0,
      69,    46,    54,    57,    57,    49,    51,    47,    50,    47,
      32,    33,    36,    37,    38,    39,    40,    41,    46,    47,
      48,    57,    89,    90,    91,    92,    93,    94,    98,    99,
     102,    57,    91,    89,    70,    72,    85,    68,    91,    91,
      91,    49,    50,    47,    91,    91,    10,    55,    54,    55,
      57,    54,    89,    91,    34,    35,    58,   106,    42,    43,
      44,    45,    59,    60,    64,    65,   103,   105,    61,    62,
      63,   104,    57,    91,    58,    58,    89,    53,    58,    49,
      55,    91,    55,    58,    58,    52,    46,    46,    71,    46,
      89,    91,    58,    58,    51,    90,    92,    91,    93,    91,
      51,    51,    49,    21,    49,    50,    49,    49,    49,    71,
      49,    50,    55,    56,    49,    50,    58,    55,    68,    58,
      14,    80,    81,    68,    46,    73,    51,    91,    53,    91,
      49,    46,    91,    53,    47,    48,    97,    98,    99,    15,
      81,    82,    53,    50,    54,    58,    68,    49,    49,    49,
      49,    12,    78,    52,    52,    53,    91,    91,    51,    53,
      51,    68,    68,    55,    68,    68,    18,    50,    53,    53,
      49,    91
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    66,    67,    68,    68,    69,    69,    69,    69,    69,
      69,    69,    69,    69,    69,    69,    69,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    71,    71,    72,    72,
      73,    73,    74,    75,    76,    77,    78,    78,    79,    80,
      80,    81,    82,    82,    83,    84,    85,    85,    86,    87,
      88,    89,    89,    90,    90,    90,    91,    91,    92,    92,
      93,    93,    93,    93,    93,    93,    93,    93,    94,    95,
      95,    96,    96,    96,    96,    96,    97,    97,    97,    97,
      98,    98,    99,    99,    99,   100,   100,   100,   100,   101,
     101,   101,   101,   101,   102,   102,   103,   103,   104,   104,
     104,   105,   105,   105,   105,   105,   105,   106,   106
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     5,     3,
       8,     7,     6,     8,     6,     8,     1,     3,     4,     7,
       3,     6,     5,     5,     5,     8,     4,     0,     8,     1,
       2,     6,     3,     0,     7,    10,     1,     1,     2,     2,
       8,     1,     3,     3,     4,     3,     1,     3,     1,     3,
       1,     4,     1,     1,     1,     1,     1,     3,     4,     1,
       4,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1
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
  case 2: /* program: statements_list  */
#line 90 "parser.y"
                                                                 { emit(1); }
#line 1419 "parser.tab.c"
    break;

  case 3: /* statements_list: statement  */
#line 95 "parser.y"
                                                                 { emit(2); }
#line 1425 "parser.tab.c"
    break;

  case 4: /* statements_list: statements_list statement  */
#line 96 "parser.y"
                                                                 { emit(3); }
#line 1431 "parser.tab.c"
    break;

  case 5: /* statement: declaration_statement  */
#line 101 "parser.y"
                                                                 { emit(4); }
#line 1437 "parser.tab.c"
    break;

  case 6: /* statement: assign_statement  */
#line 102 "parser.y"
                                                                 { emit(5); }
#line 1443 "parser.tab.c"
    break;

  case 7: /* statement: io_statement  */
#line 103 "parser.y"
                                                                 { emit(6); }
#line 1449 "parser.tab.c"
    break;

  case 8: /* statement: process_statement  */
#line 104 "parser.y"
                                                                 { emit(7); }
#line 1455 "parser.tab.c"
    break;

  case 9: /* statement: if_statement  */
#line 105 "parser.y"
                                                                 { emit(8); }
#line 1461 "parser.tab.c"
    break;

  case 10: /* statement: switch_statement  */
#line 106 "parser.y"
                                                                 { emit(9); }
#line 1467 "parser.tab.c"
    break;

  case 11: /* statement: while_statement  */
#line 107 "parser.y"
                                                                 { emit(10); }
#line 1473 "parser.tab.c"
    break;

  case 12: /* statement: for_statement  */
#line 108 "parser.y"
                                                                 { emit(11); }
#line 1479 "parser.tab.c"
    break;

  case 13: /* statement: try_statement  */
#line 109 "parser.y"
                                                                 { emit(12); }
#line 1485 "parser.tab.c"
    break;

  case 14: /* statement: break_statement  */
#line 110 "parser.y"
                                                                 { emit(13); }
#line 1491 "parser.tab.c"
    break;

  case 15: /* statement: continue_statement  */
#line 111 "parser.y"
                                                                 { emit(14); }
#line 1497 "parser.tab.c"
    break;

  case 16: /* statement: wait_statement  */
#line 112 "parser.y"
                                                                 { emit(15); }
#line 1503 "parser.tab.c"
    break;

  case 17: /* declaration_statement: type ID ';'  */
#line 117 "parser.y"
                                                                 { emit(16); }
#line 1509 "parser.tab.c"
    break;

  case 18: /* declaration_statement: type ID '=' expression ';'  */
#line 118 "parser.y"
                                                                 { emit(17); }
#line 1515 "parser.tab.c"
    break;

  case 19: /* declaration_statement: PROCESS_T ID ';'  */
#line 119 "parser.y"
                                                                 { emit(18); }
#line 1521 "parser.tab.c"
    break;

  case 20: /* declaration_statement: PROCESS_T ID '{' DEPENDS_ON ':' identifier_list '}' ';'  */
#line 120 "parser.y"
                                                                 { emit(19); }
#line 1527 "parser.tab.c"
    break;

  case 21: /* declaration_statement: GROUP_T ID '=' '[' identifier_list ']' ';'  */
#line 121 "parser.y"
                                                                 { emit(20); }
#line 1533 "parser.tab.c"
    break;

  case 22: /* declaration_statement: PROCESS_T '[' NUMBER ']' ID ';'  */
#line 122 "parser.y"
                                                                 { emit(21); }
#line 1539 "parser.tab.c"
    break;

  case 23: /* declaration_statement: PROCESS_T '[' NUMBER ']' ID '=' expression ';'  */
#line 123 "parser.y"
                                                                 { emit(22); }
#line 1545 "parser.tab.c"
    break;

  case 24: /* declaration_statement: GROUP_T '[' NUMBER ']' ID ';'  */
#line 124 "parser.y"
                                                                 { emit(23); }
#line 1551 "parser.tab.c"
    break;

  case 25: /* declaration_statement: GROUP_T '[' NUMBER ']' ID '=' expression ';'  */
#line 125 "parser.y"
                                                                 { emit(24); }
#line 1557 "parser.tab.c"
    break;

  case 26: /* identifier_list: ID  */
#line 130 "parser.y"
                                                                 { emit(25); }
#line 1563 "parser.tab.c"
    break;

  case 27: /* identifier_list: identifier_list ',' ID  */
#line 131 "parser.y"
                                                                 { emit(26); }
#line 1569 "parser.tab.c"
    break;

  case 28: /* assign_statement: ID '=' expression ';'  */
#line 136 "parser.y"
                                                                 { emit(27); }
#line 1575 "parser.tab.c"
    break;

  case 29: /* assign_statement: ID '[' expression ']' '=' expression ';'  */
#line 137 "parser.y"
                                                                 { emit(28); }
#line 1581 "parser.tab.c"
    break;

  case 30: /* assign_statement_nosemi: ID '=' expression  */
#line 142 "parser.y"
                                                                 { emit(29); }
#line 1587 "parser.tab.c"
    break;

  case 31: /* assign_statement_nosemi: ID '[' expression ']' '=' expression  */
#line 143 "parser.y"
                                                                 { emit(30); }
#line 1593 "parser.tab.c"
    break;

  case 32: /* io_statement: io_reserved_word '(' expression ')' ';'  */
#line 148 "parser.y"
                                                                 { emit(31); }
#line 1599 "parser.tab.c"
    break;

  case 33: /* process_statement: process_reserved_word '(' expression ')' ';'  */
#line 153 "parser.y"
                                                                 { emit(32); }
#line 1605 "parser.tab.c"
    break;

  case 34: /* wait_statement: WAIT_SECONDS '(' expression ')' ';'  */
#line 158 "parser.y"
                                                                 { emit(33); }
#line 1611 "parser.tab.c"
    break;

  case 35: /* if_statement: IF '(' condition ')' '{' statements_list '}' else_branch  */
#line 163 "parser.y"
                                                                 { emit(34); }
#line 1617 "parser.tab.c"
    break;

  case 36: /* else_branch: ELSE '{' statements_list '}'  */
#line 168 "parser.y"
                                                                 { emit(35); }
#line 1623 "parser.tab.c"
    break;

  case 37: /* else_branch: %empty  */
#line 169 "parser.y"
                                                                 { emit(36); }
#line 1629 "parser.tab.c"
    break;

  case 38: /* switch_statement: SWITCH '(' expression ')' '{' case_list default_case '}'  */
#line 174 "parser.y"
                                                                 { emit(37); }
#line 1635 "parser.tab.c"
    break;

  case 39: /* case_list: case_statement  */
#line 179 "parser.y"
                                                                 { emit(38); }
#line 1641 "parser.tab.c"
    break;

  case 40: /* case_list: case_list case_statement  */
#line 180 "parser.y"
                                                                 { emit(39); }
#line 1647 "parser.tab.c"
    break;

  case 41: /* case_statement: CASE constant ':' statements_list BREAK ';'  */
#line 185 "parser.y"
                                                                 { emit(40); }
#line 1653 "parser.tab.c"
    break;

  case 42: /* default_case: DEFAULT ':' statements_list  */
#line 190 "parser.y"
                                                                 { emit(41); }
#line 1659 "parser.tab.c"
    break;

  case 43: /* default_case: %empty  */
#line 191 "parser.y"
                                                                 { emit(42); }
#line 1665 "parser.tab.c"
    break;

  case 44: /* while_statement: WHILE '(' condition ')' '{' statements_list '}'  */
#line 196 "parser.y"
                                                                 { emit(43); }
#line 1671 "parser.tab.c"
    break;

  case 45: /* for_statement: FOR '(' for_init condition ';' assign_statement_nosemi ')' '{' statements_list '}'  */
#line 201 "parser.y"
                                                                                         { emit(44); }
#line 1677 "parser.tab.c"
    break;

  case 46: /* for_init: declaration_statement  */
#line 206 "parser.y"
                                                                 { emit(45); }
#line 1683 "parser.tab.c"
    break;

  case 47: /* for_init: assign_statement  */
#line 207 "parser.y"
                                                                 { emit(46); }
#line 1689 "parser.tab.c"
    break;

  case 48: /* break_statement: BREAK ';'  */
#line 212 "parser.y"
                                                                 { emit(47); }
#line 1695 "parser.tab.c"
    break;

  case 49: /* continue_statement: CONTINUE ';'  */
#line 217 "parser.y"
                                                                 { emit(48); }
#line 1701 "parser.tab.c"
    break;

  case 50: /* try_statement: TRY '{' statements_list '}' CATCH '{' statements_list '}'  */
#line 222 "parser.y"
                                                                 { emit(49); }
#line 1707 "parser.tab.c"
    break;

  case 51: /* condition: simple_condition  */
#line 227 "parser.y"
                                                                 { emit(50); }
#line 1713 "parser.tab.c"
    break;

  case 52: /* condition: condition logical_operator simple_condition  */
#line 228 "parser.y"
                                                                 { emit(51); }
#line 1719 "parser.tab.c"
    break;

  case 53: /* simple_condition: expression relation expression  */
#line 233 "parser.y"
                                                                 { emit(52); }
#line 1725 "parser.tab.c"
    break;

  case 54: /* simple_condition: NOT '(' condition ')'  */
#line 234 "parser.y"
                                                                 { emit(53); }
#line 1731 "parser.tab.c"
    break;

  case 55: /* simple_condition: '(' condition ')'  */
#line 235 "parser.y"
                                                                 { emit(54); }
#line 1737 "parser.tab.c"
    break;

  case 56: /* expression: multiplicative_expr  */
#line 240 "parser.y"
                                                                 { emit(55); }
#line 1743 "parser.tab.c"
    break;

  case 57: /* expression: expression add_op multiplicative_expr  */
#line 241 "parser.y"
                                                                 { emit(56); }
#line 1749 "parser.tab.c"
    break;

  case 58: /* multiplicative_expr: term  */
#line 246 "parser.y"
                                                                 { emit(57); }
#line 1755 "parser.tab.c"
    break;

  case 59: /* multiplicative_expr: multiplicative_expr mul_op term  */
#line 247 "parser.y"
                                                                 { emit(58); }
#line 1761 "parser.tab.c"
    break;

  case 60: /* term: ID  */
#line 252 "parser.y"
                                                                 { emit(59); }
#line 1767 "parser.tab.c"
    break;

  case 61: /* term: ID '[' expression ']'  */
#line 253 "parser.y"
                                                                 { emit(60); }
#line 1773 "parser.tab.c"
    break;

  case 62: /* term: NUMBER  */
#line 254 "parser.y"
                                                                 { emit(61); }
#line 1779 "parser.tab.c"
    break;

  case 63: /* term: STRING_CONST  */
#line 255 "parser.y"
                                                                 { emit(62); }
#line 1785 "parser.tab.c"
    break;

  case 64: /* term: boolean_constant  */
#line 256 "parser.y"
                                                                 { emit(63); }
#line 1791 "parser.tab.c"
    break;

  case 65: /* term: state_constant  */
#line 257 "parser.y"
                                                                 { emit(64); }
#line 1797 "parser.tab.c"
    break;

  case 66: /* term: builtin_call  */
#line 258 "parser.y"
                                                                 { emit(65); }
#line 1803 "parser.tab.c"
    break;

  case 67: /* term: '(' expression ')'  */
#line 259 "parser.y"
                                                                 { emit(66); }
#line 1809 "parser.tab.c"
    break;

  case 68: /* builtin_call: builtin_reserved_word '(' expression ')'  */
#line 264 "parser.y"
                                                                 { emit(67); }
#line 1815 "parser.tab.c"
    break;

  case 69: /* type: simple_type  */
#line 269 "parser.y"
                                                                 { emit(68); }
#line 1821 "parser.tab.c"
    break;

  case 70: /* type: simple_type '[' NUMBER ']'  */
#line 270 "parser.y"
                                                                 { emit(69); }
#line 1827 "parser.tab.c"
    break;

  case 71: /* simple_type: INT_T  */
#line 275 "parser.y"
                                                                 { emit(70); }
#line 1833 "parser.tab.c"
    break;

  case 72: /* simple_type: STRING_T  */
#line 276 "parser.y"
                                                                 { emit(71); }
#line 1839 "parser.tab.c"
    break;

  case 73: /* simple_type: BOOLEAN_T  */
#line 277 "parser.y"
                                                                 { emit(72); }
#line 1845 "parser.tab.c"
    break;

  case 74: /* simple_type: STATE_T  */
#line 278 "parser.y"
                                                                 { emit(73); }
#line 1851 "parser.tab.c"
    break;

  case 75: /* simple_type: IP_ADDRESS_T  */
#line 279 "parser.y"
                                                                 { emit(74); }
#line 1857 "parser.tab.c"
    break;

  case 76: /* constant: NUMBER  */
#line 284 "parser.y"
                                                                 { emit(75); }
#line 1863 "parser.tab.c"
    break;

  case 77: /* constant: STRING_CONST  */
#line 285 "parser.y"
                                                                 { emit(76); }
#line 1869 "parser.tab.c"
    break;

  case 78: /* constant: boolean_constant  */
#line 286 "parser.y"
                                                                 { emit(77); }
#line 1875 "parser.tab.c"
    break;

  case 79: /* constant: state_constant  */
#line 287 "parser.y"
                                                                 { emit(78); }
#line 1881 "parser.tab.c"
    break;

  case 80: /* boolean_constant: TRUE_T  */
#line 292 "parser.y"
                                                                 { emit(79); }
#line 1887 "parser.tab.c"
    break;

  case 81: /* boolean_constant: FALSE_T  */
#line 293 "parser.y"
                                                                 { emit(80); }
#line 1893 "parser.tab.c"
    break;

  case 82: /* state_constant: RUNNING_T  */
#line 298 "parser.y"
                                                                 { emit(81); }
#line 1899 "parser.tab.c"
    break;

  case 83: /* state_constant: STOPPED_T  */
#line 299 "parser.y"
                                                                 { emit(82); }
#line 1905 "parser.tab.c"
    break;

  case 84: /* state_constant: ERROR_T  */
#line 300 "parser.y"
                                                                 { emit(83); }
#line 1911 "parser.tab.c"
    break;

  case 85: /* io_reserved_word: PING_SERVER  */
#line 305 "parser.y"
                                                                 { emit(84); }
#line 1917 "parser.tab.c"
    break;

  case 86: /* io_reserved_word: SPIN_UP_INSTANCE  */
#line 306 "parser.y"
                                                                 { emit(85); }
#line 1923 "parser.tab.c"
    break;

  case 87: /* io_reserved_word: KILL_INSTANCE  */
#line 307 "parser.y"
                                                                 { emit(86); }
#line 1929 "parser.tab.c"
    break;

  case 88: /* io_reserved_word: LOG_ALERT  */
#line 308 "parser.y"
                                                                 { emit(87); }
#line 1935 "parser.tab.c"
    break;

  case 89: /* process_reserved_word: START  */
#line 313 "parser.y"
                                                                 { emit(88); }
#line 1941 "parser.tab.c"
    break;

  case 90: /* process_reserved_word: STOP  */
#line 314 "parser.y"
                                                                 { emit(89); }
#line 1947 "parser.tab.c"
    break;

  case 91: /* process_reserved_word: RESTART  */
#line 315 "parser.y"
                                                                 { emit(90); }
#line 1953 "parser.tab.c"
    break;

  case 92: /* process_reserved_word: ENABLE  */
#line 316 "parser.y"
                                                                 { emit(91); }
#line 1959 "parser.tab.c"
    break;

  case 93: /* process_reserved_word: DISABLE  */
#line 317 "parser.y"
                                                                 { emit(92); }
#line 1965 "parser.tab.c"
    break;

  case 94: /* builtin_reserved_word: STATUS  */
#line 322 "parser.y"
                                                                 { emit(93); }
#line 1971 "parser.tab.c"
    break;

  case 95: /* builtin_reserved_word: AUTOSTART  */
#line 323 "parser.y"
                                                                 { emit(94); }
#line 1977 "parser.tab.c"
    break;

  case 96: /* add_op: '+'  */
#line 328 "parser.y"
                                                                 { emit(95); }
#line 1983 "parser.tab.c"
    break;

  case 97: /* add_op: '-'  */
#line 329 "parser.y"
                                                                 { emit(96); }
#line 1989 "parser.tab.c"
    break;

  case 98: /* mul_op: '*'  */
#line 334 "parser.y"
                                                                 { emit(97); }
#line 1995 "parser.tab.c"
    break;

  case 99: /* mul_op: '/'  */
#line 335 "parser.y"
                                                                 { emit(98); }
#line 2001 "parser.tab.c"
    break;

  case 100: /* mul_op: '%'  */
#line 336 "parser.y"
                                                                 { emit(99); }
#line 2007 "parser.tab.c"
    break;

  case 101: /* relation: EQ  */
#line 341 "parser.y"
                                                                 { emit(100); }
#line 2013 "parser.tab.c"
    break;

  case 102: /* relation: NE  */
#line 342 "parser.y"
                                                                 { emit(101); }
#line 2019 "parser.tab.c"
    break;

  case 103: /* relation: '<'  */
#line 343 "parser.y"
                                                                 { emit(102); }
#line 2025 "parser.tab.c"
    break;

  case 104: /* relation: LE  */
#line 344 "parser.y"
                                                                 { emit(103); }
#line 2031 "parser.tab.c"
    break;

  case 105: /* relation: '>'  */
#line 345 "parser.y"
                                                                 { emit(104); }
#line 2037 "parser.tab.c"
    break;

  case 106: /* relation: GE  */
#line 346 "parser.y"
                                                                 { emit(105); }
#line 2043 "parser.tab.c"
    break;

  case 107: /* logical_operator: AND  */
#line 351 "parser.y"
                                                                 { emit(106); }
#line 2049 "parser.tab.c"
    break;

  case 108: /* logical_operator: OR  */
#line 352 "parser.y"
                                                                 { emit(107); }
#line 2055 "parser.tab.c"
    break;


#line 2059 "parser.tab.c"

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

#line 355 "parser.y"


void yyerror(const char *s)
{
    fprintf(stderr, "Parse error at line %d: %s\n", line_num, s);
}

/* ------------------------------------------------------------------ */
/*  PIF File Lexer: reads tokens line-by-line from a PIF table        */
/* ------------------------------------------------------------------ */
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

/* ------------------------------------------------------------------ */
/*  Main Entry Point                                                  */
/* ------------------------------------------------------------------ */
int main(int argc, char **argv)
{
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
        if (!quiet_mode) printf("Parsing source program: '%s' (Lex + Yacc) ...\n", input_file);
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
