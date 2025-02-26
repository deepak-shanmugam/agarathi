/*
 * client.c
 */

#include <stdio.h>

#include "agarathi.h"

static int test_agarathi();

int
main(void)
{
    test_agarathi();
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
