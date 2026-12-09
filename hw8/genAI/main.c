#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} SymbolList;

typedef SymbolList SymbolSet;

typedef struct {
    char *lhs;
    SymbolList rhs;
} Production;

typedef struct {
    Production *items;
    size_t count;
    size_t capacity;
} ProductionList;

typedef struct {
    SymbolSet terminals;
    SymbolSet nonterminals;
    ProductionList productions;
} Grammar;

typedef struct {
    char *key;
    SymbolSet values;
} SymbolSetMapEntry;

typedef struct {
    SymbolSetMapEntry *items;
    size_t count;
    size_t capacity;
} SymbolSetMap;

typedef struct {
    char *nonterminal;
    char *terminal;
    size_t production_number;
} ParseTableEntry;

typedef struct {
    ParseTableEntry *items;
    size_t count;
    size_t capacity;
} ParseTable;

typedef struct {
    char *symbol;
    int node_index;
} ParseStackEntry;

typedef struct {
    ParseStackEntry *items;
    size_t count;
    size_t capacity;
} ParseStack;

typedef struct {
    int index;
    char *symbol;
    int father_index;
    int right_sibling_index;
    bool expanded;
    size_t expansion_position;
} ParseTreeNode;

typedef struct {
    ParseTreeNode *nodes;
    size_t count;
    size_t capacity;
} ParseTree;

typedef struct {
    size_t *items;
    size_t count;
    size_t capacity;
} ProductionOrder;

typedef struct {
    ProductionOrder production_order;
    ParseTree tree;
} ParseResult;

static bool reserve_array(void **items, size_t *capacity,
                          size_t element_size, size_t needed)
{
    size_t new_capacity;
    void *new_items;

    if (needed <= *capacity) {
        return true;
    }
    if (element_size == 0 || needed > SIZE_MAX / element_size) {
        return false;
    }

    new_capacity = *capacity == 0 ? 4 : *capacity;
    while (new_capacity < needed) {
        if (new_capacity > SIZE_MAX / 2) {
            new_capacity = needed;
            break;
        }
        new_capacity *= 2;
    }
    if (new_capacity > SIZE_MAX / element_size) {
        return false;
    }

    new_items = realloc(*items, new_capacity * element_size);
    if (new_items == NULL) {
        return false;
    }
    *items = new_items;
    *capacity = new_capacity;
    return true;
}

static char *copy_string(const char *text)
{
    size_t length;
    char *copy;

    if (text == NULL) {
        return NULL;
    }
    length = strlen(text);
    if (length == SIZE_MAX) {
        return NULL;
    }
    copy = malloc(length + 1);
    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}

bool symbol_list_append(SymbolList *list, const char *symbol)
{
    char *copy;

    if (list == NULL || symbol == NULL || list->count == SIZE_MAX ||
        !reserve_array((void **)&list->items, &list->capacity,
                       sizeof(*list->items), list->count + 1)) {
        return false;
    }
    copy = copy_string(symbol);
    if (copy == NULL) {
        return false;
    }
    list->items[list->count++] = copy;
    return true;
}

void symbol_list_free(SymbolList *list)
{
    if (list == NULL) {
        return;
    }
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i]);
    }
    free(list->items);
    *list = (SymbolList){0};
}

bool symbol_set_contains(const SymbolSet *set, const char *symbol)
{
    if (set == NULL || symbol == NULL) {
        return false;
    }
    for (size_t i = 0; i < set->count; i++) {
        if (strcmp(set->items[i], symbol) == 0) {
            return true;
        }
    }
    return false;
}

bool symbol_set_add(SymbolSet *set, const char *symbol)
{
    if (set == NULL || symbol == NULL) {
        return false;
    }
    if (symbol_set_contains(set, symbol)) {
        return true;
    }
    return symbol_list_append(set, symbol);
}

static void production_list_free(ProductionList *list)
{
    if (list == NULL) {
        return;
    }
    for (size_t i = 0; i < list->count; i++) {
        free(list->items[i].lhs);
        symbol_list_free(&list->items[i].rhs);
    }
    free(list->items);
    *list = (ProductionList){0};
}

bool production_list_add(ProductionList *list, const char *lhs,
                         const SymbolList *rhs)
{
    Production production = {0};

    if (list == NULL || lhs == NULL || rhs == NULL ||
        list->count == SIZE_MAX ||
        !reserve_array((void **)&list->items, &list->capacity,
                       sizeof(*list->items), list->count + 1)) {
        return false;
    }
    production.lhs = copy_string(lhs);
    if (production.lhs == NULL) {
        return false;
    }
    for (size_t i = 0; i < rhs->count; i++) {
        if (!symbol_list_append(&production.rhs, rhs->items[i])) {
            free(production.lhs);
            symbol_list_free(&production.rhs);
            return false;
        }
    }
    list->items[list->count++] = production;
    return true;
}

bool grammar_add_terminal(Grammar *grammar, const char *terminal)
{
    return grammar != NULL &&
           symbol_set_add(&grammar->terminals, terminal);
}

bool grammar_add_nonterminal(Grammar *grammar, const char *nonterminal)
{
    return grammar != NULL &&
           symbol_set_add(&grammar->nonterminals, nonterminal);
}

bool grammar_add_production(Grammar *grammar, const char *lhs,
                            const SymbolList *rhs)
{
    return grammar != NULL &&
           production_list_add(&grammar->productions, lhs, rhs);
}

bool grammar_derive_symbols(Grammar *grammar);

void grammar_free(Grammar *grammar)
{
    if (grammar == NULL) {
        return;
    }
    symbol_list_free(&grammar->terminals);
    symbol_list_free(&grammar->nonterminals);
    production_list_free(&grammar->productions);
}

const ParseTableEntry *parse_table_find(const ParseTable *table,
                                        const char *nonterminal,
                                        const char *terminal)
{
    if (table == NULL || nonterminal == NULL || terminal == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < table->count; i++) {
        const ParseTableEntry *entry = &table->items[i];
        if (strcmp(entry->nonterminal, nonterminal) == 0 &&
            strcmp(entry->terminal, terminal) == 0) {
            return entry;
        }
    }
    return NULL;
}

bool parse_table_add(ParseTable *table, const char *nonterminal,
                     const char *terminal, size_t production_number)
{
    ParseTableEntry entry = {0};
    const ParseTableEntry *existing;

    if (table == NULL || nonterminal == NULL || terminal == NULL ||
        production_number == 0) {
        return false;
    }
    existing = parse_table_find(table, nonterminal, terminal);
    if (existing != NULL) {
        fprintf(stderr,
                "LL(1) conflict for %s with lookahead '%s': "
                "productions %zu and %zu\n",
                nonterminal, terminal, existing->production_number,
                production_number);
        return false;
    }
    if (table->count == SIZE_MAX ||
        !reserve_array((void **)&table->items, &table->capacity,
                       sizeof(*table->items), table->count + 1)) {
        return false;
    }
    entry.nonterminal = copy_string(nonterminal);
    entry.terminal = copy_string(terminal);
    if (entry.nonterminal == NULL || entry.terminal == NULL) {
        free(entry.nonterminal);
        free(entry.terminal);
        return false;
    }
    entry.production_number = production_number;
    table->items[table->count++] = entry;
    return true;
}

void parse_table_free(ParseTable *table)
{
    if (table == NULL) {
        return;
    }
    for (size_t i = 0; i < table->count; i++) {
        free(table->items[i].nonterminal);
        free(table->items[i].terminal);
    }
    free(table->items);
    *table = (ParseTable){0};
}

bool parse_stack_push(ParseStack *stack, const char *symbol, int node_index)
{
    char *copy;

    if (stack == NULL || symbol == NULL || node_index < -1 ||
        stack->count == SIZE_MAX ||
        !reserve_array((void **)&stack->items, &stack->capacity,
                       sizeof(*stack->items), stack->count + 1)) {
        return false;
    }
    copy = copy_string(symbol);
    if (copy == NULL) {
        return false;
    }
    stack->items[stack->count++] = (ParseStackEntry){copy, node_index};
    return true;
}

bool parse_stack_pop(ParseStack *stack, ParseStackEntry *entry)
{
    if (stack == NULL || entry == NULL || stack->count == 0) {
        return false;
    }
    *entry = stack->items[--stack->count];
    return true;
}

void parse_stack_free(ParseStack *stack)
{
    if (stack == NULL) {
        return;
    }
    for (size_t i = 0; i < stack->count; i++) {
        free(stack->items[i].symbol);
    }
    free(stack->items);
    *stack = (ParseStack){0};
}

bool parse_tree_init(ParseTree *tree, const char *start_symbol)
{
    char *symbol;

    if (tree == NULL || start_symbol == NULL || tree->nodes != NULL ||
        tree->count != 0 || tree->capacity != 0 ||
        !reserve_array((void **)&tree->nodes, &tree->capacity,
                       sizeof(*tree->nodes), 1)) {
        return false;
    }
    symbol = copy_string(start_symbol);
    if (symbol == NULL) {
        free(tree->nodes);
        *tree = (ParseTree){0};
        return false;
    }
    tree->nodes[0] = (ParseTreeNode){
        .index = 1,
        .symbol = symbol,
        .father_index = -1,
        .right_sibling_index = -1,
        .expanded = false
    };
    tree->count = 1;
    return true;
}

bool parse_tree_add_children(ParseTree *tree, int father_index,
                             const SymbolList *children,
                             int *first_child_index)
{
    size_t father_offset;
    size_t original_count;

    if (tree == NULL || children == NULL || first_child_index == NULL ||
        father_index < 1 || (size_t)father_index > tree->count) {
        return false;
    }
    father_offset = (size_t)father_index - 1;
    if (tree->nodes[father_offset].expanded ||
        tree->count > (size_t)INT_MAX ||
        children->count > (size_t)INT_MAX - tree->count ||
        children->count > SIZE_MAX - tree->count ||
        !reserve_array((void **)&tree->nodes, &tree->capacity,
                       sizeof(*tree->nodes), tree->count + children->count)) {
        return false;
    }

    original_count = tree->count;
    for (size_t i = 0; i < children->count; i++) {
        char *symbol = copy_string(children->items[i]);
        if (symbol == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(tree->nodes[original_count + j].symbol);
            }
            *first_child_index = -1;
            return false;
        }
        tree->nodes[original_count + i] = (ParseTreeNode){
            .index = (int)(original_count + i + 1),
            .symbol = symbol,
            .father_index = father_index,
            .right_sibling_index = i + 1 < children->count
                ? (int)(original_count + i + 2)
                : -1,
            .expanded = false
        };
    }
    tree->count += children->count;
    tree->nodes[father_offset].expanded = true;
    *first_child_index = children->count == 0
        ? -1
        : (int)original_count + 1;
    return true;
}

void parse_tree_free(ParseTree *tree)
{
    if (tree == NULL) {
        return;
    }
    for (size_t i = 0; i < tree->count; i++) {
        free(tree->nodes[i].symbol);
    }
    free(tree->nodes);
    *tree = (ParseTree){0};
}

static bool symbol_set_map_is_empty(const SymbolSetMap *map)
{
    return map != NULL && map->items == NULL && map->count == 0 &&
           map->capacity == 0;
}

static const SymbolSet *symbol_set_map_get(const SymbolSetMap *map,
                                           const char *key)
{
    if (map == NULL || key == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < map->count; i++) {
        if (strcmp(map->items[i].key, key) == 0) {
            return &map->items[i].values;
        }
    }
    return NULL;
}

static SymbolSet *symbol_set_map_get_mutable(SymbolSetMap *map,
                                             const char *key)
{
    if (map == NULL || key == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < map->count; i++) {
        if (strcmp(map->items[i].key, key) == 0) {
            return &map->items[i].values;
        }
    }
    return NULL;
}

static bool symbol_set_map_add(SymbolSetMap *map, const char *key)
{
    char *key_copy;

    if (map == NULL || key == NULL) {
        return false;
    }
    if (symbol_set_map_get(map, key) != NULL) {
        return true;
    }
    if (map->count == SIZE_MAX ||
        !reserve_array((void **)&map->items, &map->capacity,
                       sizeof(*map->items), map->count + 1)) {
        return false;
    }
    key_copy = copy_string(key);
    if (key_copy == NULL) {
        return false;
    }
    map->items[map->count++] = (SymbolSetMapEntry){
        .key = key_copy,
        .values = {0}
    };
    return true;
}

void symbol_set_map_free(SymbolSetMap *map)
{
    if (map == NULL) {
        return;
    }
    for (size_t i = 0; i < map->count; i++) {
        free(map->items[i].key);
        symbol_list_free(&map->items[i].values);
    }
    free(map->items);
    *map = (SymbolSetMap){0};
}

static int symbol_set_add_changed(SymbolSet *set, const char *symbol)
{
    if (symbol_set_contains(set, symbol)) {
        return 0;
    }
    return symbol_set_add(set, symbol) ? 1 : -1;
}

static char *trim_whitespace(char *text)
{
    char *end;

    while (*text != '\0' && isspace((unsigned char)*text)) {
        text++;
    }
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return text;
}

static char *copy_range(const char *text, size_t length)
{
    char *copy;

    if (length == SIZE_MAX) {
        return NULL;
    }
    copy = malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, length);
    copy[length] = '\0';
    return copy;
}

static bool read_line(FILE *input, char **buffer, size_t *capacity,
                      bool *has_line)
{
    size_t length = 0;
    int character;

    *has_line = false;
    while ((character = fgetc(input)) != EOF && character != '\n') {
        if (length > SIZE_MAX - 2 ||
            !reserve_array((void **)buffer, capacity, sizeof(**buffer),
                           length + 2)) {
            return false;
        }
        (*buffer)[length++] = (char)character;
    }
    if (character == EOF && ferror(input)) {
        return false;
    }
    if (character == EOF && length == 0) {
        return true;
    }
    if (!reserve_array((void **)buffer, capacity, sizeof(**buffer),
                       length + 1)) {
        return false;
    }
    (*buffer)[length] = '\0';
    *has_line = true;
    return true;
}

static bool is_nonterminal_name(const char *symbol)
{
    size_t length;

    if (symbol == NULL) {
        return false;
    }
    length = strlen(symbol);
    return length >= 3 && symbol[0] == '<' && symbol[length - 1] == '>' &&
           memchr(symbol + 1, '>', length - 2) == NULL;
}

static char *find_rule_separator(char *line)
{
    bool in_quotes = false;

    for (char *cursor = line; *cursor != '\0'; cursor++) {
        if (*cursor == '"') {
            in_quotes = !in_quotes;
        } else if (!in_quotes && strncmp(cursor, "::=", 3) == 0) {
            return cursor;
        }
    }
    return NULL;
}

static bool parse_alternative(Grammar *grammar, const char *lhs,
                              const char *text)
{
    SymbolList rhs = {0};
    const char *cursor = text;
    bool saw_symbol = false;
    bool valid = false;

    while (*cursor != '\0') {
        const char *start;
        size_t length;
        bool quoted = false;
        char *symbol;

        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (*cursor == '"') {
            quoted = true;
            start = ++cursor;
            while (*cursor != '\0' && *cursor != '"') {
                cursor++;
            }
            if (*cursor != '"') {
                goto done;
            }
            length = (size_t)(cursor - start);
            cursor++;
        } else {
            start = cursor;
            while (*cursor != '\0' && !isspace((unsigned char)*cursor) &&
                   *cursor != '"') {
                cursor++;
            }
            length = (size_t)(cursor - start);
        }

        symbol = copy_range(start, length);
        if (symbol == NULL) {
            goto done;
        }
        if (!quoted && strcmp(symbol, "epsilon") == 0) {
            free(symbol);
            while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
                cursor++;
            }
            valid = !saw_symbol && *cursor == '\0' &&
                    production_list_add(&grammar->productions, lhs, &rhs);
            goto done;
        }
        if (!quoted && symbol[0] == '<' &&
            !is_nonterminal_name(symbol)) {
            free(symbol);
            goto done;
        }
        if (!symbol_list_append(&rhs, symbol) ||
            ((quoted || !is_nonterminal_name(symbol)) &&
             !symbol_set_add(&grammar->terminals, symbol))) {
            free(symbol);
            goto done;
        }
        free(symbol);
        saw_symbol = true;
    }

    if (saw_symbol) {
        valid = production_list_add(&grammar->productions, lhs, &rhs);
    }

done:
    symbol_list_free(&rhs);
    return valid;
}

static bool parse_rule_body(Grammar *grammar, const char *lhs, char *body)
{
    char *alternative_start = body;
    bool in_quotes = false;

    for (char *cursor = body;; cursor++) {
        if (*cursor == '"') {
            in_quotes = !in_quotes;
        } else if ((!in_quotes && *cursor == '|') || *cursor == '\0') {
            char saved = *cursor;
            *cursor = '\0';
            if (!parse_alternative(grammar, lhs, alternative_start)) {
                return false;
            }
            if (saved == '\0') {
                break;
            }
            alternative_start = cursor + 1;
        }
    }
    return !in_quotes;
}

bool grammar_derive_symbols(Grammar *grammar)
{
    if (grammar == NULL || grammar->productions.count == 0) {
        return false;
    }
    for (size_t i = 0; i < grammar->productions.count; i++) {
        const char *lhs = grammar->productions.items[i].lhs;
        if (!is_nonterminal_name(lhs) ||
            symbol_set_contains(&grammar->terminals, lhs) ||
            !symbol_set_add(&grammar->nonterminals,
                            lhs)) {
            fprintf(stderr, "Invalid production left-hand side\n");
            return false;
        }
    }
    for (size_t i = 0; i < grammar->productions.count; i++) {
        const Production *production = &grammar->productions.items[i];
        for (size_t j = 0; j < production->rhs.count; j++) {
            const char *symbol = production->rhs.items[j];
            if (!symbol_set_contains(&grammar->terminals, symbol) &&
                !is_nonterminal_name(symbol) &&
                !symbol_set_add(&grammar->terminals, symbol)) {
                fprintf(stderr, "Unable to store terminal '%s'\n", symbol);
                return false;
            }
        }
    }
    for (size_t i = 0; i < grammar->productions.count; i++) {
        const Production *production = &grammar->productions.items[i];
        for (size_t j = 0; j < production->rhs.count; j++) {
            const char *symbol = production->rhs.items[j];
            if (!symbol_set_contains(&grammar->terminals, symbol) &&
                is_nonterminal_name(symbol) &&
                !symbol_set_contains(&grammar->nonterminals, symbol)) {
                fprintf(stderr, "Undefined nonterminal: %s\n", symbol);
                return false;
            }
        }
    }
    return true;
}

bool grammar_read_file(Grammar *grammar, const char *path)
{
    Grammar parsed = {0};
    FILE *input;
    char *line = NULL;
    size_t line_capacity = 0;
    size_t line_number = 0;
    char *current_lhs = NULL;
    bool has_line;
    bool success = false;

    if (grammar == NULL || path == NULL ||
        grammar->terminals.items != NULL ||
        grammar->nonterminals.items != NULL ||
        grammar->productions.items != NULL ||
        grammar->terminals.count != 0 ||
        grammar->nonterminals.count != 0 ||
        grammar->productions.count != 0) {
        fprintf(stderr, "Cannot load grammar into a non-empty or null object\n");
        return false;
    }
    input = fopen(path, "r");
    if (input == NULL) {
        perror(path);
        return false;
    }

    for (;;) {
        char *trimmed;
        char *separator;
        char *body;

        if (!read_line(input, &line, &line_capacity, &has_line)) {
            fprintf(stderr, "Unable to read grammar file: %s\n", path);
            goto done;
        }
        if (!has_line) {
            break;
        }
        line_number++;
        trimmed = trim_whitespace(line);
        if (*trimmed == '\0') {
            continue;
        }
        separator = find_rule_separator(trimmed);
        if (separator != NULL) {
            char *lhs;

            *separator = '\0';
            lhs = trim_whitespace(trimmed);
            body = trim_whitespace(separator + 3);
            if (!is_nonterminal_name(lhs)) {
                fprintf(stderr, "Invalid nonterminal on grammar line %zu: %s\n",
                        line_number, lhs);
                goto done;
            }
            free(current_lhs);
            current_lhs = copy_string(lhs);
            if (current_lhs == NULL) {
                fprintf(stderr, "Unable to store nonterminal on line %zu\n",
                        line_number);
                goto done;
            }
        } else if (*trimmed == '|') {
            if (current_lhs == NULL) {
                fprintf(stderr,
                        "Alternative without a production on grammar line %zu\n",
                        line_number);
                goto done;
            }
            body = trim_whitespace(trimmed + 1);
        } else {
            fprintf(stderr, "Invalid grammar line %zu: %s\n",
                    line_number, trimmed);
            goto done;
        }

        if (!parse_rule_body(&parsed, current_lhs, body)) {
            fprintf(stderr, "Invalid production alternative on grammar line %zu\n",
                    line_number);
            goto done;
        }
    }
    if (ferror(input)) {
        perror(path);
        goto done;
    }
    if (parsed.productions.count == 0) {
        fprintf(stderr, "Grammar file contains no productions: %s\n", path);
        goto done;
    }
    if (!grammar_derive_symbols(&parsed)) {
        goto done;
    }
    success = true;

done:
    free(current_lhs);
    free(line);
    if (fclose(input) != 0) {
        perror(path);
        success = false;
    }
    if (success) {
        *grammar = parsed;
    } else {
        grammar_free(&parsed);
    }
    return success;
}

static bool first_of_sequence(const SymbolList *sequence,
                              const SymbolSetMap *first,
                              SymbolSet *result, bool *nullable)
{
    bool can_be_empty = true;

    for (size_t i = 0; i < sequence->count; i++) {
        const SymbolSet *symbol_first =
            symbol_set_map_get(first, sequence->items[i]);
        if (symbol_first == NULL) {
            fprintf(stderr, "Unknown grammar symbol: %s\n",
                    sequence->items[i]);
            return false;
        }
        for (size_t j = 0; j < symbol_first->count; j++) {
            const char *value = symbol_first->items[j];
            if (strcmp(value, "epsilon") != 0 &&
                !symbol_set_add(result, value)) {
                return false;
            }
        }
        if (!symbol_set_contains(symbol_first, "epsilon")) {
            can_be_empty = false;
            break;
        }
    }
    *nullable = can_be_empty;
    return true;
}

bool grammar_compute_first(const Grammar *grammar, SymbolSetMap *first)
{
    SymbolSetMap result = {0};

    if (grammar == NULL || first == NULL ||
        !symbol_set_map_is_empty(first) ||
        grammar->productions.count == 0) {
        fprintf(stderr, "Invalid grammar or FIRST-set output\n");
        return false;
    }
    for (size_t i = 0; i < grammar->terminals.count; i++) {
        const char *terminal = grammar->terminals.items[i];
        if (symbol_set_contains(&grammar->nonterminals, terminal) ||
            !symbol_set_map_add(&result, terminal) ||
            !symbol_set_add(symbol_set_map_get_mutable(&result, terminal),
                            terminal)) {
            goto allocation_error;
        }
    }
    for (size_t i = 0; i < grammar->nonterminals.count; i++) {
        if (!symbol_set_map_add(&result, grammar->nonterminals.items[i])) {
            goto allocation_error;
        }
    }
    for (size_t i = 0; i < grammar->productions.count; i++) {
        const Production *production = &grammar->productions.items[i];
        if (!symbol_set_contains(&grammar->nonterminals, production->lhs)) {
            fprintf(stderr, "No FIRST-set entry for %s\n", production->lhs);
            symbol_set_map_free(&result);
            return false;
        }
        for (size_t j = 0; j < production->rhs.count; j++) {
            if (symbol_set_map_get(&result, production->rhs.items[j]) == NULL) {
                fprintf(stderr, "Unknown grammar symbol: %s\n",
                        production->rhs.items[j]);
                symbol_set_map_free(&result);
                return false;
            }
        }
    }

    for (;;) {
        bool changed = false;

        for (size_t i = 0; i < grammar->productions.count; i++) {
            const Production *production = &grammar->productions.items[i];
            SymbolSet *lhs_first =
                symbol_set_map_get_mutable(&result, production->lhs);
            SymbolSet sequence_first = {0};
            bool rhs_nullable;

            if (!first_of_sequence(&production->rhs, &result, &sequence_first,
                                   &rhs_nullable)) {
                symbol_list_free(&sequence_first);
                goto allocation_error;
            }
            for (size_t j = 0; j < sequence_first.count; j++) {
                int added = symbol_set_add_changed(
                    lhs_first, sequence_first.items[j]);
                if (added < 0) {
                    symbol_list_free(&sequence_first);
                    goto allocation_error;
                }
                changed |= added != 0;
            }
            symbol_list_free(&sequence_first);
            if (rhs_nullable) {
                int added = symbol_set_add_changed(lhs_first, "epsilon");
                if (added < 0) {
                    goto allocation_error;
                }
                changed |= added != 0;
            }
        }
        if (!changed) {
            break;
        }
    }
    *first = result;
    return true;

allocation_error:
    fprintf(stderr, "Unable to allocate or derive FIRST-set data\n");
    symbol_set_map_free(&result);
    return false;
}

bool grammar_compute_follow(const Grammar *grammar, const SymbolSetMap *first,
                            SymbolSetMap *follow)
{
    SymbolSetMap result = {0};

    if (grammar == NULL || first == NULL || follow == NULL ||
        !symbol_set_map_is_empty(follow) || grammar->productions.count == 0) {
        fprintf(stderr, "Invalid grammar or FOLLOW-set output\n");
        return false;
    }
    for (size_t i = 0; i < grammar->nonterminals.count; i++) {
        if (!symbol_set_map_add(&result, grammar->nonterminals.items[i])) {
            goto allocation_error;
        }
    }
    if (result.count == 0 ||
        symbol_set_map_get_mutable(
            &result, grammar->productions.items[0].lhs) == NULL) {
        fprintf(stderr, "Start production has no FOLLOW-set entry\n");
        symbol_set_map_free(&result);
        return false;
    }
    if (!symbol_set_add(symbol_set_map_get_mutable(
                            &result, grammar->productions.items[0].lhs),
                        "$")) {
        goto allocation_error;
    }

    for (;;) {
        bool changed = false;

        for (size_t i = 0; i < grammar->productions.count; i++) {
            const Production *production = &grammar->productions.items[i];
            const SymbolSet *lhs_follow =
                symbol_set_map_get(&result, production->lhs);
            if (lhs_follow == NULL) {
                fprintf(stderr, "No FOLLOW-set entry for %s\n", production->lhs);
                symbol_set_map_free(&result);
                return false;
            }
            for (size_t j = 0; j < production->rhs.count; j++) {
                const char *symbol = production->rhs.items[j];
                SymbolSet *symbol_follow =
                    symbol_set_map_get_mutable(&result, symbol);
                bool suffix_nullable = true;

                if (symbol_follow == NULL) {
                    continue;
                }
                for (size_t k = j + 1; k < production->rhs.count; k++) {
                    const SymbolSet *next_first =
                        symbol_set_map_get(first, production->rhs.items[k]);
                    if (next_first == NULL) {
                        fprintf(stderr, "No FIRST-set entry for %s\n",
                                production->rhs.items[k]);
                        symbol_set_map_free(&result);
                        return false;
                    }
                    for (size_t n = 0; n < next_first->count; n++) {
                        const char *value = next_first->items[n];
                        if (strcmp(value, "epsilon") != 0) {
                            int added =
                                symbol_set_add_changed(symbol_follow, value);
                            if (added < 0) {
                                goto allocation_error;
                            }
                            changed |= added != 0;
                        }
                    }
                    if (!symbol_set_contains(next_first, "epsilon")) {
                        suffix_nullable = false;
                        break;
                    }
                }
                if (suffix_nullable) {
                    for (size_t n = 0; n < lhs_follow->count; n++) {
                        int added = symbol_set_add_changed(
                            symbol_follow, lhs_follow->items[n]);
                        if (added < 0) {
                            goto allocation_error;
                        }
                        changed |= added != 0;
                    }
                }
            }
        }
        if (!changed) {
            break;
        }
    }
    *follow = result;
    return true;

allocation_error:
    fprintf(stderr, "Unable to allocate FOLLOW-set data\n");
    symbol_set_map_free(&result);
    return false;
}

bool grammar_build_parse_table(const Grammar *grammar,
                               const SymbolSetMap *first,
                               const SymbolSetMap *follow,
                               ParseTable *table)
{
    ParseTable result = {0};

    if (grammar == NULL || first == NULL || follow == NULL || table == NULL ||
        table->items != NULL || table->count != 0 || table->capacity != 0) {
        fprintf(stderr, "Invalid grammar, sets, or parse-table output\n");
        return false;
    }
    for (size_t i = 0; i < grammar->productions.count; i++) {
        const Production *production = &grammar->productions.items[i];
        SymbolSet sequence_first = {0};
        bool rhs_nullable;

        if (!first_of_sequence(&production->rhs, first, &sequence_first,
                               &rhs_nullable)) {
            symbol_list_free(&sequence_first);
            goto failure;
        }
        for (size_t j = 0; j < sequence_first.count; j++) {
            if (!parse_table_add(&result, production->lhs,
                                 sequence_first.items[j], i + 1)) {
                symbol_list_free(&sequence_first);
                goto failure;
            }
        }
        symbol_list_free(&sequence_first);

        if (rhs_nullable) {
            const SymbolSet *lhs_follow =
                symbol_set_map_get(follow, production->lhs);
            if (lhs_follow == NULL) {
                fprintf(stderr, "No FOLLOW-set entry for %s\n", production->lhs);
                goto failure;
            }
            for (size_t j = 0; j < lhs_follow->count; j++) {
                if (!parse_table_add(&result, production->lhs,
                                     lhs_follow->items[j], i + 1)) {
                    goto failure;
                }
            }
        }
    }
    *table = result;
    return true;

failure:
    fprintf(stderr, "Unable to build parse table\n");
    parse_table_free(&result);
    return false;
}

typedef struct {
    char grammar_path[1024];
    char input_path[1024];
    char output_directory[1024];
} RunPaths;

static bool path_is_file(const char *path)
{
    FILE *file = fopen(path, "r");

    if (file == NULL) {
        return false;
    }
    return fclose(file) == 0;
}

static bool resolve_run_paths(const char *grammar_name, RunPaths *paths)
{
    const char *bases[] = {"hw8", ".", ".."};
    const char *output_directories[] = {"hw8/genAI", "genAI", "."};
    char grammar_file[32];
    char input_file[32];

    if (strcmp(grammar_name, "g1") == 0) {
        strcpy(grammar_file, "g1.txt");
        strcpy(input_file, "input_for_g1.txt");
    } else if (strcmp(grammar_name, "g3") == 0) {
        strcpy(grammar_file, "g3.txt");
        strcpy(input_file, "PIF.csv");
    } else {
        strcpy(grammar_file, "g2.txt");
        strcpy(input_file, "PIF.csv");
    }

    for (size_t i = 0; i < sizeof(bases) / sizeof(bases[0]); i++) {
        int grammar_length = snprintf(paths->grammar_path,
                                      sizeof(paths->grammar_path), "%s/%s",
                                      bases[i], grammar_file);
        int input_length = snprintf(paths->input_path,
                                    sizeof(paths->input_path), "%s/%s",
                                    bases[i], input_file);
        if (grammar_length < 0 ||
            (size_t)grammar_length >= sizeof(paths->grammar_path) ||
            input_length < 0 ||
            (size_t)input_length >= sizeof(paths->input_path)) {
            continue;
        }
        if (path_is_file(paths->grammar_path) &&
            path_is_file(paths->input_path)) {
            int output_length = snprintf(paths->output_directory,
                                         sizeof(paths->output_directory),
                                         "%s", output_directories[i]);
            return output_length >= 0 &&
                   (size_t)output_length < sizeof(paths->output_directory);
        }
    }
    fprintf(stderr, "Could not locate grammar and input files for %s\n",
            grammar_name);
    return false;
}

static bool read_g1_tokens(const char *path, const Grammar *grammar,
                           SymbolList *tokens)
{
    FILE *input = fopen(path, "r");
    char *text = NULL;
    size_t length = 0;
    size_t capacity = 0;
    int character;
    bool success = false;

    if (input == NULL) {
        perror(path);
        return false;
    }
    while ((character = fgetc(input)) != EOF) {
        if (character == '\0') {
            fprintf(stderr, "Input contains a NUL byte: %s\n", path);
            goto done;
        }
        if (length > SIZE_MAX - 2 ||
            !reserve_array((void **)&text, &capacity, sizeof(*text),
                           length + 2)) {
            fprintf(stderr, "Unable to read input: %s\n", path);
            goto done;
        }
        text[length++] = (char)character;
    }
    if (ferror(input)) {
        perror(path);
        goto done;
    }
    if (!reserve_array((void **)&text, &capacity, sizeof(*text), length + 1)) {
        fprintf(stderr, "Unable to read input: %s\n", path);
        goto done;
    }
    text[length] = '\0';

    {
        size_t start = 0;
        size_t end = length;

        while (start < end && isspace((unsigned char)text[start])) {
            start++;
        }
        while (end > start && isspace((unsigned char)text[end - 1])) {
            end--;
        }
        for (size_t i = start; i < end; i++) {
            char symbol[2] = {text[i], '\0'};
            if (!symbol_set_contains(&grammar->terminals, symbol)) {
                fprintf(stderr, "Input for g1 contains unknown terminal '%c'\n",
                        text[i]);
                goto done;
            }
            if (!symbol_list_append(tokens, symbol)) {
                fprintf(stderr, "Unable to store g1 input token\n");
                goto done;
            }
        }
    }
    if (!symbol_list_append(tokens, "$")) {
        fprintf(stderr, "Unable to append end marker to g1 input\n");
        goto done;
    }
    success = true;

done:
    free(text);
    if (fclose(input) != 0) {
        perror(path);
        success = false;
    }
    return success;
}

static bool csv_append_character(char **field, size_t *length,
                                 size_t *capacity, char character)
{
    if (*length == SIZE_MAX ||
        !reserve_array((void **)field, capacity, sizeof(**field),
                       *length + 1)) {
        return false;
    }
    (*field)[(*length)++] = character;
    return true;
}

static bool csv_parse_record(const char *line, SymbolList *fields)
{
    const char *cursor = line;

    for (;;) {
        char *field = NULL;
        size_t length = 0;
        size_t capacity = 0;
        bool valid = true;

        if (*cursor == '"') {
            bool closed = false;
            cursor++;
            while (*cursor != '\0') {
                if (*cursor == '"') {
                    if (cursor[1] == '"') {
                        if (!csv_append_character(&field, &length, &capacity,
                                                  '"')) {
                            valid = false;
                            break;
                        }
                        cursor += 2;
                    } else {
                        cursor++;
                        closed = true;
                        break;
                    }
                } else {
                    if (!csv_append_character(&field, &length, &capacity,
                                              *cursor)) {
                        valid = false;
                        break;
                    }
                    cursor++;
                }
            }
            if (!closed || (*cursor != ',' && *cursor != '\0')) {
                valid = false;
            }
        } else {
            while (*cursor != ',' && *cursor != '\0') {
                if (*cursor == '"' ||
                    !csv_append_character(&field, &length, &capacity,
                                          *cursor)) {
                    valid = false;
                    break;
                }
                cursor++;
            }
        }
        if (!valid ||
            !reserve_array((void **)&field, &capacity, sizeof(*field),
                           length + 1)) {
            free(field);
            return false;
        }
        field[length] = '\0';
        if (!symbol_list_append(fields, field)) {
            free(field);
            return false;
        }
        free(field);

        if (*cursor == '\0') {
            return true;
        }
        cursor++;
    }
}

static bool read_pif_tokens(const char *path, SymbolList *tokens)
{
    FILE *input = fopen(path, "r");
    char *line = NULL;
    size_t line_capacity = 0;
    size_t line_number = 0;
    size_t token_column = SIZE_MAX;
    bool has_line;
    bool success = false;

    if (input == NULL) {
        perror(path);
        return false;
    }
    for (;;) {
        SymbolList fields = {0};
        size_t line_length;

        if (!read_line(input, &line, &line_capacity, &has_line)) {
            fprintf(stderr, "Unable to read PIF file: %s\n", path);
            goto done;
        }
        if (!has_line) {
            break;
        }
        line_number++;
        line_length = strlen(line);
        if (line_length > 0 && line[line_length - 1] == '\r') {
            line[line_length - 1] = '\0';
        }
        if (trim_whitespace(line)[0] == '\0') {
            continue;
        }
        if (!csv_parse_record(line, &fields)) {
            fprintf(stderr, "Malformed CSV record on line %zu\n", line_number);
            symbol_list_free(&fields);
            goto done;
        }
        if (token_column == SIZE_MAX) {
            for (size_t i = 0; i < fields.count; i++) {
                if (strcmp(fields.items[i], "Token/Category") == 0) {
                    token_column = i;
                    break;
                }
            }
            symbol_list_free(&fields);
            if (token_column == SIZE_MAX) {
                fprintf(stderr, "PIF file has no Token/Category column\n");
                goto done;
            }
            continue;
        }
        if (fields.count <= token_column) {
            fprintf(stderr, "PIF row %zu has no Token/Category value\n",
                    line_number);
            symbol_list_free(&fields);
            goto done;
        }
        if (!symbol_list_append(tokens, fields.items[token_column])) {
            fprintf(stderr, "Unable to store PIF token on line %zu\n",
                    line_number);
            symbol_list_free(&fields);
            goto done;
        }
        symbol_list_free(&fields);
    }
    if (ferror(input)) {
        perror(path);
        goto done;
    }
    if (token_column == SIZE_MAX) {
        fprintf(stderr, "PIF file is empty or has no header\n");
        goto done;
    }
    if (!symbol_list_append(tokens, "$")) {
        fprintf(stderr, "Unable to append end marker to PIF tokens\n");
        goto done;
    }
    success = true;

done:
    free(line);
    if (fclose(input) != 0) {
        perror(path);
        success = false;
    }
    return success;
}

static bool production_order_append(ProductionOrder *order,
                                    size_t production_number)
{
    if (order == NULL || production_number == 0 ||
        order->count == SIZE_MAX ||
        !reserve_array((void **)&order->items, &order->capacity,
                       sizeof(*order->items), order->count + 1)) {
        return false;
    }
    order->items[order->count++] = production_number;
    return true;
}

void parse_result_free(ParseResult *result)
{
    if (result == NULL) {
        return;
    }
    free(result->production_order.items);
    parse_tree_free(&result->tree);
    *result = (ParseResult){0};
}

bool parse_tokens(const Grammar *grammar, const ParseTable *table,
                  const SymbolList *tokens, ParseResult *result)
{
    ParseStack stack = {0};
    size_t position = 0;
    const char *start_symbol;

    if (grammar == NULL || table == NULL || tokens == NULL || result == NULL ||
        grammar->productions.count == 0 || tokens->count == 0 ||
        result->tree.nodes != NULL || result->tree.count != 0 ||
        result->production_order.items != NULL ||
        result->production_order.count != 0) {
        fprintf(stderr, "Invalid parser input or output object\n");
        return false;
    }
    start_symbol = grammar->productions.items[0].lhs;
    if (!parse_tree_init(&result->tree, start_symbol) ||
        !parse_stack_push(&stack, "$", -1) ||
        !parse_stack_push(&stack, start_symbol, 1)) {
        fprintf(stderr, "Unable to initialize parser state\n");
        goto failure;
    }

    while (stack.count > 0) {
        ParseStackEntry entry = {0};
        const char *lookahead;

        if (!parse_stack_pop(&stack, &entry)) {
            fprintf(stderr, "Unable to read parser stack\n");
            goto failure;
        }
        if (position >= tokens->count) {
            fprintf(stderr, "Input ended before the parser finished\n");
            free(entry.symbol);
            goto failure;
        }
        lookahead = tokens->items[position];
        if (strcmp(entry.symbol, "$") == 0) {
            if (strcmp(lookahead, "$") != 0) {
                fprintf(stderr, "Unexpected token '%s' after parse\n",
                        lookahead);
                free(entry.symbol);
                goto failure;
            }
            free(entry.symbol);
            break;
        }
        if (symbol_set_contains(&grammar->terminals, entry.symbol)) {
            if (strcmp(entry.symbol, lookahead) != 0) {
                fprintf(stderr, "Expected '%s', found '%s' at token %zu\n",
                        entry.symbol, lookahead, position);
                free(entry.symbol);
                goto failure;
            }
            position++;
            free(entry.symbol);
            continue;
        }
        if (!symbol_set_contains(&grammar->nonterminals, entry.symbol)) {
            fprintf(stderr, "Unknown grammar symbol on stack: %s\n",
                    entry.symbol);
            free(entry.symbol);
            goto failure;
        }
        if (entry.node_index < 1 ||
            (size_t)entry.node_index > result->tree.count) {
            fprintf(stderr, "Invalid parse-tree node index %d\n",
                    entry.node_index);
            free(entry.symbol);
            goto failure;
        }
        {
            int ancestor_index =
                result->tree.nodes[(size_t)entry.node_index - 1].father_index;
            while (ancestor_index >= 1) {
                const ParseTreeNode *ancestor =
                    &result->tree.nodes[(size_t)ancestor_index - 1];
                if (ancestor->expanded &&
                    ancestor->expansion_position == position &&
                    strcmp(ancestor->symbol, entry.symbol) == 0) {
                    fprintf(stderr,
                            "Non-consuming recursive expansion of %s at "
                            "token %zu\n",
                            entry.symbol, position);
                    free(entry.symbol);
                    goto failure;
                }
                ancestor_index = ancestor->father_index;
            }
        }
        {
            const ParseTableEntry *rule =
                parse_table_find(table, entry.symbol, lookahead);
            const Production *production;
            int first_child_index;

            if (rule == NULL) {
                fprintf(stderr,
                        "No parse-table entry for %s with lookahead '%s' "
                        "at token %zu\n",
                        entry.symbol, lookahead, position);
                free(entry.symbol);
                goto failure;
            }
            if (rule->production_number > grammar->productions.count) {
                fprintf(stderr, "Invalid production number %zu in parse table\n",
                        rule->production_number);
                free(entry.symbol);
                goto failure;
            }
            production =
                &grammar->productions.items[rule->production_number - 1];
            if (strcmp(production->lhs, entry.symbol) != 0) {
                fprintf(stderr,
                        "Parse-table rule %zu does not expand %s\n",
                        rule->production_number, entry.symbol);
                free(entry.symbol);
                goto failure;
            }
            if (!production_order_append(&result->production_order,
                                         rule->production_number)) {
                fprintf(stderr, "Unable to store production sequence\n");
                free(entry.symbol);
                goto failure;
            }
            if (!parse_tree_add_children(&result->tree, entry.node_index,
                                         &production->rhs,
                                         &first_child_index)) {
                fprintf(stderr, "Unable to expand parse-tree node %d\n",
                        entry.node_index);
                free(entry.symbol);
                goto failure;
            }
            result->tree.nodes[(size_t)entry.node_index - 1]
                .expansion_position = position;
            for (size_t i = production->rhs.count; i > 0; i--) {
                int child_index = first_child_index + (int)i - 1;
                if (!parse_stack_push(&stack, production->rhs.items[i - 1],
                                      child_index)) {
                    fprintf(stderr, "Unable to push grammar symbol on stack\n");
                    free(entry.symbol);
                    goto failure;
                }
            }
        }
        free(entry.symbol);
    }
    if (position != tokens->count - 1) {
        fprintf(stderr, "Parser stopped before consuming all input tokens\n");
        goto failure;
    }
    parse_stack_free(&stack);
    return true;

failure:
    parse_stack_free(&stack);
    parse_result_free(result);
    return false;
}

static bool write_csv_field(FILE *output, const char *value)
{
    bool quote = strpbrk(value, ",\"\r\n") != NULL;

    if (!quote) {
        return fputs(value, output) >= 0;
    }
    if (fputc('"', output) == EOF) {
        return false;
    }
    for (const char *cursor = value; *cursor != '\0'; cursor++) {
        if (*cursor == '"' && fputc('"', output) == EOF) {
            return false;
        }
        if (fputc(*cursor, output) == EOF) {
            return false;
        }
    }
    return fputc('"', output) != EOF;
}

static bool write_production_csv(const char *path,
                                 const ProductionOrder *order)
{
    FILE *output = fopen(path, "w");
    bool success = false;

    if (output == NULL) {
        perror(path);
        return false;
    }
    if (fprintf(output, "Order,Production Number\n") < 0) {
        goto done;
    }
    for (size_t i = 0; i < order->count; i++) {
        if (fprintf(output, "%zu,%zu\n", i + 1, order->items[i]) < 0) {
            goto done;
        }
    }
    success = !ferror(output);

done:
    if (fclose(output) != 0) {
        perror(path);
        success = false;
    }
    if (!success) {
        fprintf(stderr, "Unable to write production CSV: %s\n", path);
    }
    return success;
}

static bool write_parse_tree_csv(const char *path, const ParseTree *tree)
{
    FILE *output = fopen(path, "w");
    bool success = false;

    if (output == NULL) {
        perror(path);
        return false;
    }
    if (fprintf(output,
                "Index,Symbol,Father Index,Right Sibling Index\n") < 0) {
        goto done;
    }
    for (size_t i = 0; i < tree->count; i++) {
        const ParseTreeNode *node = &tree->nodes[i];
        if (fprintf(output, "%d,", node->index) < 0 ||
            !write_csv_field(output, node->symbol) ||
            fprintf(output, ",%d,%d\n", node->father_index,
                    node->right_sibling_index) < 0) {
            goto done;
        }
    }
    success = !ferror(output);

done:
    if (fclose(output) != 0) {
        perror(path);
        success = false;
    }
    if (!success) {
        fprintf(stderr, "Unable to write parse-tree CSV: %s\n", path);
    }
    return success;
}

static bool write_outputs(const char *output_directory,
                          const char *grammar_name,
                          const ParseResult *result)
{
    char production_path[1200];
    char tree_path[1200];
    int production_length = snprintf(
        production_path, sizeof(production_path), "%s/productions_%s.csv",
        output_directory, grammar_name);
    int tree_length = snprintf(tree_path, sizeof(tree_path),
                               "%s/parse_tree_%s.csv",
                               output_directory, grammar_name);

    if (production_length < 0 ||
        (size_t)production_length >= sizeof(production_path) ||
        tree_length < 0 || (size_t)tree_length >= sizeof(tree_path)) {
        fprintf(stderr, "Output path is too long\n");
        return false;
    }
    return write_production_csv(production_path, &result->production_order) &&
           write_parse_tree_csv(tree_path, &result->tree);
}

int main(int argc, char **argv)
{
    Grammar grammar = {0};
    SymbolSetMap first = {0};
    SymbolSetMap follow = {0};
    ParseTable table = {0};
    SymbolList tokens = {0};
    ParseResult result = {0};
    RunPaths paths = {0};
    const char *grammar_name;
    bool success = false;

    if (argc < 2 || argc > 3 ||
        (strcmp(argv[1], "g1") != 0 && strcmp(argv[1], "g2") != 0 &&
         strcmp(argv[1], "g3") != 0) ||
        (argc == 3 && strcmp(argv[1], "g1") == 0)) {
        fprintf(stderr,
                "Usage: %s <g1|g2|g3> [PIF.csv]\n"
                "  g1 uses input_for_g1.txt; g2/g3 use PIF.csv by default.\n"
                "  For g2 or g3, provide an optional PIF path to test another file.\n",
                argv[0]);
        return EXIT_FAILURE;
    }
    grammar_name = argv[1];
    if (!resolve_run_paths(grammar_name, &paths) ||
        !grammar_read_file(&grammar, paths.grammar_path) ||
        !grammar_compute_first(&grammar, &first) ||
        !grammar_compute_follow(&grammar, &first, &follow) ||
        !grammar_build_parse_table(&grammar, &first, &follow, &table)) {
        goto done;
    }
    if (argc == 3) {
        int input_length = snprintf(paths.input_path, sizeof(paths.input_path),
                                    "%s", argv[2]);
        if (input_length < 0 ||
            (size_t)input_length >= sizeof(paths.input_path)) {
            fprintf(stderr, "Input path is too long\n");
            goto done;
        }
    }
    if (strcmp(grammar_name, "g1") == 0) {
        if (!read_g1_tokens(paths.input_path, &grammar, &tokens)) {
            goto done;
        }
    } else if (!read_pif_tokens(paths.input_path, &tokens)) {
        goto done;
    }
    if (!parse_tokens(&grammar, &table, &tokens, &result) ||
        !write_outputs(paths.output_directory, grammar_name, &result)) {
        goto done;
    }
    printf("Production sequence written to %s/productions_%s.csv\n",
           paths.output_directory, grammar_name);
    printf("Parse tree written to %s/parse_tree_%s.csv\n",
           paths.output_directory, grammar_name);
    success = true;

done:
    symbol_list_free(&tokens);
    parse_result_free(&result);
    parse_table_free(&table);
    symbol_set_map_free(&follow);
    symbol_set_map_free(&first);
    grammar_free(&grammar);
    return success ? EXIT_SUCCESS : EXIT_FAILURE;
}
