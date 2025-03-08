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
#include <inttypes.h>

#include <c_data_structure/list.h>
#include <c_data_structure/arraylist.h>
#include <utf8_tamil/utf8_tamil.h>
#include "agarathi.h"

#define AGARATHI_NAME_LEN 32
#define FILE_NAME_LEN 64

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

static agarathi_ptr allocate_agarathi(const char *name);
static int write_word_into_file(word_ptr word, FILE *file);
static int write_linkage_list_into_file(list_ptr linkage_list, FILE *file);

/* other static functions */
static int compare_word_with_text(const void *word, const void *text);
static int compare_linkage_with_id(const void *linkage, const void *id);
static int is_valid_agarathi_name(const char *name);
static void free_linkage_data(void *linkage);
static void free_word_data(void *word);

/* integerated static functions */
static int32_t store_unique_id_from_linkage_list(list_ptr linkage_list, linked_id *array, int32_t size, int32_t index, int32_t depth);
static int is_linked_id_exist(linked_id *array, int32_t count, int32_t id);


agarathi_ptr
create_agarathi(const char *name)
{
    agarathi_ptr agarathi = allocate_agarathi(name);
    if (agarathi == NULL) {
        return NULL;
    }
    if (add_text_into_agarathi(agarathi, "") < 0) {
        free_agarathi(agarathi);
        return NULL;
    }
    return agarathi;
}

static agarathi_ptr
allocate_agarathi(const char *name)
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

agarathi_ptr
open_agarathi(const char *name)
{
    char file_name[FILE_NAME_LEN] = "folder/";
    if (is_valid_agarathi_name(name) == 0) {
        return NULL;
    }
    strcat(file_name, name);
    strcat(file_name, ".txt");
    puts(file_name);
    /*
     * pending implementation
     */
    return NULL;
}

int
save_agarathi(agarathi_ptr agarathi)
{
    char file_name[FILE_NAME_LEN] = "test/";
    FILE *file;
    word_ptr word;
    int32_t name_length;
    if (agarathi == NULL) {
        return -2;
    }
    strcat(file_name, agarathi->name);
    strcat(file_name, ".txt");
    file = fopen(file_name, "w");
    if (file == NULL) {
        fprintf(stderr,"save: failed to open file!\n");
        return -1;
    }
    name_length = strlen(agarathi->name) + 1;
    fprintf(file, "%" PRId32 " %" PRId32 " ", agarathi->counter, name_length);
    fprintf(file, "%s\n", agarathi->name);
    for (int32_t index = 0; index < agarathi->counter; index++) {
        word = get_data_from_arraylist(agarathi->word_arraylist, index);
        if (write_word_into_file(word, file) != 0) {
            fprintf(stderr, "save: error has occurred!\n");
            fclose(file);
            return -3;
        }
    }
    fclose(file);
    return 0;
}

static int
write_word_into_file(word_ptr word, FILE *file)
{
    int32_t text_length;
    int32_t linked_count;
    linkage_ptr linkage;
    if (word == NULL || file == NULL) {
        fprintf(stderr,"write: argument error!\n");
        return -2;
    }
    text_length = strlen(word->text) + 1;
    fprintf(file, "%" PRId32 " %" PRId32" ", word->id, text_length);
    fprintf(file, "%s\n", word->text);
    if (write_linkage_list_into_file(word->linkage_list, file) != 0) {
        fprintf(stderr,"write: error has occurred!\n");
        return -1;
    }
    return 0;
}

static int
write_linkage_list_into_file(list_ptr linkage_list, FILE *file)
{
    linkage_ptr linkage;
    int32_t linkage_list_count;
    if (linkage_list == NULL || file == NULL) {
        return -1;
    }
    linkage_list_count = count_list(linkage_list);
    fprintf(file, "%" PRId32 " ", linkage_list_count);
    iterate_list_set_head(linkage_list);
    while ((linkage = iterate_list_next(linkage_list)) != NULL) {
        fprintf(file, "%" PRId32 " ", linkage->id);
    }
    fprintf(file, "\n");
    return 0;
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
link_words_in_agarathi(agarathi_ptr agarathi, int32_t first_id, int32_t second_id)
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

/*
 * future optimization might be needed for this function
 * or even a new kind of implementation
 */
int32_t
get_array_of_linked_id(
    agarathi_ptr agarathi,
    int32_t id,
    linked_id *array,
    int32_t size,
    int32_t index,
    int32_t depth)
{
    word_ptr word;
    linkage_ptr linkage;
    if (agarathi == NULL || id < 0 || array == NULL || size <= 0) {
        return index;
    }
    if (index < 0 || index >= size || depth <= 0) {
        return index;
    }
    word = get_data_from_arraylist(agarathi->word_arraylist, id);
    if (word == NULL) {
        return index;
    }
    index = store_unique_id_from_linkage_list(word->linkage_list, array, size, index, depth);
    depth--;
    iterate_list_set_head(word->linkage_list);
    while ((linkage = iterate_list_next(word->linkage_list)) != NULL) {
        index = get_array_of_linked_id(agarathi, linkage->id, array, size, index, depth);
    }
    return index;
}

static int32_t
store_unique_id_from_linkage_list(
    list_ptr linkage_list,
    linked_id *array,
    int32_t size,
    int32_t index,
    int32_t depth)
{
    linkage_ptr linkage;
    iterate_list_set_head(linkage_list);
    while ((linkage = iterate_list_next(linkage_list)) != NULL) {
        if (index >= size) {
            return index;
        }
        if (is_linked_id_exist(array, index, linkage->id)) {
            continue;
        }
        array[index].id = linkage->id;
        array[index].depth = depth;
        index++;
    }
    return index;
}

static int
is_linked_id_exist(linked_id *array, int32_t count, int32_t id)
{
    if (array == NULL || count <= 0 || id < 0) {
        return 0;
    }
    for (int32_t index = 0; index < count; index++) {
        if (array[index].id == id) {
            return 1;
        }
    }
    return 0;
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
