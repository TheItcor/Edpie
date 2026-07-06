// SPDX-FileCopyrightText: 2026 Itcor (TheItcor)
// SPDX-License-Identifier: BSD-3-Clause

#ifndef COMMANDS_H
#define COMMANDS_H

typedef struct {
    char cmd;
    void (*func)(char*);
} Command;

extern Command commands[];

void execute_cmd(char *input);

void cmd_quit(char *args);
void cmd_up(char *args);
void cmd_down(char *args);
void cmd_change_line(int number_line);
void cmd_insert(char *args);
void cmd_append(char *args);
void cmd_change(char *args);
void cmd_write(char *args);
void cmd_undo(char *args);
void cmd_redo(char *args);
void cmd_print(char *args);
void cmd_delete(char *args);
void cmd_shell(char *args);
void cmd_show_history(char *args);

#endif
