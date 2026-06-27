#include <stdlib.h>
#include <ctype.h>
#include "errors.h"
#include "globals.h"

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

void cmd_insert(char *args){}
void cmd_append(char *args){}
void cmd_change(char *args){}
void cmd_write(char *args){}
void cmd_undo(){}
void cmd_redo(){}
void cmd_print(char *args){}
void cmd_delete(char *args){}
void cmd_shell(char *args){}
void cmd_show_history(){}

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
