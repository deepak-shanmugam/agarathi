/*
 * agarathi_interface.h
 *
 * created on: 2025-09-13
 *     author: deepaks
 *
 * copyright (C) 2025 Deepak Shanmugam
 */

#ifndef AGARATHI_INTERFACE_H
#define AGARATHI_INTERFACE_H

int init_agarathi_interface();
void destroy_agarathi_interface();
int get_command_string(FILE *fin);
int perform_command();

#endif
