#include <stdio.h>

void err_unknown_cmd(){
    fprintf(stderr, "[ERR] Unknow command. \n");
}

void err_unknown_line(){
    fprintf(stderr, "[ERR] There is no such line. \n");
}

void err_cannot_open_file(char *path){
    fprintf(stderr, "[ERR]: Cannot open %s\n", path);
}
