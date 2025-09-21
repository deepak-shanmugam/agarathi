/*
 * agarathi.c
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

#include "agarathi.h"
#include "word.h"
#include "textset.h"
#include "c_data_structure/list.h"
#include "c_data_structure/arraylist.h"

// type definition
typedef struct agarathi* Agarathi_ptr;

struct agarathi {
    int32_t counter;
    int32_t modified;
    a_list_ptr word_list;
    char file_name[MAX_FILE_NAME_SIZE];
};

// static functions
static Agarathi_ptr create_agarathi(char *file_name);
static void free_agarathi(Agarathi_ptr agarathi);

static int32_t add_text_into_agarathi(Agarathi_ptr agarathi, char *text);
static Word_ptr get_word_by_text_from_agarathi(Agarathi_ptr agarathi, char *text);

static int read_agarathi_from_file(Agarathi_ptr agarathi, FILE *fp);
static int write_agarathi_into_file(Agarathi_ptr agarathi, FILE *fp);

static void free_word_data(void *data);
static int compare_word_data_with_text(const void *data, const void *text);

static int fill_textset_using_word(Word_ptr word, TextSet_ptr set);

// static variables
static Agarathi_ptr agarathi = NULL;


int 
new_agarathi(char *file_name)
{
    FILE *fp;
    if (agarathi != NULL) {
        return -1;
    }
    if (is_valid_agarathi_filename(file_name) == 0) {
        return -2;
    }
    fp = fopen(file_name, "r");
    if (fp != NULL) {
        fclose(fp);
        return -3;
    }
    agarathi = create_agarathi(file_name);
    if (agarathi == NULL) {
        return -4;
    }
    if (add_related_texts_into_agarathi("", NULL, 0) != 0) {
        destroy_agarathi();
        return -5;
    }
    return 0;
}

int 
open_agarathi(char *file_name)
{
    FILE *fp;
    if (agarathi != NULL) {
        return -1;
    }
    if (is_valid_agarathi_filename(file_name) == 0) {
        return -2;
    }
    agarathi = create_agarathi(file_name);
    if (agarathi == NULL) {
        return -3;
    }
    fp = fopen(file_name, "r");
    if (fp == NULL) {
        destroy_agarathi();
        return -4;
    }
    if (read_agarathi_from_file(agarathi, fp) != 0) {
        destroy_agarathi();
        fclose(fp);
        return -5;
    }
    fclose(fp);
    return 0;
}

int
save_agarathi()
{
    FILE *fp;
    if (agarathi == NULL) {
        return -1;
    }
    if (agarathi->modified == 0) {
        return 1;
    }
    fp = fopen(agarathi->file_name, "w");
    if (fp == NULL) {
        return -2;
    }
    if (write_agarathi_into_file(agarathi, fp) != 0) {
        fclose(fp);
        return -3;
    }
    agarathi->modified = 0;
    fclose(fp);
    return 0;
}

void 
destroy_agarathi()
{
    if (agarathi == NULL) {
        return;
    }
    free_agarathi(agarathi);
    agarathi = NULL;
}

int 
add_related_texts_into_agarathi(char *p_text, char **c_text_array, int c_count)
{
    Word_ptr p_word, c_word;
    int32_t p_id, c_id;
    int index, error_count;
    if (agarathi == NULL) {
        return -3;
    }
    if (p_text == NULL || c_count < 0) {
        return -2;
    }
    p_word = get_word_by_text_from_agarathi(agarathi, p_text);
    if (p_word == NULL) {
        p_id = add_text_into_agarathi(agarathi, p_text);
        if (p_id < 0) {
            return -1;
        }
        p_word = get_data_from_arraylist(agarathi->word_list, p_id);
    }
    if (c_text_array == NULL || c_count == 0) {
        return 0;
    }
    error_count = 0;
    for (index = 0; index < c_count; index++) {
        c_word = get_word_by_text_from_agarathi(agarathi, c_text_array[index]);
        if (c_word == NULL) {
            c_id = add_text_into_agarathi(agarathi, c_text_array[index]);
            if (c_id < 0) {
                error_count++;
                continue;
            }
            c_word = get_data_from_arraylist(agarathi->word_list, c_id);
        }
        if (get_word_id(p_word) == 0 || get_word_id(c_word) == 0) {
            continue;
        }
        if ((p_word != c_word) && link_words(p_word, c_word) == 0) {
            agarathi->modified = 1;
        }
    }
    return error_count;
}

void 
print_agarathi_info()
{
    Word_ptr word;
    int32_t index;
    if (agarathi == NULL) {
        return;
    }
    printf("\n");
    printf("Agarathi info\n");
    printf("modified: %" PRId32 "\n", agarathi->modified);
    printf("counter: %" PRId32 "\n", agarathi->counter);
    printf("file_name: %s\n", agarathi->file_name);
    printf("\n");
    for (index = 0; index < agarathi->counter; index++) {
        word = get_data_from_arraylist(agarathi->word_list, index);
        print_word_info(word);
        printf("\n");
    }
}

int
search_text_in_agarathi(char *text, list_ptr set_list)
{
    Word_ptr s_word, p_word;
    TextSet_ptr set;
    int32_t id;
    if (agarathi == NULL) {
        return -1;
    }
    if (text == NULL || set_list == NULL) {
        return -2;
    }
    // check if the 'search word' is existing or not
    if ((s_word = get_word_by_text_from_agarathi(agarathi, text)) == NULL) {
        return 1;
    }
    // start from beginning of the set_list
    iterate_list_set_head(set_list);
    // check if the first set exists in the set_list, if not, then create and add into list
    if ((set = iterate_list_next(set_list)) == NULL) {
        if ((set = create_textset(MAX_WORD_TEXT_SIZE)) == NULL) {
            return -3;
        }
        if (add_into_list(set_list, set) == NULL) {
            free_textset(set);
            return -4;
        }
    }
    // fill the result set for the 'searched word'
    if (fill_textset_using_word(s_word, set) != 0) {
        return -5;
    }
    // start from the beginning of the parent word list of 'searched word'
    iterate_set_parent_head_in_word(s_word);
    // get the 'id' of each parent word of 'searched word' and then process it
    while((id = iterate_next_parent_in_word(s_word)) > 0) {
        // check if the next set exists in the list, if not, then create and add into list
        if ((set = iterate_list_next(set_list)) == NULL) {
            if ((set = create_textset(MAX_WORD_TEXT_SIZE)) == NULL) {
                return -6;
            }
            if (add_into_list(set_list, set) == NULL) {
                free_textset(set);
                return -7;
            }
        }
        // get the 'parent word' of the 'searched word' using the id and then fill the result set
        p_word = get_data_from_arraylist(agarathi->word_list, id);
        if (fill_textset_using_word(p_word, set) != 0) {
            return -8;
        }
    }
    return 0;
}

int 
is_agarathi_created()
{
    if (agarathi == NULL) {
        return 0;
    }
    return 1;
}

int 
get_agarathi_file_name(char *name, int size)
{
    if (agarathi == NULL) {
        return -1;
    }
    if (name == NULL || size < MAX_FILE_NAME_SIZE) {
        return -2;
    }
    strncpy(name, agarathi->file_name, MAX_FILE_NAME_SIZE);
    return 0;
}

int 
is_agarathi_modified()
{
    if (agarathi == NULL) {
        return 0;
    }
    return agarathi->modified;
}

int32_t
get_wordcount_from_agarathi()
{
    if (agarathi == NULL) {
        return 0;
    }
    return count_arraylist(agarathi->word_list);
}

int 
is_valid_agarathi_filename(const char *file_name)
{
    int dot_reached;
    if (file_name == NULL) {
        return 0;
    }
    dot_reached = 0;
    for (int index = 0; index < MAX_FILE_NAME_SIZE && file_name[index] != '\0'; index++) {
        if (index == (MAX_FILE_NAME_SIZE - 1)) {
            return 0;
        }
        if (file_name[index] >= 'a' && file_name[index] <= 'z') {
            continue;
        }
        if (file_name[index] == '.') {
            dot_reached = 1;
            if (strcmp(&file_name[index], ".txt") == 0) {
                break;
            }
        }
        return 0;
    }
    return (dot_reached == 0) ? 0 : 1;
}


static Agarathi_ptr create_agarathi(char *file_name)
{
    Agarathi_ptr agarathi;
    if (is_valid_agarathi_filename(file_name) == 0) {
        return NULL;
    }
    agarathi = calloc(1, sizeof(*agarathi));
    if (agarathi == NULL) {
        return NULL;
    }
    agarathi->word_list = create_arraylist();
    if (agarathi->word_list == NULL) {
        free_agarathi(agarathi);
        return NULL;
    }
    strncpy(agarathi->file_name, file_name, MAX_FILE_NAME_SIZE - 1);
    agarathi->file_name[MAX_FILE_NAME_SIZE - 1] = '\0';
    agarathi->counter = 0;
    agarathi->modified = 0;
    return agarathi;
}

static void free_agarathi(Agarathi_ptr agarathi)
{
    if (agarathi == NULL) {
        return;
    }
    free_arraylist(agarathi->word_list, free_word_data);
    agarathi->word_list = NULL;
    free(agarathi);
}

static int32_t 
add_text_into_agarathi(Agarathi_ptr agarathi, char *text)
{
    Word_ptr word;
    if (agarathi == NULL || text == NULL) {
        return -1;
    }
    word = create_word(agarathi->counter, text);
    if (word == NULL) {
        return -2;
    }
    if (add_into_arraylist(agarathi->word_list, word) == NULL) {
        free_word(word);
        return -3;
    }
    agarathi->counter++;
    agarathi->modified = 1;
    return get_word_id(word);
}

static Word_ptr
get_word_by_text_from_agarathi(Agarathi_ptr agarathi, char *text)
{
    if (agarathi == NULL || text == NULL) {
        return NULL;
    }
    return search_arraylist(agarathi->word_list, text, compare_word_data_with_text);
}

static int 
read_agarathi_from_file(Agarathi_ptr agarathi, FILE *fp)
{
    Word_ptr word;
    int32_t count;
    if (agarathi == NULL || fp == NULL) {
        return -1;
    }
    if (fscanf(fp, "%" SCNd32 " %" SCNd32 " ", &agarathi->counter, &count) != 2) {
        return -2;
    }
    if (count >= MAX_FILE_NAME_SIZE) {
        return -3;
    }
    if (fgets(agarathi->file_name, (count + 1), fp) == NULL) {
        return -2;
    }
    count = 0;
    while ((word = read_word_from_file(fp)) != NULL) {
        if (add_into_arraylist(agarathi->word_list, word) == NULL) {
            return -3;
        }
        if (get_word_id(word) != count) {
            return -4;
        }
        count++;
    }
    if (count != agarathi->counter) {
        return -5;
    }
    return 0;
}

static int 
write_agarathi_into_file(Agarathi_ptr agarathi, FILE *fp)
{
    Word_ptr word;
    int32_t count, index;
    if (agarathi == NULL || fp == NULL) {
        return -1;
    }
    count = strnlen(agarathi->file_name, MAX_FILE_NAME_SIZE);
    fprintf(fp, "%" PRId32 " %" PRId32 " %s\n"
        , agarathi->counter
        , count
        , agarathi->file_name);
    index = 0;
    while ((word = get_data_from_arraylist(agarathi->word_list, index)) != NULL) {
        if (write_word_into_file(word, fp) != 0) {
            return -2;
        }
        index++;
    }
    return 0;
}

static void 
free_word_data(void *data)
{
    free_word((Word_ptr)data);
}

static int 
compare_word_data_with_text(const void *data, const void *text)
{
    return compare_word_with_text((Word_ptr)data, (char *)text);
}

static int
fill_textset_using_word(Word_ptr word, TextSet_ptr set)
{
    int32_t id;
    Word_ptr c_word;
    if (word == NULL || set == NULL || agarathi == NULL) {
        return -1;
    }
    if (set_p_text_in_textset(set, get_word_text(word)) != 0) {
        return -2;
    }
    iterate_set_child_head_in_word(word);
    while ((id = iterate_next_child_in_word(word)) > 0) {
        c_word = get_data_from_arraylist(agarathi->word_list, id);
        if (add_c_text_in_textset(set, get_word_text(c_word)) != 0) {
            return -3;
        }
    }
    return 0;
}
