/*
 * agarathi_interface.c
 *
 * created on: 2025-02-27
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "agarathi.h"
#include "agarathi_interface.h"
#include <token_handler/token_handler.h>

#define CONTENT_TEXT_SIZE 8192
#define TOKEN_HANDLER_SIZE 8192
#define MAX_TOKEN 4096

/* message_content to hold the command result in text format */
struct message_content {
    char *text;
    int32_t size;
    int32_t index;
};

/* command string to function mapper */
typedef struct {
    char *command;
    int (*cmd_function)(content_ptr content, AgarathiUserType user);
} CommandFunctionMapper;

/* static functions */
static int create_wrapper(content_ptr content, AgarathiUserType user);
static int open_wrapper(content_ptr content, AgarathiUserType user);
static int add_wrapper(content_ptr content, AgarathiUserType user);
static int search_wrapper(content_ptr content, AgarathiUserType user);
static int save_wrapper(content_ptr content, AgarathiUserType user);
static int close_wrapper(content_ptr content, AgarathiUserType user);

static int add_token_words(content_ptr content, int offset);
static int link_token_words(content_ptr content);

static int get_search_result(content_ptr content, int offset);
static int add_search_result_into_content(linked_id *array, int32_t count, int32_t source_id, content_ptr content);

static int append_text_into_content(content_ptr content, const char *text);
static void clear_token_id_array();

/* global static variables */
static agarathi_ptr agarathi = NULL;
static token_handler tok_handler = NULL;
static int32_t *token_id_array = NULL;

static CommandFunctionMapper mapper[] = {
    {"ஆக்கு", create_wrapper},
    {"திற"  , open_wrapper},
    {"சேர்"   , add_wrapper},
    {"தேடு" , search_wrapper},
    {"சேமி"  , save_wrapper},
    {"மூடு" , close_wrapper},
    {"create" , create_wrapper},
    {"open"   , open_wrapper},
    {"add"    , add_wrapper},
    {"search" , search_wrapper},
    {"save"   , save_wrapper},
    {"close"  , close_wrapper},
    {NULL     , NULL}
};


int
init_agarathi_interface()
{
    if (tok_handler != NULL || token_id_array != NULL) {
        fprintf(stdout,"agarathi_interface already initiated!\n");
        return 1;
    }
    tok_handler = create_token_handler(TOKEN_HANDLER_SIZE, MAX_TOKEN);
    token_id_array = calloc(MAX_TOKEN, sizeof(*token_id_array));
    if (tok_handler == NULL || token_id_array == NULL) {
        destroy_agarathi_interface();
        return -1;
    }
    return 0;
}

void
destroy_agarathi_interface()
{
    free_agarathi(agarathi);
    free_token_handler(tok_handler);
    free(token_id_array);
    agarathi = NULL;
    tok_handler = NULL;
    token_id_array = NULL;
}

int
perform_agarathi_command(const char *command, content_ptr content, AgarathiUserType user)
{
    char *cmd_name;
    if (command == NULL || content == NULL) {
        return -2;
    }
    if (tok_handler == NULL) {
        return -3;
    }
    if (set_token_handler(tok_handler, command) <= 0) {
        return -4;
    }
    cmd_name = get_token_from_handler(tok_handler, 0);
    if (cmd_name == NULL) {
        return -5;
    }
    clear_content(content);
    for (int index = 0; mapper[index].command != NULL; index++) {
        if (strcmp(mapper[index].command, cmd_name) == 0) {
            return mapper[index].cmd_function(content, user);
        }
    }
    return -1;
}

content_ptr
create_content()
{
    content_ptr content = calloc(1, sizeof(*content));
    if (content == NULL) {
        return NULL;
    }
    content->text = calloc(CONTENT_TEXT_SIZE, sizeof(*(content->text)));
    if (content->text == NULL) {
        free_content(content);
        return NULL;
    }
    content->size = CONTENT_TEXT_SIZE;
    content->index = 0;
    return content;
}

void
free_content(content_ptr content)
{
    if (content == NULL) {
        return;
    }
    free(content->text);
    content->text = NULL;
    free(content);
}

char*
get_content_text(content_ptr content)
{
    if (content == NULL) {
        return NULL;
    }
    return content->text;
}

void
clear_content(content_ptr content)
{
    if (content == NULL || content->text == NULL) {
        return;
    }
    memset(content->text, 0, content->size);
    content->index = 0;
}

static int
create_wrapper(content_ptr content, AgarathiUserType user)
{
    if (agarathi != NULL) {
        append_text_into_content(content, "agarathi already opened!\n");
        return 2;
    }
    if (get_token_from_handler(tok_handler, 1) == NULL) {
        append_text_into_content(content, "missing arguments!\n");
        return 3;
    }
    agarathi = create_agarathi(get_token_from_handler(tok_handler, 1));
    if (agarathi == NULL) {
        append_text_into_content(content, "agarathi creation failed!\n");
        return 1;
    }
    append_text_into_content(content, "agarathi created successfully!\n");
    return 0;
}

static int
open_wrapper(content_ptr content, AgarathiUserType user)
{
    if (agarathi != NULL) {
        append_text_into_content(content, "agarathi already opened!\n");
        return 2;
    }
    agarathi = open_agarathi(get_token_from_handler(tok_handler, 1));
    if (agarathi == NULL) {
        append_text_into_content(content, "failed to open agarathi!\n");
        return 1;
    }
    append_text_into_content(content, "agarathi opened successfully!\n");
    return 0;
}

static int
add_wrapper(content_ptr content, AgarathiUserType user)
{
    int add_error, link_error;
    if (agarathi == NULL) {
        append_text_into_content(content, "agarathi is not opened!\n");
        return 2;
    }
    clear_token_id_array();
    if (get_token_from_handler(tok_handler, 1) == NULL) {
        append_text_into_content(content, "missing arguments!\n");
        return 3;
    }
    add_error = add_token_words(content, 1);
    link_error = link_token_words(content);
    if (add_error || link_error) {
        append_text_into_content(content, "you can try again to solve the error!\n");
        return 1;
    }
    append_text_into_content(content, "successfully added all words!\n");
    return 0;
}

/*
 * to add words present in the token_handler
 *
 * Note: offset indicates the no.of initial tokens to be ignored
 * 1. if offset is 1, only the first token will be ignored (as first token might be a command)
 * 2. if offset is 0, then nothings will be ignored
 */
static int
add_token_words(content_ptr content, int offset)
{
    int array_index = 0;
    int error_count = 0;
    int32_t word_id;
    char *word_text;
    for (int index = 0 + offset; index < MAX_TOKEN; index++) {
        word_text = get_token_from_handler(tok_handler, index);
        if (word_text == NULL) {
            break;
        }
        word_id = add_text_into_agarathi(agarathi, word_text);
        if (word_id <= 0) {
            error_count++;
            continue;
        }
        token_id_array[array_index] = word_id;
        array_index++;
    }
    if (error_count) {
        append_text_into_content(content, "error occurred while adding words!\n");
    }
    return error_count;
}

/*
 * to link all the word_id present in the token_id_array
 */
static int
link_token_words(content_ptr content)
{
    int error_count = 0;
    for (int f_index = 0; f_index < MAX_TOKEN; f_index++) {
        if (token_id_array[f_index] <= 0) {
            break;
        }
        for (int s_index = f_index + 1; s_index < MAX_TOKEN; s_index++) {
            if (token_id_array[s_index] <= 0) {
                break;
            }
            if (link_words_in_agarathi(agarathi, token_id_array[f_index], token_id_array[s_index]) != 0) {
                error_count++;
                continue;
            }
        }
    }
    if (error_count) {
        append_text_into_content(content, "error occurred while linking words!\n");
    }
    return error_count;
}

static int
search_wrapper(content_ptr content, AgarathiUserType user)
{
    if (agarathi == NULL) {
        append_text_into_content(content, "agarathi is not opened!\n");
        return 2;
    }
    if (get_search_result(content, 1) != 0) {
        return 1;
    }
    return 0;
}

static int
get_search_result(content_ptr content, int offset)
{
    linked_id *linked_id_array;
    int32_t array_count = 0;
    int32_t array_size = 256; /* currently setting max to 256 */
    int32_t word_id;
    char *word_text;
    word_text = get_token_from_handler(tok_handler, 0 + offset);
    if (agarathi == NULL) {
        append_text_into_content(content, "agarathi is not opened!\n");
        return 2;
    }
    if (word_text == NULL) {
        append_text_into_content(content, "missing arguments!\n");
        return 3;
    }
    word_id = search_text_in_agarathi(agarathi, word_text);
    if (word_id <= 0) {
        append_text_into_content(content, "search word not found!\n");
        return 1;
    }
    linked_id_array = calloc(array_size, sizeof(*linked_id_array));
    if (linked_id_array == NULL) {
        append_text_into_content(content, "memory allocation error!\n");
        return 4;
    }
    array_count = get_array_of_linked_id(agarathi, word_id, linked_id_array, array_size, 0, 2);
    if (array_count < 0) {
        append_text_into_content(content, "error occurred while getting linked words!\n");
        free(linked_id_array);
        return 5;
    }
    add_search_result_into_content(linked_id_array, array_count, word_id, content);
    free(linked_id_array);
    return 0;
}

static int
add_search_result_into_content(linked_id *array, int32_t count, int32_t source_id, content_ptr content)
{
    char *word_text;
    for (int index = 0; index < count; index++) {
        if (array[index].id == source_id) {
            continue;
        }
        if (index != 0) {
            if (append_text_into_content(content, ", ") != 0) {
                break;
            }
        }
        word_text = get_text_from_agarathi(agarathi, array[index].id);
        if (word_text == NULL) {
            continue;
        }
        if (append_text_into_content(content, word_text) != 0) {
            break;
        }
    }
    if (strcmp(content->text, "") == 0) {
        append_text_into_content(content, ".");
    }
    return 0;
}

static int
save_wrapper(content_ptr content, AgarathiUserType user)
{
    if (agarathi == NULL) {
        append_text_into_content(content, "agarathi is not opened!\n");
        return 2;
    }
    if (save_agarathi(agarathi) != 0) {
        append_text_into_content(content, "failed to save agarathi!\n");
        return 1;
    }
    append_text_into_content(content, "successfully saved agarathi!\n");
    return 0;
}

static int
close_wrapper(content_ptr content, AgarathiUserType user)
{
    if (agarathi == NULL) {
        append_text_into_content(content, "agarathi is not opened!\n");
        return 1;
    }
    /*
     * pending: save implementation
     */
    append_text_into_content(content, "agarathi closed successfully!\n");
    free_agarathi(agarathi);
    agarathi = NULL;
    return 0;
}


static int
append_text_into_content(content_ptr content, const char *text)
{
    int length;
    if (content == NULL || text == NULL) {
        return -2;
    }
    if (content->index >= (content->size - 1)) {
        return -1;
    }
    length = strlen(text);
    strncpy(content->text + content->index, text, (content->size - 1 - content->index));
    content->index += length;
    content->text[content->index] = '\0';
    return 0;
}

static void
clear_token_id_array()
{
    if (token_id_array == NULL) {
        return;
    }
    memset(token_id_array, 0, MAX_TOKEN * sizeof(*token_id_array));
}
