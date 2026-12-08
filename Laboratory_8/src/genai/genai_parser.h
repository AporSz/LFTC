/*
 * Laboratory 8 - GenAI-Translated C Parser Header
 * Language: Cloud Infrastructure DSL
 *
 * Drop-in replacement for Bison-generated parser.tab.h.
 * Exposes identical token identifiers, YYSTYPE, yylval, and yyparse()
 * so the shared Flex scanner (scanner.lxi) compiles cleanly against
 * either the Bison parser or the GenAI-translated C parser.
 */
#ifndef GENAI_PARSER_H
#define GENAI_PARSER_H

#ifndef YYTOKENTYPE
#define YYTOKENTYPE
enum yytokentype {
    YYEMPTY          = -2,
    YYEOF            = 0,
    YYerror          = 256,
    YYUNDEF          = 257,
    INT_T            = 258,
    STRING_T         = 259,
    BOOLEAN_T        = 260,
    PROCESS_T        = 261,
    STATE_T          = 262,
    GROUP_T          = 263,
    IP_ADDRESS_T     = 264,
    DEPENDS_ON       = 265,
    IF               = 266,
    ELSE             = 267,
    SWITCH           = 268,
    CASE             = 269,
    DEFAULT          = 270,
    WHILE            = 271,
    FOR              = 272,
    BREAK            = 273,
    CONTINUE         = 274,
    TRY              = 275,
    CATCH            = 276,
    WAIT_SECONDS     = 277,
    PING_SERVER      = 278,
    SPIN_UP_INSTANCE = 279,
    KILL_INSTANCE    = 280,
    LOG_ALERT        = 281,
    START            = 282,
    STOP             = 283,
    RESTART          = 284,
    ENABLE           = 285,
    DISABLE          = 286,
    STATUS           = 287,
    AUTOSTART        = 288,
    AND              = 289,
    OR               = 290,
    NOT              = 291,
    TRUE_T           = 292,
    FALSE_T          = 293,
    RUNNING_T        = 294,
    STOPPED_T        = 295,
    ERROR_T          = 296,
    EQ               = 297,
    NE               = 298,
    LE               = 299,
    GE               = 300,
    ID               = 301,
    NUMBER           = 302,
    STRING_CONST     = 303
};
typedef enum yytokentype yytoken_kind_t;
#endif

#if !defined(YYSTYPE) && !defined(YYSTYPE_IS_DECLARED)
typedef int YYSTYPE;
#define YYSTYPE_IS_TRIVIAL 1
#define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;

int yyparse(void);

#endif /* GENAI_PARSER_H */
