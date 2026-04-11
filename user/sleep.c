#include "kernel/types.h"
#include "user/user.h"

int 
is_digital_str(char *s){
    if (*s == '\0') return 0;
    while(*s){
        if(*s < '0' || *s > '9') return 0;
        s++;
    }
    return 1;
}

int 
main(int argc, char *argv[]){
    if(argc != 2 || !is_digital_str(argv[1])){
        fprintf(2,"Usage: sleep <ticks>\n");
        exit(1);
    }

    int time = atoi(argv[1]);

    if(sleep(time)<0){
        fprintf(2,"sleep: failed\n");
        exit(1);
    }
    exit(0);
}
