%{
#include <stdio.h>
#include <string.h>

#define yylex yylex_dispatch
int yylex_dispatch(void);
extern int pif_mode;
extern int lexical_errors;
int pif_open(const char *pif_path, const char *st_path);
void pif_close(void);

static int syntax_errors;
static int production_number;

static void trace(const char *production)
{
    printf("%d. %s\n", ++production_number, production);
}

void yyerror(const char *message)
{
    fprintf(stderr, "Syntax error: %s\n", message);
    ++syntax_errors;
}
%}

%token ID NUMBER STRING
%token PLUS MINUS TIMES DIVIDE
%token EQUALS EQ NE LT LE GT GE
%token LPAREN RPAREN LBRACKET RBRACKET LBRACE RBRACE COMMA DOT
%token IMAGE ARRAY PIXEL LOAD SAVE IF ELSE FOR IN FUNCTION RETURN VOID SIZE
%token AND OR

%start program

%%

empty
    : /* empty */
    ;

program
    : statements
      { trace("program -> statements"); }
    ;

statements
    : statement statements
      { trace("statements -> statement statements"); }
    | empty
      { trace("statements -> epsilon"); }
    ;

statement
    : init
      { trace("statement -> init"); }
    | load
      { trace("statement -> load"); }
    | assign
      { trace("statement -> assign"); }
    | save
      { trace("statement -> save"); }
    | if_stmt
      { trace("statement -> if"); }
    | for_stmt
      { trace("statement -> for"); }
    | function
      { trace("statement -> function"); }
    ;

init
    : IMAGE ID LBRACKET index COMMA index RBRACKET
      { trace("init -> image ID [ index , index ]"); }
    | ARRAY ID LBRACKET index RBRACKET
      { trace("init -> array ID [ index ]"); }
    | PIXEL ID LBRACKET index COMMA index COMMA index pixel_init_tail
      { trace("init -> pixel ID [ index , index , index pixel_init_tail"); }
    ;

pixel_init_tail
    : RBRACKET
      { trace("pixel_init_tail -> ]"); }
    | COMMA index RBRACKET
      { trace("pixel_init_tail -> , index ]"); }
    ;

load
    : LOAD LPAREN ID COMMA STRING RPAREN
      { trace("load -> load ( ID , string )"); }
    ;

save
    : SAVE LPAREN ID COMMA STRING RPAREN
      { trace("save -> save ( ID , string )"); }
    ;

assign
    : ID assign_tail
      { trace("assign -> ID assign_tail"); }
    ;

assign_tail
    : EQUALS expression
      { trace("assign_tail -> = expression"); }
    | LBRACKET index RBRACKET assign_index_tail
      { trace("assign_tail -> [ index ] assign_index_tail"); }
    ;

assign_index_tail
    : EQUALS expression
      { trace("assign_index_tail -> = expression"); }
    | LBRACKET index RBRACKET EQUALS expression
      { trace("assign_index_tail -> [ index ] = expression"); }
    ;

if_stmt
    : IF logical_expression LBRACE statements RBRACE else_opt
      { trace("if -> if logical_expression { statements } else_opt"); }
    ;

else_opt
    : ELSE LBRACE statements RBRACE
      { trace("else_opt -> else { statements }"); }
    | empty
      { trace("else_opt -> epsilon"); }
    ;

for_stmt
    : FOR ID IN index LBRACE statements RBRACE
      { trace("for -> for ID in index { statements }"); }
    ;

expression
    : logical_expression
      { trace("expression -> logical_expression"); }
    ;

logical_expression
    : logical_expression_base logical_expression_tail
      { trace("logical_expression -> logical_expression_base logical_expression_tail"); }
    ;

logical_expression_base
    : comparison_expression
      { trace("logical_expression_base -> comparison_expression"); }
    ;

logical_expression_tail
    : logical_op logical_expression_base logical_expression_tail
      { trace("logical_expression_tail -> logical_op logical_expression_base logical_expression_tail"); }
    | empty
      { trace("logical_expression_tail -> epsilon"); }
    ;

logical_op
    : AND
      { trace("logical_op -> and"); }
    | OR
      { trace("logical_op -> or"); }
    ;

comparison_expression
    : arithmetic_expression comparison_tail
      { trace("comparison_expression -> arithmetic_expression comparison_tail"); }
    ;

comparison_tail
    : comp_op arithmetic_expression
      { trace("comparison_tail -> comp_op arithmetic_expression"); }
    | empty
      { trace("comparison_tail -> epsilon"); }
    ;

comp_op
    : EQ
      { trace("comp_op -> =="); }
    | NE
      { trace("comp_op -> !="); }
    | LT
      { trace("comp_op -> <"); }
    | LE
      { trace("comp_op -> <="); }
    | GT
      { trace("comp_op -> >"); }
    | GE
      { trace("comp_op -> >="); }
    ;

arithmetic_expression
    : term arithmetic_expression_tail
      { trace("arithmetic_expression -> term arithmetic_expression_tail"); }
    ;

arithmetic_expression_tail
    : additive_operator term arithmetic_expression_tail
      { trace("arithmetic_expression_tail -> additive_operator term arithmetic_expression_tail"); }
    | empty
      { trace("arithmetic_expression_tail -> epsilon"); }
    ;

additive_operator
    : PLUS
      { trace("additive_operator -> +"); }
    | MINUS
      { trace("additive_operator -> -"); }
    ;

term
    : factor term_tail
      { trace("term -> factor term_tail"); }
    ;

term_tail
    : multiplicative_operator factor term_tail
      { trace("term_tail -> multiplicative_operator factor term_tail"); }
    | empty
      { trace("term_tail -> epsilon"); }
    ;

multiplicative_operator
    : TIMES
      { trace("multiplicative_operator -> *"); }
    | DIVIDE
      { trace("multiplicative_operator -> /"); }
    ;

factor
    : ID factor_id_tail
      { trace("factor -> ID factor_id_tail"); }
    | NUMBER
      { trace("factor -> number"); }
    | LPAREN arithmetic_expression RPAREN
      { trace("factor -> ( arithmetic_expression )"); }
    ;

factor_id_tail
    : function_call_tail
      { trace("factor_id_tail -> function_call_tail"); }
    | LBRACKET index RBRACKET second_index_opt
      { trace("factor_id_tail -> [ index ] second_index_opt"); }
    | empty
      { trace("factor_id_tail -> epsilon"); }
    ;

function_call_tail
    : LPAREN arguments_opt RPAREN
      { trace("function_call_tail -> ( arguments_opt )"); }
    ;

second_index_opt
    : LBRACKET index RBRACKET
      { trace("second_index_opt -> [ index ]"); }
    | empty
      { trace("second_index_opt -> epsilon"); }
    ;

index
    : ID index_id_tail
      { trace("index -> ID index_id_tail"); }
    | NUMBER term_tail arithmetic_expression_tail
      { trace("index -> number term_tail arithmetic_expression_tail"); }
    | LPAREN arithmetic_expression RPAREN term_tail arithmetic_expression_tail
      { trace("index -> ( arithmetic_expression ) term_tail arithmetic_expression_tail"); }
    ;

index_id_tail
    : DOT SIZE
      { trace("index_id_tail -> . size"); }
    | factor_id_tail term_tail arithmetic_expression_tail
      { trace("index_id_tail -> factor_id_tail term_tail arithmetic_expression_tail"); }
    ;

arguments_opt
    : arguments
      { trace("arguments_opt -> arguments"); }
    | empty
      { trace("arguments_opt -> epsilon"); }
    ;

arguments
    : expression arguments_tail
      { trace("arguments -> expression arguments_tail"); }
    ;

arguments_tail
    : COMMA expression arguments_tail
      { trace("arguments_tail -> , expression arguments_tail"); }
    | empty
      { trace("arguments_tail -> epsilon"); }
    ;

function
    : FUNCTION ID LPAREN parameter_opt RPAREN LBRACE statements return_opt RBRACE
      { trace("function -> function ID ( parameter_opt ) { statements return_opt }"); }
    ;

return_opt
    : return_stmt
      { trace("return_opt -> return"); }
    | empty
      { trace("return_opt -> epsilon"); }
    ;

return_stmt
    : RETURN return_value
      { trace("return -> return return_value"); }
    ;

return_value
    : expression
      { trace("return_value -> expression"); }
    | VOID
      { trace("return_value -> void"); }
    ;

parameter_opt
    : parameters
      { trace("parameter_opt -> parameters"); }
    | empty
      { trace("parameter_opt -> epsilon"); }
    ;

parameters
    : ID parameter_tail
      { trace("parameters -> ID parameter_tail"); }
    ;

parameter_tail
    : COMMA ID parameter_tail
      { trace("parameter_tail -> , ID parameter_tail"); }
    | empty
      { trace("parameter_tail -> epsilon"); }
    ;

%%

int main(int argc, char **argv)
{
    int parse_result;

    if (argc != 4 || strcmp(argv[1], "--pif") != 0) {
        fprintf(stderr, "Usage: %s --pif PIF.csv ST.csv\n", argv[0]);
        return 2;
    }

    pif_mode = 1;
    if (pif_open(argv[2], argv[3]) != 0) {
        return 1;
    }

    printf("=== Production trace from PIF.csv ===\n");
    parse_result = yyparse();
    pif_close();

    if (parse_result != 0 || syntax_errors != 0 || lexical_errors != 0) {
        fprintf(stderr, "Parsing failed (%d syntax error(s), %d lexical error(s)).\n",
                syntax_errors, lexical_errors);
        return 1;
    }

    printf("Parsing completed successfully.\n");
    return 0;
}
