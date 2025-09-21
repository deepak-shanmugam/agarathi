/*
 * agarathi.h
 *
 * created on: 2025-09-10
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef AGARATHI_H
#define AGARATHI_H

#include <stdint.h>
#include "c_data_structure/list.h"

#define MAX_FILE_NAME_SIZE 32


int new_agarathi(char *file_name);

int open_agarathi(char *file_name);

int save_agarathi();

void destroy_agarathi();

int add_related_texts_into_agarathi(char *p_text, char **c_text_array, int c_count);

void print_agarathi_info();

int search_text_in_agarathi(char *text, list_ptr set_list);

int is_agarathi_created();

int get_agarathi_file_name(char *name, int size);

int is_agarathi_modified();

int get_wordcount_from_agarathi();

int is_valid_agarathi_filename(const char *file_name);

#endif
