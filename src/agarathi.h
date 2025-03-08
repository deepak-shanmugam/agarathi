/*
 * agarathi.h
 *
 * created on: 2025-02-26
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef AGARATHI_H
#define AGARATHI_H

#include <stdint.h>

/* type definitions */
typedef struct agarathi* agarathi_ptr;

typedef struct {
    int32_t id;
    int32_t depth;
} linked_id;


agarathi_ptr create_agarathi(const char *name);
void free_agarathi(agarathi_ptr agarathi);

int32_t add_text_into_agarathi(agarathi_ptr agarathi, const char *text);
int link_words_in_agarathi(agarathi_ptr agarathi, int32_t first_id, int32_t second_id);

int32_t search_text_in_agarathi(agarathi_ptr agarathi, const char *text);
char* get_text_from_agarathi(agarathi_ptr agarathi, int32_t id);

agarathi_ptr open_agarathi(const char *name);
int save_agarathi(agarathi_ptr agarathi);

/* pending implementation */
int32_t get_array_of_linked_id(
    agarathi_ptr agarathi,
    int32_t id,
    linked_id *array,
    int32_t size,
    int32_t index,
    int32_t depth);

/*
 * pending items:
 * 1. open_agarathi
 * 2. save_agarathi
 */

#endif
