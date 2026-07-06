// SPDX-FileCopyrightText: 2026 Itcor (TheItcor)
// SPDX-License-Identifier: BSD-3-Clause

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include "globals.h"
#include "errors.h"

#define HL_START "\033[7m"
#define HL_END   "\033[0m"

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
    show_above(side_lines);
    printf(HL_START "%d" HL_END " %s \n", current_line, lines[current_line - 1]); // current line
    show_below(side_lines);
    printf("\n");
}


void read_the_file(char *path) {
    /* Function for reading file */
    FILE *f = fopen(path, "r");

    // if fopen == NULL, then no rights or file doesn't exists
    if (!f) {
        err_cannot_open_file(path);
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
