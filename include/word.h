/*
 * word.h
 *
 * created on: 2025-09-10
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef WORD_H
#define WORD_H

#include <stdint.h>

#define MAX_WORD_TEXT_SIZE 64

// type definitions
typedef struct word* Word_ptr;


Word_ptr create_word(int32_t id, const char *text);
void free_word(Word_ptr word);

int32_t get_word_id(Word_ptr word);
const char* get_word_text(Word_ptr word);

int compare_word_with_text(Word_ptr word, char *text);

int link_words(Word_ptr p_word, Word_ptr c_word);

Word_ptr read_word_from_file(FILE *fp);
int write_word_into_file(Word_ptr word, FILE *fp);

void print_word_info(Word_ptr word);

void iterate_set_parent_head_in_word(Word_ptr word);
void iterate_set_child_head_in_word(Word_ptr word);
int32_t iterate_next_parent_in_word(Word_ptr word);
int32_t iterate_next_child_in_word(Word_ptr word);

#endif
