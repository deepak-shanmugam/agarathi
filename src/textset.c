/*
 * textset.c
 *
 * created on: 2025-09-13
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

#include "textset.h"

#define INITIAL_C_ARRAY_SIZE 1

// data definition
struct text_set {
    int32_t text_size;
    int32_t c_array_size;
    int32_t c_count;
    char *p_text;
    char **c_text_array;
};


TextSet_ptr 
create_textset(int32_t text_size)
{
    TextSet_ptr set;
    int32_t index;
    // argument check
    if (text_size <= 0) {
        return NULL;
    }
    // allocate memory for text_set
    set = calloc(1, sizeof(*set));
    if (set == NULL) {
        return NULL;
    }
    // initialize variables
    set->text_size = text_size;
    set->c_array_size = INITIAL_C_ARRAY_SIZE;
    set->c_count = 0;
    set->p_text = NULL;
    // allocate memory for C_text_array pointer with the initial size
    set->c_text_array = calloc(set->c_array_size, sizeof(*set->c_text_array));
    if (set->c_text_array == NULL) {
        free_textset(set);
        return NULL;
    }
    for (index = 0; index < set->c_array_size; index++) {
        set->c_text_array[index] = NULL;
    }
    return set;
}

void 
free_textset(TextSet_ptr set)
{
    int32_t index;
    if (set == NULL) {
        return;
    }
    for (index = 0; index < set->c_array_size; index++) {
        free(set->c_text_array[index]);
        set->c_text_array[index] = NULL;
    }
    free(set->c_text_array);
    free(set->p_text);
    set->c_text_array = NULL;
    set->p_text = NULL;
    free(set);
}

int 
set_p_text_in_textset(TextSet_ptr set, const char *text)
{
    if (set == NULL || text == NULL) {
        return -1;
    }
    if (strnlen(text, set->text_size) == set->text_size) {
        return -2;
    }
    if (set->p_text == NULL) {
        set->p_text = calloc(set->text_size, sizeof(*set->p_text));
        if (set->p_text == NULL) {
            return -3;
        }
    }
    strncpy(set->p_text, text, set->text_size);
    set->c_count = 0;
    return 0;
}

int 
add_c_text_in_textset(TextSet_ptr set, const char *text)
{
    void *new_location;
    int32_t index;
    if (set == NULL || text == NULL) {
        return -1;
    }
    if (strnlen(text, set->text_size) == set->text_size) {
        return -2;
    }
    if (set->c_count >= set->c_array_size) {
        new_location = realloc(set->c_text_array, (set->c_array_size * 2) * sizeof(*set->c_text_array));
        if (new_location == NULL) {
            return -3;
        }
        set->c_text_array = new_location;
        for (index = 0; index < set->c_array_size; index++) {
            set->c_text_array[set->c_array_size + index] = NULL;
        }
        set->c_array_size *= 2;
    }
    if (set->c_text_array[set->c_count] == NULL) {
        set->c_text_array[set->c_count] = calloc(set->text_size, sizeof(**set->c_text_array));
        if (set->c_text_array[set->c_count] == NULL) {
            return -4;
        }
    }
    strncpy(set->c_text_array[set->c_count], text, set->text_size);
    set->c_count++;
    return 0;
}

char* 
get_p_text_from_textset(TextSet_ptr set)
{
    if (set == NULL) {
        return NULL;
    }
    return set->p_text;
}

char** 
get_c_text_array_from_textset(TextSet_ptr set)
{
    if (set == NULL) {
        return NULL;
    }
    return set->c_text_array;
}

int32_t 
get_c_count_from_textset(TextSet_ptr set)
{
    if (set == NULL) {
        return 0;
    }
    return set->c_count;
}

void 
print_textset(TextSet_ptr set)
{
    int32_t index;
    if (set == NULL) {
        return;
    }
    printf("%s", set->p_text);
    printf(" - ");
    for (index = 0; index < set->c_count; index++) {
        printf("%s", set->c_text_array[index]);
        if ((index + 1) != set->c_count) {
            printf(", ");
        }
    }
    printf("\n");
}
