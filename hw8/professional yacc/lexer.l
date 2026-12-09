%option noyywrap yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *pif_file;
static FILE *st_file;
static char **symbol_table;
static size_t symbol_count;
static size_t symbol_capacity;
static size_t token_position;
static int lexical_errors;

static void write_csv_field(FILE *file, const char *value)
{
    const char *character;

    fputc('"', file);
    for (character = value; *character != '\0'; ++character) {
        if (*character == '"') {
            fputc('"', file);
        }
        fputc(*character, file);
    }
    fputc('"', file);
}

static long find_or_add_symbol(const char *lexeme)
{
    size_t i;
    char **new_table;
    size_t new_capacity;

    for (i = 0; i < symbol_count; ++i) {
        if (strcmp(symbol_table[i], lexeme) == 0) {
            return (long)i;
        }
    }

    if (symbol_count == symbol_capacity) {
        new_capacity = symbol_capacity == 0 ? 16 : symbol_capacity * 2;
        new_table = realloc(symbol_table, new_capacity * sizeof(*symbol_table));
        if (new_table == NULL) {
            perror("Unable to grow symbol table");
            exit(EXIT_FAILURE);
        }
        symbol_table = new_table;
        symbol_capacity = new_capacity;
    }

    symbol_table[symbol_count] = strdup(lexeme);
    if (symbol_table[symbol_count] == NULL) {
        perror("Unable to store symbol");
        exit(EXIT_FAILURE);
    }
    return (long)symbol_count++;
}

static void write_token(const char *category, const char *lexeme, int has_symbol)
{
    long symbol_index = -1;

    if (has_symbol) {
        symbol_index = find_or_add_symbol(lexeme);
    }

    fprintf(pif_file, "%zu,", token_position++);
    write_csv_field(pif_file, category);
    fprintf(pif_file, ",%ld\n", symbol_index);
}

static void write_symbol_table(void)
{
    size_t i;

    fprintf(st_file, "ST Index,Lexeme\n");
    for (i = 0; i < symbol_count; ++i) {
        fprintf(st_file, "%zu,", i);
        write_csv_field(st_file, symbol_table[i]);
        fputc('\n', st_file);
    }
}

static void report_lexical_error(const char *message)
{
    fprintf(stderr, "Lexical error on line %d: %s\n", yylineno, message);
    ++lexical_errors;
}
%}

ID      [A-Za-z][A-Za-z0-9]*
NUMBER  (0|[1-9][0-9]*)
BADZERO 0[0-9]+
STRING  \"[^\"\n]*\"
UNTERM  \"[^\"\n]*

%%

"image"             { write_token("image", yytext, 0); }
"array"             { write_token("array", yytext, 0); }
"pixel"             { write_token("pixel", yytext, 0); }
"load"              { write_token("load", yytext, 0); }
"save"              { write_token("save", yytext, 0); }
"if"                { write_token("if", yytext, 0); }
"else"              { write_token("else", yytext, 0); }
"for"               { write_token("for", yytext, 0); }
"in"                { write_token("in", yytext, 0); }
"function"          { write_token("function", yytext, 0); }
"return"            { write_token("return", yytext, 0); }
"void"              { write_token("void", yytext, 0); }
"size"              { write_token("size", yytext, 0); }
"and"               { write_token("and", yytext, 0); }
"or"                { write_token("or", yytext, 0); }

"=="                { write_token("==", yytext, 0); }
"!="                { write_token("!=", yytext, 0); }
"<="                { write_token("<=", yytext, 0); }
">="                { write_token(">=", yytext, 0); }
"&&"                { write_token("&&", yytext, 0); }
"||"                { write_token("||", yytext, 0); }
"+"                 { write_token("+", yytext, 0); }
"-"                 { write_token("-", yytext, 0); }
"*"                 { write_token("*", yytext, 0); }
"/"                 { write_token("/", yytext, 0); }
"="                 { write_token("=", yytext, 0); }
"<"                 { write_token("<", yytext, 0); }
">"                 { write_token(">", yytext, 0); }
"("                 { write_token("(", yytext, 0); }
")"                 { write_token(")", yytext, 0); }
"["                 { write_token("[", yytext, 0); }
"]"                 { write_token("]", yytext, 0); }
"{"                 { write_token("{", yytext, 0); }
"}"                 { write_token("}", yytext, 0); }
","                 { write_token(",", yytext, 0); }
"."                 { write_token(".", yytext, 0); }

{STRING}            { write_token("string", yytext, 1); }
{UNTERM}            { report_lexical_error("unterminated string"); }
{BADZERO}           { report_lexical_error("number has a leading zero"); }
{NUMBER}            { write_token("number", yytext, 1); }
{ID}                { write_token("id", yytext, 1); }
[ \t\r\n]+          ;
.                   { report_lexical_error(yytext); }

%%

int main(int argc, char **argv)
{
    int result;
    size_t i;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s source.txt PIF.csv ST.csv\n", argv[0]);
        return EXIT_FAILURE;
    }

    yyin = fopen(argv[1], "r");
    if (yyin == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    pif_file = fopen(argv[2], "w");
    if (pif_file == NULL) {
        perror(argv[2]);
        fclose(yyin);
        return EXIT_FAILURE;
    }
    fprintf(pif_file, "Position,Token/Category,ST Index\n");

    st_file = fopen(argv[3], "w");
    if (st_file == NULL) {
        perror(argv[3]);
        fclose(yyin);
        fclose(pif_file);
        return EXIT_FAILURE;
    }

    result = yylex();
    write_symbol_table();

    fclose(yyin);
    fclose(pif_file);
    fclose(st_file);

    for (i = 0; i < symbol_count; ++i) {
        free(symbol_table[i]);
    }
    free(symbol_table);

    if (result != 0 || lexical_errors != 0) {
        fprintf(stderr, "Scanning failed with %d lexical error(s).\n", lexical_errors);
        return EXIT_FAILURE;
    }

    printf("Generated %zu PIF tokens and %zu symbol-table entries.\n",
           token_position, symbol_count);
    return EXIT_SUCCESS;
}
