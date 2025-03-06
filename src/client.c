/*
 * client.c
 */

#include <stdio.h>

#include "agarathi.h"
#include "agarathi_interface.h"

#define BUFFER_LEN 1024

static int test_agarathi();
static int test_agarathi_interface();

int
main(void)
{
    test_agarathi_interface();
    return 0;
}

static int
test_agarathi_interface()
{
    char buffer[BUFFER_LEN];
    content_ptr content;
    puts("test agarathi interface...");
    content = create_content();
    if (content == NULL) {
        puts("content creation failed!\n");
        return 1;
    }
    if (init_agarathi_interface() != 0) {
        puts("agarathi interface init failed!\n");
        free_content(content);
        return 1;
    }
    /* perform command repeatedly */
    puts("");
    while (fgets(buffer, BUFFER_LEN, stdin) != NULL) {
        printf("return: %d\n", perform_agarathi_command(buffer, content, GENERAL));
        printf("message: %s\n", get_content_text(content));
        puts("");
    }
    destroy_agarathi_interface();
    free_content(content);
    puts("successfully tested agarathi_interface!");
    return 0;
}

static int
test_agarathi()
{
    int32_t id;
    agarathi_ptr agarathi;
    char *text[] = {"hello", "welcome", "amma", "வணக்கம்", "வணக்கம்", NULL};
    puts("test agarathi...");
    /* creation */
    agarathi = create_agarathi("agarathi");
    if (agarathi == NULL) {
        printf("agarathi creation failed!\n");
        return 1;
    }
    /* insertion */
    for (int index = 0; text[index] != NULL; index++) {
        if ((id = add_text_into_agarathi(agarathi, text[index])) < 0) {
            printf("word insertion failed for : %s\n", text[index]);
        } else {
            printf("successfully added! id = %d, word: %s\n", id, text[index]);
        }
    }
    /* get data based on id */
    id = 3;
    printf("id: %d, text: %s\n", id, get_text_from_agarathi(agarathi, id));
    /* free agarathi */
    free_agarathi(agarathi);
    puts("successfully tested agarathi!");
    return 0;
}
