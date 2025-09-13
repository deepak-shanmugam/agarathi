/*
 * textset.h
 *
 * created on: 2025-09-13
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef TEXTSET_H
#define TEXTSET_H

#include <stdint.h>

// type definitions
typedef struct text_set* TextSet_ptr;


TextSet_ptr create_textset(int32_t text_size);
void free_textset(TextSet_ptr set);

char* get_p_text_from_textset(TextSet_ptr set);
char** get_c_text_array_from_textset(TextSet_ptr set);
int32_t get_c_count_from_textset(TextSet_ptr set);

int set_p_text_in_textset(TextSet_ptr set, const char *text);
int add_c_text_in_textset(TextSet_ptr set, const char *text);

void print_textset(TextSet_ptr set);

#endif
