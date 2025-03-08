/*
 * agarathi_interface.h
 *
 * created on: 2025-02-27
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef AGARATHI_INTERFACE_H
#define AGARATHI_INTERFACE_H

typedef struct message_content* content_ptr;

typedef enum {
    ADMIN,
    AUTHORIZED,
    GENERAL,
    UNKNOWN
} AgarathiUserType;


int init_agarathi_interface();
void destroy_agarathi_interface();

int perform_agarathi_command(const char *command, content_ptr content, AgarathiUserType user);

content_ptr create_content();
void free_content(content_ptr content);

char* get_content_text(content_ptr content);
void clear_content(content_ptr content);

#endif
