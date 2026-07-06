// SPDX-FileCopyrightText: 2026 Itcor (TheItcor)
// SPDX-License-Identifier: BSD-3-Clause

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "errors.h"
#include "globals.h"
#include "io.h"

// Command structure
typedef struct {
    char cmd;                       // first char in command 'j', 'k'
    void (*func)(char*);
} Command;

// Commands
void cmd_(){}

void cmd_quit(){
    exit(0);
}

void cmd_change_line(int number_line){
    /* Change current_line */
    if (number_line > line_count || number_line <= 0) {
        err_unknown_line();
        return;
    }

    current_line = number_line;
}

void cmd_up(char *args){
    /* Change current_line to head of file */
    if (args[0] != '\0') {
        int number = atoi(args);
        current_line -= number;
    } else {
        current_line--;
    }

    if (current_line < 1) current_line = 1;
}

void cmd_down(char *args){
    /* Change current_line to ground of file */
    if (args[0] != '\0') {
        int number = atoi(args);
        current_line += number;
    } else {
        current_line++;
    }

    if (current_line > line_count) current_line = line_count;
}

void cmd_insert(char *args){
    /* Input text before the current line */

    if (args[0] != '\0') {
        int number = atoi(args);
        if (number <= 0) number = 1; // to stay within the limits
        current_line = number;
    }

    short max_lines = 1024;
    short max_line_len = 512;
    char lines_input[max_lines][max_line_len];
    int count = 0;

    while (count < max_lines) {
        if (fgets(lines_input[count], max_line_len, stdin) == NULL) {
            break;
        }

        lines_input[count][strcspn(lines_input[count], "\n")] = '\0';

        if (strcmp(lines_input[count], "i//") == 0) {
            break;
        }

        count++;
    }

    int insert_pos = current_line - 1;

    // Shifting existing lines
    for (int i = line_count - 1; i >= insert_pos; i--) {
        lines[i + count] = lines[i];
    }

    // Copy new lines
    for (int i = 0; i < count; i++) {
        lines[insert_pos + i] = strdup(lines_input[i]);
    }

    line_count += count;
}

void cmd_append(char *args){
    /* Input text after the current line */

    if (args[0] != '\0') {
        int number = atoi(args);
        if (number <= 0) number = 1; // to stay within the limits
        current_line = number;
    }

    short max_lines = 1024;
    short max_line_len = 512;
    char lines_input[max_lines][max_line_len];
    int count = 0;

    while (count < max_lines) {
        if (fgets(lines_input[count], max_line_len, stdin) == NULL) {
            break;
        }

        lines_input[count][strcspn(lines_input[count], "\n")] = '\0';

        if (strcmp(lines_input[count], "a//") == 0) {
            break;
        }

        count++;
    }

    int insert_pos = current_line;

    // Shifting existing lines
    for (int i = line_count - 1; i >= insert_pos; i--) {
        lines[i + count] = lines[i];
    }

    // Copy new lines
    for (int i = 0; i < count; i++) {
        lines[insert_pos + i] = strdup(lines_input[i]);
    }

    line_count += count;
}

void cmd_change(char *args){
//    if (args[0] != '\0') {
//        int number = atoi(args);
//        if (number <= 0) {
//            err_unknown_line();
//            return;
//        } // to stay within the limits
//        current_line = number;
//    }

    free(lines[current_line - 1]);
    lines[current_line - 1] = strdup(args);
}

void cmd_write(char *args){
    FILE *file = fopen(file_path, "w");
    if (!file) {
        err_cannot_open_file(file_path);
        return;
    }

    for (int i = 0; i < line_count; i++) {
        fprintf(file, "%s\n", lines[i]);
    }

    fclose(file);

    if (args[0] == 'q') {
        cmd_quit();
    }
}

void cmd_help(){
    /* Prints all commands in Edpie*/
    printf(
        "Edpie - commands:\n"
        "{arg} - argument for command\n"
        "{*arg} - optional argument\n\n"
        "q - quit\n"
        "w - write in file\n"
        "wq - write in file & quit\n"
        "{num} - jump on line №{num}\n"
        "j{*num} - jump {num} lines down\n"
        "k{*num} - jump {num} lines up\n"
        "c {text} - change current line\n"
        "i{*num} - insert text. After entering, write \"i\\\\\" on separate line\n"
        "a{*num} - append text. After entering, write \"a\\\\\" on separate line\n"
        "p{*num} - print lines.\n\n"
    );

}

void cmd_shell(char *args){
    /* Execute shell commands*/
    system(args);
}

void cmd_print(char *args){
    /* Prints lines from file. Needs if print_default = 0 */

    if (args[0] != '\0') {
        int number = atoi(args);
        if (number <= 0) number = 1; // to stay within the limits
        line_output(number);
    } else {
        line_output(current_line);
    }
}

void cmd_delete(char *args){
    /* Deletes line */
    if (args[0] != '\0') {
        int number = atoi(args);
        if (number <= 0) number = 1; // to stay within the limits
        current_line = number;
    }

    if (line_count == 0) {
        err_unknown_line();
        return;
    }

    int target = current_line;

    if (args[0] != '\0') {
        target = atoi(args);
        if (target <= 0 || target > line_count) {
            err_unknown_line();
            return;
        }
    }

    int idx = target - 1;  // 0-based

    free(lines[idx]);
    memmove(&lines[idx], &lines[idx + 1],
    (line_count - idx - 1) * sizeof(char*));
    line_count--;

    if (current_line > line_count) current_line = line_count;
}

void cmd_undo(){}
void cmd_redo(){}
void cmd_show_history(){}

Command commands[] = {
    {'q', cmd_quit},
    {'k', cmd_up},
    {'j', cmd_down},
    {'i', cmd_insert},
    {'a', cmd_append},
    {'c', cmd_change},
    {'w', cmd_write},
    {'h', cmd_help},
    {'!', cmd_shell},
    {'p', cmd_print},
    {'d', cmd_delete},
    {0, NULL}
};


void execute_cmd(char *input) {
    if (isdigit(input[0])) {
        int number_line = atoi(input);
        cmd_change_line(number_line);
        return;
    }

    char cmd = tolower((unsigned char)input[0]); // register doesn't matter
    char *args = input + 1;

    while (*args == ' ') args++;

    for (int i = 0; commands[i].cmd != 0; i++) {
        if (commands[i].cmd == cmd) {
            commands[i].func(args);
            return;
        }
    }
    err_unknown_cmd();
}
