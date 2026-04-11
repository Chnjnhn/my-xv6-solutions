#include "kernel/types.h"
#include "kernel/stat.h"   
#include "user/user.h"  
#include "kernel/param.h" 

int
main(int argc, char *argv[]){
    if (argc < 2){
        fprintf(2,"Usage: xargs <command> [args...]\n");
        exit(1);
    }
    char *cmd = argv[1];     
    char *new_argv[MAXARG];        
    char buf[512];

    for(int i=1; i<argc; i++){
        new_argv[i-1] = argv[i];
    }
    int n;
    int k = 0;                   
    char c;                      
    while((n=read(0, &c, 1))>0){ 
        if(c != '\n'){
            buf[k++] = c;
        }else {
            buf[k] = 0;

            new_argv[argc-1] = buf; 
            new_argv[argc] = 0;

            if (fork() == 0) {
                exec(cmd, new_argv);
                fprintf(2, "xargs: exec %s failed\n", cmd);
                exit(1);
            } else {
                wait(0); 
                k = 0; 
            }
        }
    }
    exit(0);
}