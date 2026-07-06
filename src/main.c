/* ================================= Edpie =================================

Edpie - a tiny linear interactive editor with friendly cli.
"easy as pie."

Version:         0.4 "Thales of Miletus"
Started:         26.06.2026

Author:          Itcor (TheItcor)
License:         BSD-3-Clause
Main repository: codeberg.org/Itcor/Edpie
Github-mirror:   github.com/TheItcor/

Written from scratch in C (musl).
Suggestions and corrections will be extremely welcome.
*/

#include "commands.h"
#include "globals.h"
#include "io.h"

int main(int argc, char *argv[]) {
    // argv[1] - path to file
    file_path = argv[1];
    read_the_file(file_path);

    char *users_cmd;
    // Main loop
    for (;;) {
        if (print_default == 1) line_output(current_line);

        users_cmd = user_input();
        execute_cmd(users_cmd);
    }

}
