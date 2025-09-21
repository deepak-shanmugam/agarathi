/*
 * main.c
 *
 * created on: 2025-09-10
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#include <stdio.h>
#include <string.h>

#include "agarathi_interface.h"
#include "agarathi.h"
#include "textset.h"
#include "word.h"

int test_word();
int test_agarathi_write();
int test_agarathi_read();
int test_textset();
int test_agarathi_interface();

static void free_textset_data(void *data);
static void reset_textset_list(list_ptr set_list);
static void show_textset_list(list_ptr set_list);


int 
main()
{
    //return test_word();
    //return test_agarathi_write();
    //return test_agarathi_read();
    //return test_textset();
    return test_agarathi_interface();
}

int 
test_word()
{
    Word_ptr word_one = create_word(1, "son");
    Word_ptr word_two = create_word(2, "daughter");
    Word_ptr word_three = create_word(3, "mother");
    Word_ptr word_four = create_word(4, "father");
    Word_ptr word_five = create_word(5, "place");
    if (word_one == NULL || word_two == NULL || 
        word_three == NULL || word_four == NULL || 
        word_five == NULL) {
        return 1;
    }
    printf("words create successfully\n");
    link_words(word_three, word_one);
    link_words(word_three, word_two);
    link_words(word_four, word_one);
    link_words(word_four, word_two);
    link_words(word_five, word_one);
    link_words(word_five, word_two);
    link_words(word_five, word_three);
    link_words(word_five, word_four);
    printf("words linked successfully\n");
    print_word_info(word_one);
    print_word_info(word_two);
    print_word_info(word_three);
    print_word_info(word_four);
    print_word_info(word_five);
    free_word(word_one);
    free_word(word_two);
    free_word(word_three);
    free_word(word_four);
    free_word(word_five);
    printf("exit\n");
    return 0;
}

int 
test_agarathi_write()
{
    char* parent_text[4] = {
        "one",
        "two",
        "zero",
        NULL
    };
    char* child_text[5] = {
        "three",
        "four",
        "five",
        "six",
        NULL
    };
    char* another_text[5] = {
        "two",
        "zero",
        NULL
    };
    new_agarathi("test.txt");
    add_related_texts_into_agarathi(parent_text[0], child_text, 4);
    add_related_texts_into_agarathi(parent_text[1], child_text, 3);
    add_related_texts_into_agarathi(parent_text[2], child_text, 2);
    add_related_texts_into_agarathi(parent_text[0], another_text, 2);
    print_agarathi_info();
    save_agarathi();
    destroy_agarathi();
    return 0;
}

int 
test_agarathi_read()
{
    int return_value;
    list_ptr set_list;
    if ((set_list = create_list()) == NULL) {
        return 1;
    }
    return_value = open_agarathi("test.txt");
    printf("open->return_value: %d\n", return_value);
    printf("\n");
    // core search
    reset_textset_list(set_list);
    if (search_text_in_agarathi("one", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    reset_textset_list(set_list);
    if (search_text_in_agarathi("two", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    
    reset_textset_list(set_list);
    if (search_text_in_agarathi("zero", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    // other search
    reset_textset_list(set_list);
    if (search_text_in_agarathi("three", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    reset_textset_list(set_list);
    if (search_text_in_agarathi("four", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    reset_textset_list(set_list);
    if (search_text_in_agarathi("five", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    reset_textset_list(set_list);
    if (search_text_in_agarathi("six", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    reset_textset_list(set_list);
    if (search_text_in_agarathi("hundred", set_list) == 0) {
        show_textset_list(set_list);
        printf("\n");
    }
    // free resources
    free_list(set_list, free_textset_data);
    destroy_agarathi();
    return 0;
}

int 
test_textset()
{
    TextSet_ptr set;
    set = create_textset(MAX_WORD_TEXT_SIZE);
    // first set
    set_p_text_in_textset(set, "mother");
    add_c_text_in_textset(set, "amma");
    add_c_text_in_textset(set, "thaai");
    // second set
    set_p_text_in_textset(set, "one");
    add_c_text_in_textset(set, "onru");
    add_c_text_in_textset(set, "ek");
    add_c_text_in_textset(set, "onnu");
    add_c_text_in_textset(set, "single");
    add_c_text_in_textset(set, "unit");
    print_textset(set);
    free_textset(set);
    return 0;
}

static void 
free_textset_data(void *data)
{
    free_textset((TextSet_ptr)data);
}

static void 
reset_textset_list(list_ptr set_list)
{
    TextSet_ptr set;
    if (set_list == NULL) {
        return;
    }
    iterate_list_set_head(set_list);
    while ((set = iterate_list_next(set_list)) != NULL) {
        set_p_text_in_textset(set, "");
    }
}

static void 
show_textset_list(list_ptr set_list)
{
    TextSet_ptr set;
    if (set_list == NULL) {
        return;
    }
    iterate_list_set_head(set_list);
    while ((set = iterate_list_next(set_list)) != NULL) {
        if (strcmp(get_p_text_from_textset(set), "") == 0) {
            continue;
        }
        print_textset(set);
    }
}

int 
test_agarathi_interface()
{
    char file_name[MAX_FILE_NAME_SIZE];
    int return_value;
    init_agarathi_interface();
    while (1) {
        if (get_agarathi_file_name(file_name, MAX_FILE_NAME_SIZE) == 0) {
            if (is_agarathi_modified()) {
                printf("*");
            }
            printf("%s ", file_name);
        }
        printf(">> ");
        if (get_command_string(stdin) != 0) {
            break;
        }
        return_value = perform_command();
        if (return_value < 0) {
            printf("error in perform command!\nreturn value: %d\n", return_value);
            continue;
        }
        if (return_value > 0) {
            printf("command failed!\nreturn value: %d\n", return_value);
        }
    }
    printf("\n");
    destroy_agarathi_interface();
    return 0;
}
