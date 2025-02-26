/*
 * agarathi.c
 *
 * created on: 2025-02-26
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <c_data_structure/list.h>
#include <c_data_structure/arraylist.h>
#include <utf8_tamil/utf8_tamil.h>
#include "agarathi.h"

#define AGARATHI_NAME_LEN 32
#define MAX_LINKAGE_DEPTH 2

typedef struct word* word_ptr;
typedef struct linkage* linkage_ptr;


struct agarathi {
    int32_t    saved;
    int32_t    counter;
    a_list_ptr word_arraylist;
    char       name[AGARATHI_NAME_LEN];
};

struct word {
    int32_t  id;
    char     *text;
    list_ptr linkage_list;
};

struct linkage {
    int32_t id;
};

/* core static functions */
static word_ptr create_word(int32_t id, const char *text);
static void free_word(word_ptr word);
static linkage_ptr create_linkage(int32_t id);
static void free_linkage(linkage_ptr linkage);

/* other static functions */
static int compare_word_with_text(const void *word, const void *text);
static int compare_linkage_with_id(const void *linkage, const void *id);
static int is_valid_agarathi_name(const char *name);
static void free_linkage_data(void *linkage);
static void free_word_data(void *word);


agarathi_ptr
create_agarathi(const char *name)
{
    agarathi_ptr agarathi;
    if (is_valid_agarathi_name(name) == 0) {
        return NULL;
    }
    agarathi = calloc(1, sizeof(*agarathi));
    if (agarathi == NULL) {
        return NULL;
    }
    agarathi->word_arraylist = create_arraylist();
    if (agarathi->word_arraylist == NULL) {
        free_agarathi(agarathi);
        return NULL;
    }
    strncpy(agarathi->name, name, AGARATHI_NAME_LEN);
    agarathi->name[AGARATHI_NAME_LEN - 1] = '\0';
    agarathi->counter = 0;
    agarathi->saved = 0;
    if (add_text_into_agarathi(agarathi, "") < 0) {
        free_agarathi(agarathi);
        return NULL;
    }
    return agarathi;
}

void
free_agarathi(agarathi_ptr agarathi)
{
    if (agarathi == NULL) {
        return;
    }
    free_arraylist(agarathi->word_arraylist, free_word_data);
    agarathi->word_arraylist = NULL;
    free(agarathi);
}

int32_t
add_text_into_agarathi(agarathi_ptr agarathi, const char *text)
{
    int32_t search_id;
    word_ptr word;
    if (agarathi == NULL || text == NULL) {
        return -2;
    }
    /*
     * pending: validate text
     */
    search_id = search_text_in_agarathi(agarathi, text);
    if (search_id >= 0) {
        return search_id;
    }
    word = create_word(agarathi->counter, text);
    if (word == NULL) {
        return -1;
    }
    if (add_into_arraylist(agarathi->word_arraylist, (void *)word) == NULL) {
        free_word(word);
        return -3;
    }
    agarathi->counter++;
    agarathi->saved = 0;
    return word->id;
}

int
link_words(agarathi_ptr agarathi, int32_t first_id, int32_t second_id)
{
    word_ptr f_word, s_word;
    linkage_ptr f_linkage, s_linkage;
    if (agarathi == NULL || first_id < 0 || second_id < 0) {
        return -2;
    }
    f_word = get_data_from_arraylist(agarathi->word_arraylist, first_id);
    s_word = get_data_from_arraylist(agarathi->word_arraylist, second_id);
    if (f_word == NULL || s_word == NULL) {
        return -1;
    }
    if (search_list(f_word->linkage_list, &s_word->id, compare_linkage_with_id) == NULL) {
        f_linkage = create_linkage(s_word->id);
        if (f_linkage == NULL) {
            return -3;
        }
        if (add_into_list(f_word->linkage_list, f_linkage) == NULL) {
            free_linkage(f_linkage);
            return -3;
        }
    }
    if (search_list(s_word->linkage_list, &f_word->id, compare_linkage_with_id) == NULL) {
        s_linkage = create_linkage(f_word->id);
        if (s_linkage == NULL) {
            /*
             * decide later: remove the first_word linkage
             */
            return -4;
        }
        if (add_into_list(s_word->linkage_list, s_linkage) == NULL) {
            /*
             * decide later: remove the first_word linkage
             */
            free_linkage(s_linkage);
            return -4;
        }
    }
    return 0;
}

int32_t
search_text_in_agarathi(agarathi_ptr agarathi, const char *text)
{
    word_ptr word;
    if (agarathi == NULL || text == NULL) {
        return -2;
    }
    word = search_arraylist(agarathi->word_arraylist, (void *)text, compare_word_with_text);
    if (word == NULL) {
        return -1;
    }
    return word->id;
}

char*
get_text_from_agarathi(agarathi_ptr agarathi, int32_t id)
{
    word_ptr word;
    if (agarathi == NULL || id < 0) {
        return NULL;
    }
    word = get_data_from_arraylist(agarathi->word_arraylist, id);
    if (word == NULL) {
        return NULL;
    }
    return word->text;
}

void
get_linked_text_id(agarathi_ptr agarathi, int32_t id)
{
    if (agarathi == NULL || id < 0) {
        return;
    }
    /*
     * pending implementation
     */
}


/* core static functions */
static word_ptr
create_word(int32_t id, const char *text)
{
    int32_t length;
    word_ptr word;
    if (id < 0 || text == NULL) {
        return NULL;
    }
    word = calloc(1, sizeof(*word));
    if (word == NULL) {
        return NULL;
    }
    length = strlen(text);
    word->text = calloc(length + 1, sizeof(*word->text));
    word->linkage_list = create_list();
    if (word->text == NULL || word->linkage_list == NULL) {
        free_word(word);
        return NULL;
    }
    strncpy(word->text, text, length);
    word->text[length] = '\0';
    word->id = id;
    return word;
}

static void
free_word(word_ptr word)
{
    if (word == NULL) {
        return;
    }
    free(word->text);
    free_list(word->linkage_list, free_linkage_data);
    word->text = NULL;
    word->linkage_list = NULL;
    free(word);
}

static linkage_ptr
create_linkage(int32_t id)
{
    linkage_ptr linkage;
    if (id < 0) {
        return NULL;
    }
    linkage = calloc(1, sizeof(*linkage));
    if (linkage == NULL) {
        return NULL;
    }
    linkage->id = id;
    return linkage;
}

static void
free_linkage(linkage_ptr linkage)
{
    if (linkage == NULL) {
        return;
    }
    free(linkage);
}


/* other static functions */
static int
compare_word_with_text(const void *word, const void *text)
{
    if (word == NULL || text == NULL) {
        return -1;
    }
    return utf8_compare_tamil(((word_ptr)word)->text, (char *)text);
}

static int
compare_linkage_with_id(const void *linkage, const void *id)
{
    if (linkage == NULL || id == NULL) {
        return -1;
    }
    if (((linkage_ptr)linkage)->id < *((int32_t *)id)) {
        return -1;
    }
    if (((linkage_ptr)linkage)->id > *((int32_t *)id)) {
        return 1;
    }
    return 0;
}

static int
is_valid_agarathi_name(const char *name)
{
    if (name == NULL) {
        return 0;
    }
    for (int index = 0; name[index] != '\0'; index++) {
        if (index >= (AGARATHI_NAME_LEN - 1)) {
            return 0;
        }
        /*
         * future changes: restrict the letters if needed
         */
    }
    return 1;
}

static void
free_word_data(void *word)
{
    free_word((word_ptr)word);
}

static void
free_linkage_data(void *linkage)
{
    free_linkage((linkage_ptr)linkage);
}
