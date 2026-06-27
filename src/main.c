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

#include "commands.h"
#include "globals.h"
#include "io.h"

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
