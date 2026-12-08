#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **symbols;
    size_t count;
    size_t capacity;
} StringSet;

typedef struct {
    char **items;
    size_t count;
} StringList;

typedef struct {
    char *lhs;
    char **rhs;
    size_t rhs_count;
} Production;

typedef struct {
    Production *items;
    size_t count;
    size_t capacity;
} ProductionList;

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} StringVector;

typedef struct {
    char *terminal;
    int production_number;
} TableEntry;

typedef struct {
    TableEntry *items;
    size_t count;
    size_t capacity;
} TableRow;

typedef struct {
    char *symbol;
    int father;
    int right_sibling;
} TreeNode;

typedef struct {
    TreeNode *items;
    size_t count;
    size_t capacity;
} ParseTree;

typedef struct {
    char *symbol;
    int node_index;
} StackItem;

static void *xmalloc(size_t size)
{
    void *result = malloc(size);
    if (result == NULL) {
        fprintf(stderr, "Error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    return result;
}

static void *xrealloc(void *ptr, size_t size)
{
    void *result = realloc(ptr, size);
    if (result == NULL) {
        fprintf(stderr, "Error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    return result;
}

static char *xstrdup(const char *text)
{
    size_t length = strlen(text) + 1;
    char *copy = xmalloc(length);
    memcpy(copy, text, length);
    return copy;
}

static char *trim(char *text)
{
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text++;
    }
    char *end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return text;
}

static void string_vector_add(StringVector *vector, const char *text)
{
    for (size_t i = 0; i < vector->count; i++) {
        if (strcmp(vector->items[i], text) == 0) {
            return;
        }
    }
    if (vector->count == vector->capacity) {
        vector->capacity = vector->capacity == 0 ? 8 : vector->capacity * 2;
        vector->items = xrealloc(vector->items, vector->capacity * sizeof(*vector->items));
    }
    vector->items[vector->count++] = xstrdup(text);
}

static void string_vector_free(StringVector *vector)
{
    for (size_t i = 0; i < vector->count; i++) {
        free(vector->items[i]);
    }
    free(vector->items);
    vector->items = NULL;
    vector->count = 0;
    vector->capacity = 0;
}

static int set_contains(const StringSet *set, const char *text)
{
    for (size_t i = 0; i < set->count; i++) {
        if (strcmp(set->symbols[i], text) == 0) {
            return 1;
        }

        static StringSet *calculate_first(const ProductionList *productions,
                                          const StringVector *terminals,
                                          const StringVector *nonterminals)
        {
            (void)terminals;
            StringSet *first = calloc(nonterminals->count, sizeof(*first));
            if (first == NULL) {
                fprintf(stderr, "Error: out of memory\n");
                exit(EXIT_FAILURE);
            }

            int changed = 1;
            while (changed) {
                changed = 0;
                for (size_t p = 0; p < productions->count; p++) {
                    const Production *production = &productions->items[p];
                    long lhs = nt_index(nonterminals, production->lhs);
                    if (lhs < 0) {
                        continue;
                    }
                    if (production->rhs_count == 0) {
                        changed |= set_add(&first[lhs], "epsilon");
                        continue;
                    }

                    int rhs_can_be_empty = 1;
                    for (size_t r = 0; r < production->rhs_count; r++) {
                        const char *symbol = production->rhs[r];
                        if (symbol[0] == '<') {
                            long nt = nt_index(nonterminals, symbol);
                            if (nt < 0) {
                                continue;
                            }
                            for (size_t f = 0; f < first[nt].count; f++) {
                                if (strcmp(first[nt].symbols[f], "epsilon") != 0) {
                                    changed |= set_add(&first[lhs], first[nt].symbols[f]);
                                }
                            }
                            if (!set_contains(&first[nt], "epsilon")) {
                                rhs_can_be_empty = 0;
                                break;
                            }
                        } else if (strcmp(symbol, "epsilon") == 0) {
                            changed |= set_add(&first[lhs], "epsilon");
                            rhs_can_be_empty = 1;
                            break;
                        } else {
                            changed |= set_add(&first[lhs], symbol);
                            rhs_can_be_empty = 0;
                            break;
                        }
                    }
                    if (rhs_can_be_empty) {
                        changed |= set_add(&first[lhs], "epsilon");
                    }
                }
            }
            return first;
        }

        static StringSet *calculate_follow(const ProductionList *productions,
                                           const StringVector *nonterminals,
                                           const StringSet *first)
        {
            StringSet *follow = calloc(nonterminals->count, sizeof(*follow));
            if (follow == NULL) {
                fprintf(stderr, "Error: out of memory\n");
                exit(EXIT_FAILURE);
            }
            set_add(&follow[0], "$");

            int changed = 1;
            while (changed) {
                changed = 0;
                for (size_t n = 0; n < nonterminals->count; n++) {
                    for (size_t p = 0; p < productions->count; p++) {
                        const Production *production = &productions->items[p];
                        long lhs = nt_index(nonterminals, production->lhs);
                        if (lhs < 0) {
                            continue;
                        }
                        for (size_t i = 0; i < production->rhs_count; i++) {
                            if (strcmp(production->rhs[i], nonterminals->items[n]) != 0) {
                                continue;
                            }
                            int suffix_can_be_empty = 1;
                            for (size_t s = i + 1; s < production->rhs_count; s++) {
                                const char *next = production->rhs[s];
                                if (next[0] == '<') {
                                    long next_nt = nt_index(nonterminals, next);
                                    if (next_nt >= 0) {
                                        for (size_t f = 0; f < first[next_nt].count; f++) {
                                            if (strcmp(first[next_nt].symbols[f], "epsilon") != 0) {
                                                changed |= set_add(&follow[n], first[next_nt].symbols[f]);
                                            }
                                        }
                                        if (!set_contains(&first[next_nt], "epsilon")) {
                                            suffix_can_be_empty = 0;
                                            break;
                                        }
                                    }
                                } else {
                                    changed |= set_add(&follow[n], next);
                                    suffix_can_be_empty = 0;
                                    break;
                                }
                            }
                            if (suffix_can_be_empty) {
                                for (size_t f = 0; f < follow[lhs].count; f++) {
                                    changed |= set_add(&follow[n], follow[lhs].symbols[f]);
                                }
                            }
                        }
                    }
                }
            }
            return follow;
        }

        static int get_first_of_symbol(const char *symbol, const StringVector *nonterminals,
                                       const StringSet *first, StringSet *out)
        {
            if (symbol[0] == '<') {
                long nt = nt_index(nonterminals, symbol);
                if (nt < 0) {
                    return 0;
                }
                for (size_t i = 0; i < first[nt].count; i++) {
                    set_add(out, first[nt].symbols[i]);
                }
                return 1;
            }
            set_add(out, symbol);
            return 1;
        }

        static int build_parse_table(const ProductionList *productions,
                                     const StringVector *nonterminals,
                                     const StringSet *first,
                                     const StringSet *follow,
                                     TableRow **table_out)
        {
            TableRow *table = calloc(nonterminals->count, sizeof(*table));
            if (table == NULL) {
                fprintf(stderr, "Error: out of memory\n");
                exit(EXIT_FAILURE);
            }

            for (size_t p = 0; p < productions->count; p++) {
                const Production *production = &productions->items[p];
                long lhs = nt_index(nonterminals, production->lhs);
                if (lhs < 0) {
                    fprintf(stderr, "Error: unknown nonterminal %s\n", production->lhs);
                    free(table);
                    return 0;
                }

                StringSet first_rhs = {0};
                int rhs_can_be_empty = 1;
                for (size_t r = 0; r < production->rhs_count; r++) {
                    StringSet symbol_first = {0};
                    if (!get_first_of_symbol(production->rhs[r], nonterminals, first, &symbol_first)) {
                        fprintf(stderr, "Error: unknown grammar symbol %s\n", production->rhs[r]);
                        set_free(&symbol_first);
                        set_free(&first_rhs);
                        free(table);
                        return 0;
                    }
                    for (size_t i = 0; i < symbol_first.count; i++) {
                        if (strcmp(symbol_first.symbols[i], "epsilon") != 0) {
                            set_add(&first_rhs, symbol_first.symbols[i]);
                        }
                    }
                    if (!set_contains(&symbol_first, "epsilon")) {
                        rhs_can_be_empty = 0;
                    }
                    set_free(&symbol_first);
                    if (!rhs_can_be_empty) {
                        break;
                    }
                }
                if (production->rhs_count == 0) {
                    set_add(&first_rhs, "epsilon");
                    rhs_can_be_empty = 1;
                } else if (rhs_can_be_empty) {
                    set_add(&first_rhs, "epsilon");
                }

                for (size_t i = 0; i < first_rhs.count; i++) {
                    const char *terminal = first_rhs.symbols[i];
                    if (strcmp(terminal, "epsilon") == 0) {
                        continue;
                    }
                    TableRow *row = &table[lhs];
                    for (size_t e = 0; e < row->count; e++) {
                        if (strcmp(row->items[e].terminal, terminal) == 0) {
                            fprintf(stderr,
                                    "LL(1) conflict for %s with lookahead '%s': productions %d and %zu\n",
                                    production->lhs, terminal, row->items[e].production_number, p + 1);
                            set_free(&first_rhs);
                            free(table);
                            return 0;
                        }
                    }
                    if (row->count == row->capacity) {
                        row->capacity = row->capacity == 0 ? 8 : row->capacity * 2;
                        row->items = xrealloc(row->items, row->capacity * sizeof(*row->items));
                    }
                    row->items[row->count].terminal = xstrdup(terminal);
                    row->items[row->count].production_number = (int)(p + 1);
                    row->count++;
                }

                if (set_contains(&first_rhs, "epsilon") ||
                    (production->rhs_count == 0 && rhs_can_be_empty)) {
                    for (size_t i = 0; i < follow[lhs].count; i++) {
                        const char *terminal = follow[lhs].symbols[i];
                        TableRow *row = &table[lhs];
                        for (size_t e = 0; e < row->count; e++) {
                            if (strcmp(row->items[e].terminal, terminal) == 0) {
                                fprintf(stderr,
                                        "LL(1) conflict for %s with lookahead '%s': productions %d and %zu\n",
                                        production->lhs, terminal, row->items[e].production_number, p + 1);
                                set_free(&first_rhs);
                                free(table);
                                return 0;
                            }
                        }
                        if (row->count == row->capacity) {
                            row->capacity = row->capacity == 0 ? 8 : row->capacity * 2;
                            row->items = xrealloc(row->items, row->capacity * sizeof(*row->items));
                        }
                        row->items[row->count].terminal = xstrdup(terminal);
                        row->items[row->count].production_number = (int)(p + 1);
                        row->count++;
                    }
                }
                set_free(&first_rhs);
            }
            *table_out = table;
            return 1;
        }

        static void free_table(TableRow *table, size_t count)
        {
            if (table == NULL) {
                return;
            }
            for (size_t i = 0; i < count; i++) {
                for (size_t e = 0; e < table[i].count; e++) {
                    free(table[i].items[e].terminal);
                }
                free(table[i].items);
            }
            free(table);
        }

        static void parse_csv_line(const char *line, StringVector *fields)
        {
            const char *p = line;
            while (*p != '\0') {
                if (*p == '\r' || *p == '\n') {
                    break;
                }
                char buffer[4096];
                size_t length = 0;
                if (*p == '"') {
                    p++;
                    while (*p != '\0') {
                        if (*p == '"') {
                            if (p[1] == '"') {
                                if (length + 1 >= sizeof(buffer)) {
                                    fprintf(stderr, "Error: CSV field is too long\n");
                                    exit(EXIT_FAILURE);
                                }
                                buffer[length++] = '"';
                                p += 2;
                            } else {
                                p++;
                                break;
                            }
                        } else {
                            if (length + 1 >= sizeof(buffer)) {
                                fprintf(stderr, "Error: CSV field is too long\n");
                                exit(EXIT_FAILURE);
                            }
                            buffer[length++] = *p++;
                        }
                    }
                } else {
                    while (*p != '\0' && *p != ',' && *p != '\r' && *p != '\n') {
                        if (length + 1 >= sizeof(buffer)) {
                            fprintf(stderr, "Error: CSV field is too long\n");
                            exit(EXIT_FAILURE);
                        }
                        buffer[length++] = *p++;
                    }
                }
                buffer[length] = '\0';
                string_vector_add(fields, buffer);
                if (*p == ',') {
                    p++;
                    if (*p == '\r' || *p == '\n' || *p == '\0') {
                        string_vector_add(fields, "");
                    }
                } else {
                    break;
                }
            }
        }

        static int read_g1_tokens(const char *path, StringVector *tokens,
                                  const StringVector *terminals)
        {
            FILE *file = fopen(path, "rb");
            if (file == NULL) {
                fprintf(stderr, "Error: cannot open g1 input '%s': %s\n", path, strerror(errno));
                return 0;
            }
            char *text = NULL;
            size_t text_capacity = 0;
            size_t text_length = 0;
            char *line = NULL;
            size_t line_capacity = 0;
            while (getline(&line, &line_capacity, file) != -1) {
                size_t line_length = strlen(line);
                if (text_length + line_length + 1 > text_capacity) {
                    text_capacity = text_length + line_length + 1;
                    text = xrealloc(text, text_capacity);
                }
                memcpy(text + text_length, line, line_length);
                text_length += line_length;
            }
            free(line);
            if (ferror(file)) {
                fprintf(stderr, "Error: failed while reading g1 input '%s'\n", path);
                free(text);
                fclose(file);
                return 0;
            }
            fclose(file);
            if (text == NULL) {
                text = xstrdup("");
            } else {
                text[text_length] = '\0';
            }
            char *start = text;
            while (*start != '\0' && isspace((unsigned char)*start)) {
                start++;
            }
            char *end = start + strlen(start);
            while (end > start && isspace((unsigned char)end[-1])) {
                end--;
            }
            *end = '\0';
            for (char *p = start; *p != '\0'; p++) {
                char symbol[2] = {*p, '\0'};
                if (terminal_index(terminals, symbol) < 0) {
                    fprintf(stderr, "Error: input for g1 contains unknown terminal '%s'\n", symbol);
                    free(text);
                    return 0;
                }
                string_vector_add(tokens, symbol);
            }
            free(text);
            string_vector_add(tokens, "$");
            return 1;
        }

        static int read_g2_tokens(const char *path, StringVector *tokens,
                                  const StringVector *terminals)
        {
            FILE *file = fopen(path, "r");
            if (file == NULL) {
                fprintf(stderr, "Error: cannot open PIF '%s': %s\n", path, strerror(errno));
                return 0;
            }
            char *line = NULL;
            size_t line_capacity = 0;
            if (getline(&line, &line_capacity, file) == -1) {
                fprintf(stderr, "Error: PIF '%s' is empty or unreadable\n", path);
                free(line);
                fclose(file);
                return 0;
            }
            StringVector header = {0};
            parse_csv_line(line, &header);
            long category_column = -1;
            for (size_t i = 0; i < header.count; i++) {
                if (strcmp(header.items[i], "Token/Category") == 0) {
                    category_column = (long)i;
                    break;
                }
            }
            string_vector_free(&header);
            if (category_column < 0) {
                fprintf(stderr, "Error: PIF '%s' has no 'Token/Category' column\n", path);
                free(line);
                fclose(file);
                return 0;
            }

            while (getline(&line, &line_capacity, file) != -1) {
                char *clean = trim(line);
                if (*clean == '\0') {
                    continue;
                }
                StringVector fields = {0};
                parse_csv_line(clean, &fields);
                if ((long)fields.count <= category_column) {
                    fprintf(stderr, "Error: malformed PIF row: %s\n", clean);
                    string_vector_free(&fields);
                    free(line);
                    fclose(file);
                    return 0;
                }
                const char *category = fields.items[category_column];
                if (terminal_index(terminals, category) < 0) {
                    fprintf(stderr, "Error: PIF contains unknown terminal category '%s'\n", category);
                    string_vector_free(&fields);
                    free(line);
                    fclose(file);
                    return 0;
                }
                string_vector_add(tokens, category);
                string_vector_free(&fields);
            }
            if (ferror(file)) {
                fprintf(stderr, "Error: failed while reading PIF '%s'\n", path);
                free(line);
                fclose(file);
                return 0;
            }
            free(line);
            fclose(file);
            string_vector_add(tokens, "$");
            return 1;
        }

        static int table_lookup(const TableRow *table, size_t lhs_index,
                                const char *terminal)
        {
            const TableRow *row = &table[lhs_index];
            for (size_t i = 0; i < row->count; i++) {
                if (strcmp(row->items[i].terminal, terminal) == 0) {
                    return row->items[i].production_number;
                }
            }
            return -1;
        }

        static void tree_push(TreeNode *node)
        {
            (void)node;
        }

        static int parse_tokens(const StringVector *tokens,
                                const StringVector *terminals,
                                const StringVector *nonterminals,
                                const ProductionList *productions,
                                const TableRow *table,
                                StringVector *production_order,
                                ParseTree *tree)
        {
            (void)terminals;
            tree->items = xmalloc(sizeof(*tree->items));
            tree->capacity = 1;
            tree->count = 1;
            tree->items[0].symbol = xstrdup(nonterminals->items[0]);
            tree->items[0].father = -1;
            tree->items[0].right_sibling = -1;

            size_t stack_capacity = 16;
            StackItem *stack = xmalloc(stack_capacity * sizeof(*stack));
            size_t stack_count = 0;
            stack[stack_count++] = (StackItem){"$", -1};
            stack[stack_count++] = (StackItem){nonterminals->items[0], 1};
            size_t position = 0;

            while (stack_count > 0) {
                if (position >= tokens->count) {
                    fprintf(stderr, "Error: input ended before the parser finished\n");
                    free(stack);
                    return 0;
                }
                StackItem top = stack[--stack_count];
                const char *lookahead = tokens->items[position];

                if (strcmp(top.symbol, "$") == 0) {
                    if (strcmp(lookahead, "$") != 0) {
                        fprintf(stderr, "Error: unexpected token '%s' at end of parse\n", lookahead);
                        free(stack);
                        return 0;
                    }
                    break;
                }
                if (top.symbol[0] == '<') {
                    long nt = nt_index(nonterminals, top.symbol);
                    if (nt < 0) {
                        fprintf(stderr, "Error: unknown grammar symbol on stack: '%s'\n", top.symbol);
                        free(stack);
                        return 0;
                    }
                    int production_number = table_lookup(table, (size_t)nt, lookahead);
                    if (production_number < 0) {
                        fprintf(stderr,
                                "Error: no parse-table entry for %s with lookahead '%s' at token %zu\n",
                                top.symbol, lookahead, position);
                        free(stack);
                        return 0;
                    }
                    const Production *production = &productions->items[production_number - 1];
                    if (strcmp(production->lhs, top.symbol) != 0) {
                        fprintf(stderr, "Error: parse-table rule %d does not expand %s\n",
                                production_number, top.symbol);
                        free(stack);
                        return 0;
                    }
                    char order[32];
                    snprintf(order, sizeof(order), "%d", production_number);
                    string_vector_add(production_order, order);

                    int *child_indices = NULL;
                    if (production->rhs_count > 0) {
                        child_indices = xmalloc(production->rhs_count * sizeof(*child_indices));
                    }
                    for (size_t i = 0; i < production->rhs_count; i++) {
                        if (tree->count == tree->capacity) {
                            tree->capacity = tree->capacity == 0 ? 16 : tree->capacity * 2;
                            tree->items = xrealloc(tree->items, tree->capacity * sizeof(*tree->items));
                        }
                        int child_index = (int)tree->count + 1;
                        TreeNode *node = &tree->items[tree->count++];
                        node->symbol = xstrdup(production->rhs[i]);
                        node->father = top.node_index;
                        node->right_sibling = -1;
                        child_indices[i] = child_index;
                        if (i > 0) {
                            tree->items[child_index - 2].right_sibling = child_index;
                        }
                    }
                    for (size_t i = production->rhs_count; i > 0; i--) {
                        if (stack_count == stack_capacity) {
                            stack_capacity *= 2;
                            stack = xrealloc(stack, stack_capacity * sizeof(*stack));
                        }
                        stack[stack_count++] =
                            (StackItem){production->rhs[i - 1], child_indices[i - 1]};
                    }
                    free(child_indices);
                } else {
                    if (strcmp(top.symbol, lookahead) != 0) {
                        fprintf(stderr,
                                "Error: expected '%s', found '%s' at token %zu\n",
                                top.symbol, lookahead, position);
                        free(stack);
                        return 0;
                    }
                    position++;
                }
            }

            free(stack);
            if (position != tokens->count - 1) {
                fprintf(stderr, "Error: parser stopped before consuming all input tokens\n");
                return 0;
            }
            return 1;
        }

        static void write_csv_field(FILE *file, const char *text)
        {
            if (strpbrk(text, ",\"\r\n") == NULL) {
                fprintf(file, "%s", text);
                return;
            }
            fputc('"', file);
            for (; *text != '\0'; text++) {
                if (*text == '"') {
                    fputc('"', file);
                }
                fputc(*text, file);
            }
            fputc('"', file);
        }

        static int write_outputs(const char *grammar_name,
                                 const StringVector *production_order,
                                 const ParseTree *tree)
        {
            char productions_path[256];
            char tree_path[256];
            snprintf(productions_path, sizeof(productions_path),
                     "productions_%s.csv", grammar_name);
            snprintf(tree_path, sizeof(tree_path),
                     "parse_tree_%s.csv", grammar_name);

            FILE *file = fopen(productions_path, "w");
            if (file == NULL) {
                fprintf(stderr, "Error: cannot open output '%s': %s\n",
                        productions_path, strerror(errno));
                return 0;
            }
            fprintf(file, "Order,Production Number\n");
            for (size_t i = 0; i < production_order->count; i++) {
                fprintf(file, "%zu,%s\n", i + 1, production_order->items[i]);
            }
            if (fclose(file) != 0) {
                fprintf(stderr, "Error: failed while writing '%s'\n", productions_path);
                return 0;
            }

            file = fopen(tree_path, "w");
            if (file == NULL) {
                fprintf(stderr, "Error: cannot open output '%s': %s\n", tree_path, strerror(errno));
                return 0;
            }
            fprintf(file, "Index,Symbol,Father Index,Right Sibling Index\n");
            for (size_t i = 0; i < tree->count; i++) {
                fprintf(file, "%zu,", i + 1);
                write_csv_field(file, tree->items[i].symbol);
                fprintf(file, ",%d,%d\n",
                        tree->items[i].father,
                        tree->items[i].right_sibling);
            }
            if (fclose(file) != 0) {
                fprintf(stderr, "Error: failed while writing '%s'\n", tree_path);
                return 0;
            }
            printf("Production sequence written to %s\n", productions_path);
            printf("Parse tree written to %s\n", tree_path);
            return 1;
        }

        static void free_parse_tree(ParseTree *tree)
        {
            for (size_t i = 0; i < tree->count; i++) {
                free(tree->items[i].symbol);
            }
            free(tree->items);
            tree->items = NULL;
            tree->count = 0;
            tree->capacity = 0;
        }

        int main(int argc, char **argv)
        {
            if (argc != 2) {
                fprintf(stderr, "Usage: ./c_parser g1|g2\n");
                return EXIT_FAILURE;
            }
            if (strcmp(argv[1], "g1") != 0 && strcmp(argv[1], "g2") != 0) {
                fprintf(stderr, "Error: invalid grammar choice '%s'; use g1 or g2\n", argv[1]);
                return EXIT_FAILURE;
            }

            const char *grammar_name = argv[1];
            char grammar_path[256];
            char input_path[256];
            if (strcmp(grammar_name, "g1") == 0) {
                snprintf(grammar_path, sizeof(grammar_path), "../g1.txt");
                snprintf(input_path, sizeof(input_path), "../input_for_g1.txt");
            } else {
                snprintf(grammar_path, sizeof(grammar_path), "../g2.txt");
                snprintf(input_path, sizeof(input_path), "../PIF.csv");
            }

            ProductionList productions = {0};
            StringVector terminals = {0};
            StringVector nonterminals = {0};
            if (!read_grammar(grammar_path, &productions, &terminals, &nonterminals)) {
                productions_free(&productions);
                string_vector_free(&terminals);
                string_vector_free(&nonterminals);
                return EXIT_FAILURE;
            }

            StringSet *first = calculate_first(&productions, &terminals, &nonterminals);
            StringSet *follow = calculate_follow(&productions, &nonterminals, first);
            TableRow *table = NULL;
            if (!build_parse_table(&productions, &nonterminals, first, follow, &table)) {
                for (size_t i = 0; i < nonterminals.count; i++) {
                    set_free(&first[i]);
                    set_free(&follow[i]);
                }
                free(first);
                free(follow);
                productions_free(&productions);
                string_vector_free(&terminals);
                string_vector_free(&nonterminals);
                return EXIT_FAILURE;
            }

            StringVector tokens = {0};
            int input_ok;
            if (strcmp(grammar_name, "g1") == 0) {
                input_ok = read_g1_tokens(input_path, &tokens, &terminals);
            } else {
                input_ok = read_g2_tokens(input_path, &tokens, &terminals);
            }
            if (!input_ok) {
                string_vector_free(&tokens);
                free_table(table, nonterminals.count);
                for (size_t i = 0; i < nonterminals.count; i++) {
                    set_free(&first[i]);
                    set_free(&follow[i]);
                }
                free(first);
                free(follow);
                productions_free(&productions);
                string_vector_free(&terminals);
                string_vector_free(&nonterminals);
                return EXIT_FAILURE;
            }

            StringVector production_order = {0};
            ParseTree tree = {0};
            int parse_ok = parse_tokens(&tokens, &terminals, &nonterminals,
                                        &productions, table,
                                        &production_order, &tree);
            if (!parse_ok) {
                string_vector_free(&production_order);
                free_parse_tree(&tree);
                string_vector_free(&tokens);
                free_table(table, nonterminals.count);
                for (size_t i = 0; i < nonterminals.count; i++) {
                    set_free(&first[i]);
                    set_free(&follow[i]);
                }
                free(first);
                free(follow);
                productions_free(&productions);
                string_vector_free(&terminals);
                string_vector_free(&nonterminals);
                return EXIT_FAILURE;
            }

            int output_ok = write_outputs(grammar_name, &production_order, &tree);

            string_vector_free(&production_order);
            free_parse_tree(&tree);
            string_vector_free(&tokens);
            free_table(table, nonterminals.count);
            for (size_t i = 0; i < nonterminals.count; i++) {
                set_free(&first[i]);
                set_free(&follow[i]);
            }
            free(first);
            free(follow);
            productions_free(&productions);
            string_vector_free(&terminals);
            string_vector_free(&nonterminals);
            return output_ok ? EXIT_SUCCESS : EXIT_FAILURE;
        }
    }
    return 0;
}

static int set_add(StringSet *set, const char *text)
{
    if (set_contains(set, text)) {
        return 0;
    }
    if (set->count == set->capacity) {
        set->capacity = set->capacity == 0 ? 8 : set->capacity * 2;
        set->symbols = xrealloc(set->symbols, set->capacity * sizeof(*set->symbols));
    }
    set->symbols[set->count++] = xstrdup(text);
    return 1;
}

static void set_free(StringSet *set)
{
    for (size_t i = 0; i < set->count; i++) {
        free(set->symbols[i]);
    }
    free(set->symbols);
    set->symbols = NULL;
    set->count = 0;
    set->capacity = 0;
}

static long nt_index(const StringVector *nonterminals, const char *symbol)
{
    for (size_t i = 0; i < nonterminals->count; i++) {
        if (strcmp(nonterminals->items[i], symbol) == 0) {
            return (long)i;
        }
    }
    return -1;
}

static int terminal_index(const StringVector *terminals, const char *symbol)
{
    for (size_t i = 0; i < terminals->count; i++) {
        if (strcmp(terminals->items[i], symbol) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static void split_alternatives(const char *rhs, StringVector *alternatives)
{
    const char *start = rhs;
    int in_quotes = 0;
    for (const char *p = rhs; ; p++) {
        if (*p == '"') {
            in_quotes = !in_quotes;
        }
        if ((*p == '|' && !in_quotes) || *p == '\0') {
            size_t length = (size_t)(p - start);
            char *part = xmalloc(length + 1);
            memcpy(part, start, length);
            part[length] = '\0';
            char *clean = trim(part);
            if (*clean != '\0') {
                string_vector_add(alternatives, clean);
            } else {
                fprintf(stderr, "Error: malformed empty production alternative\n");
                exit(EXIT_FAILURE);
            }
            free(part);
            if (*p == '\0') {
                break;
            }
            start = p + 1;
        }
    }
}

static void parse_symbols(const char *text, StringVector *symbols)
{
    const char *p = text;
    while (*p != '\0') {
        while (isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        char symbol[4096];
        size_t length = 0;
        if (*p == '"') {
            p++;
            while (*p != '\0' && *p != '"') {
                if (length + 1 >= sizeof(symbol)) {
                    fprintf(stderr, "Error: terminal symbol is too long\n");
                    exit(EXIT_FAILURE);
                }
                symbol[length++] = *p++;
            }
            if (*p != '"') {
                fprintf(stderr, "Error: unterminated quoted terminal: %s\n", text);
                exit(EXIT_FAILURE);
            }
            p++;
        } else if (*p == '<') {
            symbol[length++] = *p++;
            while (*p != '\0' && *p != '>') {
                if (length + 1 >= sizeof(symbol)) {
                    fprintf(stderr, "Error: nonterminal symbol is too long\n");
                    exit(EXIT_FAILURE);
                }
                symbol[length++] = *p++;
            }
            if (*p != '>') {
                fprintf(stderr, "Error: unterminated nonterminal in: %s\n", text);
                exit(EXIT_FAILURE);
            }
            symbol[length++] = *p++;
        } else {
            while (*p != '\0' && !isspace((unsigned char)*p)) {
                if (length + 1 >= sizeof(symbol)) {
                    fprintf(stderr, "Error: symbol is too long\n");
                    exit(EXIT_FAILURE);
                }
                symbol[length++] = *p++;
            }
        }
        symbol[length] = '\0';
        if (*symbol != '\0') {
            string_vector_add(symbols, symbol);
        }
    }
}

static void productions_push(ProductionList *list, const char *lhs, char **rhs, size_t rhs_count)
{
    if (list->count == list->capacity) {
        list->capacity = list->capacity == 0 ? 16 : list->capacity * 2;
        list->items = xrealloc(list->items, list->capacity * sizeof(*list->items));
    }
    Production *production = &list->items[list->count++];
    production->lhs = xstrdup(lhs);
    production->rhs = rhs;
    production->rhs_count = rhs_count;
}

static void production_free(Production *production)
{
    free(production->lhs);
    for (size_t i = 0; i < production->rhs_count; i++) {
        free(production->rhs[i]);
    }
    free(production->rhs);
}

static void productions_free(ProductionList *list)
{
    for (size_t i = 0; i < list->count; i++) {
        production_free(&list->items[i]);
    }
    free(list->items);
}

static int read_grammar(const char *path, ProductionList *productions,
                        StringVector *terminals, StringVector *nonterminals)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open grammar '%s': %s\n", path, strerror(errno));
        return 0;
    }

    char *line = NULL;
    size_t line_capacity = 0;
    size_t line_number = 0;
    char *current_lhs = NULL;

    while (getline(&line, &line_capacity, file) != -1) {
        line_number++;
        char *text = trim(line);
        if (*text == '\0') {
            continue;
        }

        const char *rhs;
        if (strstr(text, "::=") != NULL) {
            char *separator = strstr(text, "::=");
            *separator = '\0';
            char *lhs = trim(text);
            rhs = trim(separator + 3);
            if (lhs[0] != '<' || lhs[strlen(lhs) - 1] != '>') {
                fprintf(stderr, "Error: invalid non-terminal on grammar line %zu: %s\n", line_number, lhs);
                free(current_lhs);
                free(line);
                fclose(file);
                return 0;
            }
            free(current_lhs);
            current_lhs = xstrdup(lhs);
            string_vector_add(nonterminals, lhs);
        } else if (text[0] == '|') {
            if (current_lhs == NULL) {
                fprintf(stderr, "Error: alternative without a production on grammar line %zu\n", line_number);
                free(current_lhs);
                free(line);
                fclose(file);
                return 0;
            }
            rhs = trim(text + 1);
        } else {
            fprintf(stderr, "Error: invalid grammar line %zu: %s\n", line_number, text);
            free(current_lhs);
            free(line);
            fclose(file);
            return 0;
        }

        StringVector alternatives = {0};
        split_alternatives(rhs, &alternatives);
        for (size_t i = 0; i < alternatives.count; i++) {
            char *alternative = alternatives.items[i];
            if (strcmp(alternative, "epsilon") == 0) {
                productions_push(productions, current_lhs, NULL, 0);
                continue;
            }

            StringVector symbols = {0};
            parse_symbols(alternative, &symbols);
            if (symbols.count == 0) {
                fprintf(stderr, "Error: invalid production alternative on grammar line %zu: %s\n",
                        line_number, alternative);
                string_vector_free(&symbols);
                string_vector_free(&alternatives);
                free(current_lhs);
                free(line);
                fclose(file);
                return 0;
            }
            for (size_t j = 0; j < symbols.count; j++) {
                if (strcmp(symbols.items[j], "epsilon") == 0) {
                    fprintf(stderr, "Error: invalid use of epsilon on grammar line %zu\n", line_number);
                    string_vector_free(&symbols);
                    string_vector_free(&alternatives);
                    free(current_lhs);
                    free(line);
                    fclose(file);
                    return 0;
                }
                if (symbols.items[j][0] == '<') {
                    continue;
                }
                /* parse_symbols strips quotes, and nonterminal brackets remain intact.
                   Thus every remaining symbol is a terminal. */
                terminal_index(terminals, symbols.items[j]);
                string_vector_add(terminals, symbols.items[j]);
            }
            char **rhs_copy = NULL;
            if (symbols.count > 0) {
                rhs_copy = xmalloc(symbols.count * sizeof(*rhs_copy));
            }
            for (size_t j = 0; j < symbols.count; j++) {
                rhs_copy[j] = xstrdup(symbols.items[j]);
            }
            productions_push(productions, current_lhs, rhs_copy, symbols.count);
            string_vector_free(&symbols);
        }
        string_vector_free(&alternatives);
    }

    if (ferror(file)) {
        fprintf(stderr, "Error: failed while reading grammar '%s'\n", path);
        free(current_lhs);
        free(line);
        fclose(file);
        return 0;
    }
    free(current_lhs);
    free(line);
    fclose(file);
    if (productions->count == 0) {
        fprintf(stderr, "Error: grammar '%s' contains no productions\n", path);
        return 0;
    }
    return 1;
}
