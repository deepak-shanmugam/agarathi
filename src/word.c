/*
 * word.c
 *
 * created on: 2025-09-10
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

#include "word.h"
#include "c_data_structure/list.h"

// type definitions
typedef struct linkage* Linkage_ptr;

struct word {
    int32_t id;
    int32_t is_invalid;
    list_ptr p_linkage_list;
    list_ptr c_linkage_list;
    char *text;
};

struct linkage {
    int32_t id;
};

// static functions
static Linkage_ptr create_linkage(int32_t id);
static void free_linkage(Linkage_ptr linkage);
static void free_linkage_data(void *data);
static int compare_linkage_with_id(Linkage_ptr linkage, int32_t id);
static int compare_linkage_data_with_id(const void *data, const void *id);
static Linkage_ptr read_linkage_from_file(FILE *fp);
static int write_linkage_into_file(Linkage_ptr linkage, FILE *fp);


Word_ptr 
create_word(int id, const char *text)
{
    Word_ptr word;
    int text_length;
    if (id < 0 || text == NULL) {
        return NULL;
    }
    text_length = strnlen(text, MAX_WORD_TEXT_SIZE);
    if (text_length == MAX_WORD_TEXT_SIZE) {
        return NULL;
    }
    word = calloc(1, sizeof(*word));
    if (word == NULL) {
        return NULL;
    }
    word->text = calloc(text_length + 1, sizeof(*word->text));
    word->p_linkage_list = create_list();
    word->c_linkage_list = create_list();
    if (word->text == NULL || word->p_linkage_list == NULL || word->c_linkage_list == NULL) {
        free_word(word);
        return NULL;
    }
    strncpy(word->text, text, text_length);
    word->text[text_length] = '\0';
    word->id = id;
    word->is_invalid = 0;
    return word;
}

void 
free_word(Word_ptr word)
{
    if (word == NULL) {
        return;
    }
    free(word->text);
    free_list(word->p_linkage_list, free_linkage_data);
    free_list(word->c_linkage_list, free_linkage_data);
    word->text = NULL;
    word->p_linkage_list = NULL;
    word->c_linkage_list = NULL;
    free(word);
}

int32_t 
get_word_id(Word_ptr word)
{
    if (word == NULL) {
        return -1;
    }
    return word->id;
}

const char* 
get_word_text(Word_ptr word)
{
    if (word == NULL) {
        return NULL;
    }
    return word->text;
}

int 
compare_word_with_text(Word_ptr word, char *text)
{
    if (word == NULL) {
        return -1;
    }
    /*
     * future implementation:
     * 1. use the UTF-8 string comparison function
     */
    return strncmp(word->text, text, MAX_WORD_TEXT_SIZE);
}

int 
link_words(Word_ptr p_word, Word_ptr c_word)
{
    Linkage_ptr p_linkage, c_linkage;
    if (p_word == NULL || c_word == NULL) {
        return -1;
    }
    if (search_list(p_word->c_linkage_list, &c_word->id, compare_linkage_data_with_id) == NULL) {
        c_linkage = create_linkage(c_word->id);
        if (c_linkage == NULL) {
            return -2;
        }
        if (add_into_list(p_word->c_linkage_list, c_linkage) == NULL) {
            free_linkage(c_linkage);
            return -3;
        }
    }
    if (search_list(c_word->p_linkage_list, &p_word->id, compare_linkage_data_with_id) == NULL) {
        p_linkage = create_linkage(p_word->id);
        if (p_linkage == NULL) {
            remove_from_list (p_word->c_linkage_list, &c_word->id, compare_linkage_data_with_id, free_linkage_data);
            return -4;
        }
        if (add_into_list(c_word->p_linkage_list, p_linkage) == NULL) {
            free_linkage(p_linkage);
            remove_from_list (p_word->c_linkage_list, &c_word->id, compare_linkage_data_with_id, free_linkage_data);
            return -5;
        }
    }
    return 0;
}

Word_ptr 
read_word_from_file(FILE *fp)
{
    Word_ptr word;
    Linkage_ptr linkage;
    int32_t count, index;
    // argument check
    if (fp == NULL) {
        return NULL;
    }
    // get word->text string length in 'count'
    if (fscanf(fp, "%" SCNd32 " ", &count) != 1) {
        return NULL;
    }
    if (count >= MAX_WORD_TEXT_SIZE) {
        return NULL;
    }
    // word object creation
    word = calloc(1, sizeof(*word));
    if (word == NULL) {
        return NULL;
    }
    word->text = calloc((count + 1), sizeof(*word->text));
    if (word->text == NULL) {
        free(word);
        return NULL;
    }
    word->p_linkage_list = create_list();
    word->c_linkage_list = create_list();
    if (word->p_linkage_list == NULL || word->c_linkage_list == NULL) {
        free_word(word);
        return NULL;
    }
    // get word->text
    if (fgets(word->text, (count + 1), fp) == NULL) {
        free_word(word);
        return NULL;
    }
    // get word->id, word->is_invalid
    if (fscanf(fp, "%" SCNd32 " %" SCNd32 " ", &word->id, &word->is_invalid) != 2) {
        free_word(word);
        return NULL;
    }
    // get the 'count' of word->p_linkage_list
    if (fscanf(fp, "%" SCNd32 " ", &count) != 1) {
        free_word(word);
        return NULL;
    }
    // get word->p_linkage_list
    for (index = 0; index < count; index++) {
        linkage = read_linkage_from_file(fp);
        if (add_into_list(word->p_linkage_list, linkage) == NULL) {
            free_word(word);
            return NULL;
        }
    }
    // get the 'count' of word->c_linkage_list
    if (fscanf(fp, "%" SCNd32 " ", &count) != 1) {
        free_word(word);
        return NULL;
    }
    // get word->c_linkage_list
    for (index = 0; index < count; index++) {
        linkage = read_linkage_from_file(fp);
        if (add_into_list(word->c_linkage_list, linkage) == NULL) {
            free_word(word);
            return NULL;
        }
    }
    return word;
}

int 
write_word_into_file(Word_ptr word, FILE *fp)
{
    Linkage_ptr linkage;
    int32_t count;
    // argument check
    if (word == NULL || fp == NULL) {
        return -1;
    }
    // put the 'count' of and the word->text
    count = strnlen(word->text, MAX_WORD_TEXT_SIZE);
    fprintf(fp, "%" PRId32 " %s\n", count, word->text);
    // put the word->id, word->is_invalid
    fprintf(fp, "%" PRId32 " %" PRId32 " ", word->id, word->is_invalid);
    // put the 'count' of word->p_linkage_list
    count = count_list(word->p_linkage_list);
    fprintf(fp, "%" PRId32 " ", count);
    // put the word->p_linkage_list
    iterate_list_set_head(word->p_linkage_list);
    while ((linkage = iterate_list_next(word->p_linkage_list)) != NULL) {
        write_linkage_into_file(linkage, fp);
    }
    // put the 'count' of word->c_linkage_list
    count = count_list(word->c_linkage_list);
    fprintf(fp, "%" PRId32 " ", count);
    // put the word->c_linkage_list
    iterate_list_set_head(word->c_linkage_list);
    while ((linkage = iterate_list_next(word->c_linkage_list)) != NULL) {
        write_linkage_into_file(linkage, fp);
    }
    fprintf(fp, "\n");
    return 0;
}

void 
print_word_info(Word_ptr word)
{
    Linkage_ptr linkage;
    if (word == NULL) {
        return;
    }
    printf("id: %" PRId32 "\n", word->id);
    printf("text: %s\n", word->text);
    printf("parent_ids: ");
    iterate_list_set_head(word->p_linkage_list);
    while((linkage = iterate_list_next(word->p_linkage_list)) != NULL) {
        printf("%" PRId32 ", ", linkage->id);
    }
    printf("\n");
    printf("child_ids: ");
    iterate_list_set_head(word->c_linkage_list);
    while((linkage = iterate_list_next(word->c_linkage_list)) != NULL) {
        printf("%" PRId32 ", ", linkage->id);
    }
    printf("\n");
    printf("is invalid: %" PRId32 "\n", word->is_invalid);
}

void 
iterate_set_parent_head_in_word(Word_ptr word)
{
    if (word == NULL) {
        return;
    }
    iterate_list_set_head(word->p_linkage_list);
}

void 
iterate_set_child_head_in_word(Word_ptr word)
{
    if (word == NULL) {
        return;
    }
    iterate_list_set_head(word->c_linkage_list);
}

int32_t 
iterate_next_parent_in_word(Word_ptr word)
{
    Linkage_ptr linkage;
    if (word == NULL) {
        return -1;
    }
    linkage = iterate_list_next(word->p_linkage_list);
    if (linkage == NULL) {
        return -2;
    }
    return linkage->id;
}

int32_t 
iterate_next_child_in_word(Word_ptr word)
{
    Linkage_ptr linkage;
    if (word == NULL) {
        return -1;
    }
    linkage = iterate_list_next(word->c_linkage_list);
    if (linkage == NULL) {
        return -2;
    }
    return linkage->id;
}


// static functions
static Linkage_ptr 
create_linkage(int32_t id)
{
    Linkage_ptr linkage = calloc(1, sizeof(*linkage));
    if (linkage == NULL) {
        return NULL;
    }
    linkage->id = id;
    return linkage;
}

static void 
free_linkage(Linkage_ptr linkage)
{
    if (linkage == NULL) {
        return;
    }
    free(linkage);
}

static void 
free_linkage_data(void *data)
{
    free_linkage((Linkage_ptr)data);
}

static int 
compare_linkage_with_id(Linkage_ptr linkage, int32_t id)
{
    if (linkage == NULL || (linkage->id < id)) {
        return -1;
    }
    if (linkage->id > id) {
        return 1;
    }
    return 0;
}

static int 
compare_linkage_data_with_id(const void *data, const void *id)
{
    return compare_linkage_with_id((Linkage_ptr)data, *((int32_t *)id));
}

static Linkage_ptr
read_linkage_from_file(FILE *fp)
{
    Linkage_ptr linkage;
    int32_t id;
    if (fp == NULL) {
        return NULL;
    }
    if (fscanf(fp, "%" SCNd32 " ", &id) != 1) {
        return NULL;
    }
    linkage = create_linkage(id);
    return linkage;
}

static int
write_linkage_into_file(Linkage_ptr linkage, FILE *fp)
{
    if (linkage == NULL || fp == NULL) {
        return -1;
    }
    fprintf(fp, "%" PRId32 " ", linkage->id);
    return 0;
}
