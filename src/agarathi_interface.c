/*
 * agarathi_interface.h
 *
 * created on: 2025-09-13
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <inttypes.h>

#include "agarathi_interface.h"
#include "agarathi.h"
#include "textset.h"
#include "c_data_structure/list.h"

#define STRING_SIZE 512

// function pointer type definition
typedef int (*Interface_fn)();

// structure of command to function mapper
struct command_mapper {
    char *command;
    Interface_fn command_fn;
};

// core static functions
static int new_wrapper();
static int open_wrapper();
static int close_wrapper();
static int save_wrapper();
static int add_wrapper();
static int search_wrapper();
static int upload_wrapper();
static int info_wrapper();

// other static functions
static int set_token_values();
static int increase_token_size();
static int add_token_strings_into_agarathi(int starting_position);
static void reset_token_values();
static void free_textset_data(void *data);
static void reset_textset_list(list_ptr set_list);
static void show_textset_list(list_ptr set_list);

// static variables
static char *string = NULL;
static char **token = NULL;
static int string_length = 0;
static int token_size = 0;
static list_ptr result_list = NULL;

// command to function mapping
static struct command_mapper cmd_map[] = {
    {"new", new_wrapper},
    {"open", open_wrapper},
    {"close", close_wrapper},
    {"save", save_wrapper},
    {"add", add_wrapper},
    {"search", search_wrapper},
    {"upload", upload_wrapper},
    {"info", info_wrapper},
    {NULL, NULL}
};


int 
init_agarathi_interface()
{
    if (string != NULL) {
        return -1;
    }
    string = calloc(STRING_SIZE, sizeof(*string));
    result_list = create_list();
    if (string == NULL || result_list == NULL) {
        destroy_agarathi_interface();
        return -2;
    }
    return 0;
}

void 
destroy_agarathi_interface()
{
    free(string);
    free(token);
    free_list(result_list, free_textset_data);
    string = NULL;
    token = NULL;
    result_list = NULL;
    string_length = 0;
    token_size = 0;
}

int 
get_command_string(FILE *fin)
{
    if (fin == NULL) {
        return -1;
    }
    if (string == NULL) {
        return -2;
    }
    if (fgets(string, STRING_SIZE, fin) == NULL) {
        return 1;
    }
    return 0;
}

int 
perform_command()
{
    int index, token_count;
    if (string == NULL) {
        return -1;
    }
    if ((token_count = set_token_values()) < 0) {
        return -2;
    }
    if (token_count == 0) {
        return 0;
    }
    if (token == NULL) {
        return -4;
    }
    for (index = 0; cmd_map[index].command != NULL; index++) {
        if (strcmp(cmd_map[index].command, token[0]) == 0) {
            return cmd_map[index].command_fn();
        }
    }
    return -3;
}

static int 
new_wrapper()
{
    if (token_size < 2 || token[1] == NULL) {
        return 1;
    }
    if (new_agarathi(token[1]) != 0) {
        return 2;
    }
    return 0;
}

static int 
open_wrapper()
{
    if (token_size < 2 || token[1] == NULL) {
        return 1;
    }
    if (open_agarathi(token[1]) != 0) {
        return 2;
    }
    return 0;
}

static int 
close_wrapper()
{
    destroy_agarathi();
    return 0;
}

static int 
save_wrapper()
{
    if (save_agarathi() != 0) {
        return 1;
    }
    return 0;
}

static int 
add_wrapper()
{
    int starting_position = 1;
    if (token_size < 2 || token[starting_position] == NULL) {
        return 1;
    }
    if (add_token_strings_into_agarathi(starting_position) != 0) {
        return 2;
    }
    return 0;
}

static int 
search_wrapper()
{
    if (token_size < 2 || token[1] == NULL) {
        return 1;
    }
    reset_textset_list(result_list);
    if (search_text_in_agarathi(token[1], result_list) < 0) {
        return 2;
    }
    show_textset_list(result_list);
    printf("\n");
    return 0;
}

static int 
upload_wrapper()
{
    FILE *fp;
    int token_count;
    fp = fopen("upload.txt", "r");
    if (fp == NULL) {
        return 1;
    }
    // reusing the same static variables named 'string' and 'token' 
    while (get_command_string(fp) == 0) {
        if ((token_count = set_token_values()) < 0) {
            fclose(fp);
            return 2;
        }
        if (token_count == 0) {
            continue;
        }
        if (add_token_strings_into_agarathi(0) != 0) {
            fclose(fp);
            return 3;
        }
    }
    fclose(fp);
    return 0;
}

static int
info_wrapper()
{
    if (is_agarathi_created() == 0) {
        return 0;
    }
    printf("word count: %" PRId32 "\n", get_wordcount_from_agarathi());
    return 0;
}


static int 
set_token_values()
{
    int index, token_count, token_found, inside_quote;
    if (string == NULL) {
        return -1;
    }
    if ((string_length = strnlen(string, STRING_SIZE)) == STRING_SIZE) {
        return -2;
    }
    if (string[string_length - 1] != '\n') {
        return -3;
    }
    reset_token_values();
    token_count = 0;
    token_found = 0;
    inside_quote = 0;
    for (index = 0; index < string_length; index++) {
        if (isspace(string[index]) && !inside_quote) {
            if (token_found) {
                string[index] = '\0';
                token_found = 0;
            }
            continue;
        }
        if (string[index] == '\"' && !inside_quote) {
            inside_quote = 1;
            if (token_found) {
                string[index] = '\0';
                token_found = 0;
            }
            continue;
        }
        if (string[index] == '\"' && inside_quote) {
            inside_quote = 0;
            string[index] = '\0';
            if (!token_found) {
                token_found = 1;
                if (token_count >= token_size) {
                    if (increase_token_size() != 0) {
                        return -4;
                    }
                }
                token[token_count] = &string[index];
                token_count++;
            }
            token_found = 0;
            continue;
        }
        if (token_found) {
            continue;
        }
        token_found = 1;
        if (token_count >= token_size) {
            if (increase_token_size() != 0) {
                return -4;
            }
        }
        token[token_count] = &string[index];
        token_count++;
    }
    if (inside_quote) {
        return -5;
    }
    return token_count;
}

static int 
increase_token_size()
{
    void *new_location;
    int index;
    if (token == NULL) {
        token = calloc(1, sizeof(*token));
        if (token == NULL) {
            return -1;
        }
        token[0] = NULL;
        token_size = 1;
        return 0;
    }
    new_location = realloc(token, (token_size * 2) * sizeof(*token));
    if (new_location == NULL) {
        return -2;
    }
    token = new_location;
    for (index = 0; index < token_size; index++) {
        token[token_size + index] = NULL;
    }
    token_size *= 2;
    return 0;
}

static int 
add_token_strings_into_agarathi(int starting_position)
{
    char **c_text_array;
    int index, token_count, c_count;
    if (token == NULL) {
        return -1;
    }
    token_count = 0;
    for (index = 0; (starting_position + index) < token_size; index++) {
        if (token[starting_position + index] == NULL) {
            break;
        }
        token_count++;
    }
    if (token_count <= 0) {
        return -2;
    }
    c_text_array = NULL;
    c_count = 0;
    if (token_count > 1) {
        c_text_array = &token[starting_position + 1];
        c_count = token_count - 1;
    }
    if (add_related_texts_into_agarathi(token[starting_position], c_text_array, c_count) != 0) {
        return -3;
    }
    return 0;
}

static void 
reset_token_values()
{
    int index;
    if (token == NULL) {
        return;
    }
    for (index = 0; index < token_size; index++) {
        token[index] = NULL;
    }
}

static void 
free_textset_data(void *data)
{
    free_textset((TextSet_ptr)data);
}

static void 
reset_textset_list(list_ptr set_list)
{
    TextSet_ptr set;
    if (set_list == NULL) {
        return;
    }
    iterate_list_set_head(set_list);
    while ((set = iterate_list_next(set_list)) != NULL) {
        set_p_text_in_textset(set, "");
    }
}

static void 
show_textset_list(list_ptr set_list)
{
    TextSet_ptr set;
    if (set_list == NULL) {
        return;
    }
    iterate_list_set_head(set_list);
    while ((set = iterate_list_next(set_list)) != NULL) {
        if (strcmp(get_p_text_from_textset(set), "") == 0) {
            continue;
        }
        print_textset(set);
    }
}
