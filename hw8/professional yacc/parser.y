%{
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
%}

%union {
    void *node;
    int token_variant;
}

%token ID NUMBER STRING
%token PLUS MINUS TIMES DIVIDE
%token EQUALS EQ NE LT LE GT GE
%token LPAREN RPAREN LBRACKET RBRACKET LBRACE RBRACE COMMA DOT
%token IMAGE ARRAY PIXEL LOAD SAVE IF ELSE FOR IN FUNCTION RETURN VOID SIZE
%token <token_variant> AND OR

%type <node> empty program statements statement init pixel_init_tail load save
%type <node> assign assign_tail assign_index_tail if_stmt else_opt for_stmt
%type <node> expression logical_expression logical_expression_base
%type <node> logical_expression_tail logical_op comparison_expression
%type <node> comparison_tail comp_op arithmetic_expression
%type <node> arithmetic_expression_tail additive_operator term term_tail
%type <node> multiplicative_operator factor factor_id_tail
%type <node> function_call_tail second_index_opt index index_id_tail
%type <node> arguments_opt arguments arguments_tail function return_opt
%type <node> return_stmt return_value parameter_opt parameters parameter_tail

%start program

%%

empty
    : /* empty */
      { $$ = NULL; }
    ;

program
    : statements
      {
          $$ = NODE1("<program>", $1);
          tree_root = $$;
          trace("program -> statements");
      }
    ;

statements
    : statement statements
      {
          $$ = NODE2("<statements>", $1, $2);
          trace("statements -> statement statements");
      }
    | empty
      {
          $$ = NODE0("<statements>");
          trace("statements -> epsilon");
      }
    ;

statement
    : init
      { $$ = NODE1("<statement>", $1); trace("statement -> init"); }
    | load
      { $$ = NODE1("<statement>", $1); trace("statement -> load"); }
    | assign
      { $$ = NODE1("<statement>", $1); trace("statement -> assign"); }
    | save
      { $$ = NODE1("<statement>", $1); trace("statement -> save"); }
    | if_stmt
      { $$ = NODE1("<statement>", $1); trace("statement -> if"); }
    | for_stmt
      { $$ = NODE1("<statement>", $1); trace("statement -> for"); }
    | function
      { $$ = NODE1("<statement>", $1); trace("statement -> function"); }
    ;

init
    : IMAGE ID LBRACKET index COMMA index RBRACKET
      {
          $$ = NODE7("<init>", LEAF("image"), ID_NODE(), LEAF("["),
                     $4, LEAF(","), $6, LEAF("]"));
          trace("init -> image ID [ index , index ]");
      }
    | ARRAY ID LBRACKET index RBRACKET
      {
          $$ = NODE5("<init>", LEAF("array"), ID_NODE(), LEAF("["),
                     $4, LEAF("]"));
          trace("init -> array ID [ index ]");
      }
    | PIXEL ID LBRACKET index COMMA index COMMA index pixel_init_tail
      {
          $$ = NODE9("<init>", LEAF("pixel"), ID_NODE(), LEAF("["),
                     $4, LEAF(","), $6, LEAF(","), $8, $9);
          trace("init -> pixel ID [ index , index , index pixel_init_tail");
      }
    ;

pixel_init_tail
    : RBRACKET
      { $$ = NODE1("<pixel_init_tail>", LEAF("]")); trace("pixel_init_tail -> ]"); }
    | COMMA index RBRACKET
      { $$ = NODE3("<pixel_init_tail>", LEAF(","), $2, LEAF("]")); trace("pixel_init_tail -> , index ]"); }
    ;

load
    : LOAD LPAREN ID COMMA STRING RPAREN
      {
          $$ = NODE6("<load>", LEAF("load"), LEAF("("), ID_NODE(),
                     LEAF(","), STRING_NODE(), LEAF(")"));
          trace("load -> load ( ID , string )");
      }
    ;

save
    : SAVE LPAREN ID COMMA STRING RPAREN
      {
          $$ = NODE6("<save>", LEAF("save"), LEAF("("), ID_NODE(),
                     LEAF(","), STRING_NODE(), LEAF(")"));
          trace("save -> save ( ID , string )");
      }
    ;

assign
    : ID assign_tail
      { $$ = NODE2("<assign>", ID_NODE(), $2); trace("assign -> ID assign_tail"); }
    ;

assign_tail
    : EQUALS expression
      { $$ = NODE2("<assign_tail>", LEAF("="), $2); trace("assign_tail -> = expression"); }
    | LBRACKET index RBRACKET assign_index_tail
      { $$ = NODE4("<assign_tail>", LEAF("["), $2, LEAF("]"), $4); trace("assign_tail -> [ index ] assign_index_tail"); }
    ;

assign_index_tail
    : EQUALS expression
      { $$ = NODE2("<assign_index_tail>", LEAF("="), $2); trace("assign_index_tail -> = expression"); }
    | LBRACKET index RBRACKET EQUALS expression
      { $$ = NODE5("<assign_index_tail>", LEAF("["), $2, LEAF("]"), LEAF("="), $5); trace("assign_index_tail -> [ index ] = expression"); }
    ;

if_stmt
    : IF logical_expression LBRACE statements RBRACE else_opt
      {
          $$ = NODE6("<if>", LEAF("if"), $2, LEAF("{"), $4,
                     LEAF("}"), $6);
          trace("if -> if logical_expression { statements } else_opt");
      }
    ;

else_opt
    : ELSE LBRACE statements RBRACE
      { $$ = NODE4("<else_opt>", LEAF("else"), LEAF("{"), $3, LEAF("}")); trace("else_opt -> else { statements }"); }
    | empty
      { $$ = NODE0("<else_opt>"); trace("else_opt -> epsilon"); }
    ;

for_stmt
    : FOR ID IN index LBRACE statements RBRACE
      {
          $$ = NODE7("<for>", LEAF("for"), ID_NODE(), LEAF("in"),
                     $4, LEAF("{"), $6, LEAF("}"));
          trace("for -> for ID in index { statements }");
      }
    ;

expression
    : logical_expression
      { $$ = NODE1("<expression>", $1); trace("expression -> logical_expression"); }
    ;

logical_expression
    : logical_expression_base logical_expression_tail
      { $$ = NODE2("<logical_expression>", $1, $2); trace("logical_expression -> logical_expression_base logical_expression_tail"); }
    ;

logical_expression_base
    : comparison_expression
      { $$ = NODE1("<logical_expression_base>", $1); trace("logical_expression_base -> comparison_expression"); }
    ;

logical_expression_tail
    : logical_op logical_expression_base logical_expression_tail
      { $$ = NODE3("<logical_expression_tail>", $1, $2, $3); trace("logical_expression_tail -> logical_op logical_expression_base logical_expression_tail"); }
    | empty
      { $$ = NODE0("<logical_expression_tail>"); trace("logical_expression_tail -> epsilon"); }
    ;

logical_op
    : AND
      {
          $$ = NODE1("<logical_op>", LEAF($1 ? "&&" : "and"));
          trace("logical_op -> and");
      }
    | OR
      {
          $$ = NODE1("<logical_op>", LEAF($1 ? "||" : "or"));
          trace("logical_op -> or");
      }
    ;

comparison_expression
    : arithmetic_expression comparison_tail
      { $$ = NODE2("<comparison_expression>", $1, $2); trace("comparison_expression -> arithmetic_expression comparison_tail"); }
    ;

comparison_tail
    : comp_op arithmetic_expression
      { $$ = NODE2("<comparison_tail>", $1, $2); trace("comparison_tail -> comp_op arithmetic_expression"); }
    | empty
      { $$ = NODE0("<comparison_tail>"); trace("comparison_tail -> epsilon"); }
    ;

comp_op
    : EQ
      { $$ = NODE1("<comp_op>", LEAF("==")); trace("comp_op -> =="); }
    | NE
      { $$ = NODE1("<comp_op>", LEAF("!=")); trace("comp_op -> !="); }
    | LT
      { $$ = NODE1("<comp_op>", LEAF("<")); trace("comp_op -> <"); }
    | LE
      { $$ = NODE1("<comp_op>", LEAF("<=")); trace("comp_op -> <="); }
    | GT
      { $$ = NODE1("<comp_op>", LEAF(">")); trace("comp_op -> >"); }
    | GE
      { $$ = NODE1("<comp_op>", LEAF(">=")); trace("comp_op -> >="); }
    ;

arithmetic_expression
    : term arithmetic_expression_tail
      { $$ = NODE2("<arithmetic_expression>", $1, $2); trace("arithmetic_expression -> term arithmetic_expression_tail"); }
    ;

arithmetic_expression_tail
    : additive_operator term arithmetic_expression_tail
      { $$ = NODE3("<arithmetic_expression_tail>", $1, $2, $3); trace("arithmetic_expression_tail -> additive_operator term arithmetic_expression_tail"); }
    | empty
      { $$ = NODE0("<arithmetic_expression_tail>"); trace("arithmetic_expression_tail -> epsilon"); }
    ;

additive_operator
    : PLUS
      { $$ = NODE1("<additive_operator>", LEAF("+")); trace("additive_operator -> +"); }
    | MINUS
      { $$ = NODE1("<additive_operator>", LEAF("-")); trace("additive_operator -> -"); }
    ;

term
    : factor term_tail
      { $$ = NODE2("<term>", $1, $2); trace("term -> factor term_tail"); }
    ;

term_tail
    : multiplicative_operator factor term_tail
      { $$ = NODE3("<term_tail>", $1, $2, $3); trace("term_tail -> multiplicative_operator factor term_tail"); }
    | empty
      { $$ = NODE0("<term_tail>"); trace("term_tail -> epsilon"); }
    ;

multiplicative_operator
    : TIMES
      { $$ = NODE1("<multiplicative_operator>", LEAF("*")); trace("multiplicative_operator -> *"); }
    | DIVIDE
      { $$ = NODE1("<multiplicative_operator>", LEAF("/")); trace("multiplicative_operator -> /"); }
    ;

factor
    : ID factor_id_tail
      { $$ = NODE2("<factor>", ID_NODE(), $2); trace("factor -> ID factor_id_tail"); }
    | NUMBER
      { $$ = NODE1("<factor>", NUMBER_NODE()); trace("factor -> number"); }
    | LPAREN arithmetic_expression RPAREN
      { $$ = NODE3("<factor>", LEAF("("), $2, LEAF(")")); trace("factor -> ( arithmetic_expression )"); }
    ;

factor_id_tail
    : function_call_tail
      { $$ = NODE1("<factor_id_tail>", $1); trace("factor_id_tail -> function_call_tail"); }
    | LBRACKET index RBRACKET second_index_opt
      { $$ = NODE4("<factor_id_tail>", LEAF("["), $2, LEAF("]"), $4); trace("factor_id_tail -> [ index ] second_index_opt"); }
    | empty
      { $$ = NODE0("<factor_id_tail>"); trace("factor_id_tail -> epsilon"); }
    ;

function_call_tail
    : LPAREN arguments_opt RPAREN
      { $$ = NODE3("<function_call_tail>", LEAF("("), $2, LEAF(")")); trace("function_call_tail -> ( arguments_opt )"); }
    ;

second_index_opt
    : LBRACKET index RBRACKET
      { $$ = NODE3("<second_index_opt>", LEAF("["), $2, LEAF("]")); trace("second_index_opt -> [ index ]"); }
    | empty
      { $$ = NODE0("<second_index_opt>"); trace("second_index_opt -> epsilon"); }
    ;

index
    : ID index_id_tail
      { $$ = NODE2("<index>", ID_NODE(), $2); trace("index -> ID index_id_tail"); }
    | NUMBER term_tail arithmetic_expression_tail
      { $$ = NODE3("<index>", NUMBER_NODE(), $2, $3); trace("index -> number term_tail arithmetic_expression_tail"); }
    | LPAREN arithmetic_expression RPAREN term_tail arithmetic_expression_tail
      { $$ = NODE5("<index>", LEAF("("), $2, LEAF(")"), $4, $5); trace("index -> ( arithmetic_expression ) term_tail arithmetic_expression_tail"); }
    ;

index_id_tail
    : DOT SIZE
      { $$ = NODE2("<index_id_tail>", LEAF("."), LEAF("size")); trace("index_id_tail -> . size"); }
    | factor_id_tail term_tail arithmetic_expression_tail
      { $$ = NODE3("<index_id_tail>", $1, $2, $3); trace("index_id_tail -> factor_id_tail term_tail arithmetic_expression_tail"); }
    ;

arguments_opt
    : arguments
      { $$ = NODE1("<arguments_opt>", $1); trace("arguments_opt -> arguments"); }
    | empty
      { $$ = NODE0("<arguments_opt>"); trace("arguments_opt -> epsilon"); }
    ;

arguments
    : expression arguments_tail
      { $$ = NODE2("<arguments>", $1, $2); trace("arguments -> expression arguments_tail"); }
    ;

arguments_tail
    : COMMA expression arguments_tail
      { $$ = NODE3("<arguments_tail>", LEAF(","), $2, $3); trace("arguments_tail -> , expression arguments_tail"); }
    | empty
      { $$ = NODE0("<arguments_tail>"); trace("arguments_tail -> epsilon"); }
    ;

function
    : FUNCTION ID LPAREN parameter_opt RPAREN LBRACE statements return_opt RBRACE
      {
          $$ = NODE9("<function>", LEAF("function"), ID_NODE(), LEAF("("),
                     $4, LEAF(")"), LEAF("{"), $7, $8, LEAF("}"));
          trace("function -> function ID ( parameter_opt ) { statements return_opt }");
      }
    ;

return_opt
    : return_stmt
      { $$ = NODE1("<return_opt>", $1); trace("return_opt -> return"); }
    | empty
      { $$ = NODE0("<return_opt>"); trace("return_opt -> epsilon"); }
    ;

return_stmt
    : RETURN return_value
      { $$ = NODE2("<return>", LEAF("return"), $2); trace("return -> return return_value"); }
    ;

return_value
    : expression
      { $$ = NODE1("<return_value>", $1); trace("return_value -> expression"); }
    | VOID
      { $$ = NODE1("<return_value>", LEAF("void")); trace("return_value -> void"); }
    ;

parameter_opt
    : parameters
      { $$ = NODE1("<parameter_opt>", $1); trace("parameter_opt -> parameters"); }
    | empty
      { $$ = NODE0("<parameter_opt>"); trace("parameter_opt -> epsilon"); }
    ;

parameters
    : ID parameter_tail
      { $$ = NODE2("<parameters>", ID_NODE(), $2); trace("parameters -> ID parameter_tail"); }
    ;

parameter_tail
    : COMMA ID parameter_tail
      { $$ = NODE3("<parameter_tail>", LEAF(","), ID_NODE(), $3); trace("parameter_tail -> , ID parameter_tail"); }
    | empty
      { $$ = NODE0("<parameter_tail>"); trace("parameter_tail -> epsilon"); }
    ;

%%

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
