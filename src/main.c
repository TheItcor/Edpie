/* ================================= Edpie =================================

Edpie - a tiny linear interactive editor with friendly cli.
"easy as pie."

Version:         0.2 "Confucius"
Started:         26.06.2026

Author:          Itcor (TheItcor)
License:
Main repository: codeberg.org/Itcor/edpie
Github-mirror:   github.com/TheItcor/

Written from scratch in C (musl).
Suggestions and corrections will be extremely welcome.
*/

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "errors.h"


// Global vars:
int current_line = 1;
char *lines[10000];   // max quantity of lines
int line_count = 0;

// Сonfig vars:
int side_lines = 2;
short print_default = 1;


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
        return;
    }

    current_line--;
}

void cmd_down(char *args){
    /* Change current_line to ground of file */
    if (args[0] != '\0') {
        int number = atoi(args);
        current_line += number;
        return;
    }

    current_line++;
}

void cmd_insert(char *args){}
void cmd_append(char *args){}
void cmd_change(char *args){}
void cmd_write(char *args){}
void cmd_undo(){}
void cmd_redo(){}
void cmd_print(char *args){}
void cmd_delete(char *args){}
void cmd_shell(char *args){}

Command commands[] = {
    {'q', cmd_quit},
    {'k', cmd_up},
    {'j', cmd_down},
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



char* user_input() {
    /* User's input */
    static char input_buf[256];
    printf("> ");
    fflush(stdout);
    if (!fgets(input_buf, sizeof(input_buf), stdin)) { printf("buffer overload"); }
    input_buf[strcspn(input_buf, "\n")] = '\0';

    return input_buf;
    printf("\n");
}


void show_above(int n) {
    /* Function for print lines below current line */
    int idx = current_line - 1;
    int limit = idx - n;

    if (limit < 0) limit = 0;

    for (int i = limit; i < idx; i++) {
        printf("%d %s\n", i + 1, lines[i]);
    }
}


void show_below(int n) {
    /* Function for print lines below current line */
    int idx = current_line - 1;
    int limit = idx + n;

    if (limit >= line_count) limit = line_count - 1;

    for (int i = idx + 1; i <= limit; i++) {
        printf("%d %s\n", i + 1, lines[i]);
    }
}


void line_output(int current_line) {
    /* Function for output some lines */
    if (print_default != 0) {
        show_above(side_lines);
        printf("%d %s \n", current_line, lines[current_line - 1]); // current line
        show_below(side_lines);
        printf("\n");
    }
}


void read_the_file(char *path) {
    /* Function for reading file */
    FILE *f = fopen(path, "r");

    // if fopen == NULL, then no rights or file doesn't exists
    if (!f) {
        fprintf(stderr, "[ERR]: Cannot open %s\n", path);
        return;
    }

    int n = 0;
    char buf[4096];

    // Reading ALL lines
    while (fgets(buf, sizeof(buf), f) && n < 10000) {
        buf[strcspn(buf, "\n")] = '\0';
        lines[n++] = strdup(buf);
    }
    fclose(f);
    line_count = n; // Total line count in file
}


int main(int argc, char *argv[]) {
    // argv[1] - path to file
    read_the_file(argv[1]);

    char *users_cmd;
    // Main loop
    for (;;) {
        line_output(current_line);

        users_cmd = user_input();
        execute_cmd(users_cmd);
    }

}
