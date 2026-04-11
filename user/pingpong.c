#include "kernel/types.h"
#include "user/user.h"

char buf;

int 
main(int argc, char *argv[]){
    int p1[2];  
    int p2[2]; 

    if(pipe(p1)<0 || pipe(p2)<0){
        fprintf(2,"pipe create failed\n");
        exit(1);
    }

    int pid = fork();
    if(pid==0){
        close(p1[1]);
        close(p2[0]);
        read(p1[0],&buf,1);
        fprintf(1,"%d: received ping\n",getpid());
        write(p2[1],"b",1);
        close(p1[0]);
        close(p2[1]);
        exit(0);
    } else{
        close(p1[0]);
        close(p2[1]);
        write(p1[1],"a",1);
        read(p2[0],&buf,1);
        fprintf(1,"%d: received pong\n",getpid());
        close(p1[1]);
        close(p2[0]);
        wait(0);
    }
    exit(0);
}