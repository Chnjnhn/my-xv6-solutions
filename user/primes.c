#include "kernel/types.h"
#include "user/user.h"

void
filter(int a){
    int first_prime;
    if(read(a,&first_prime,4) !=4 ){
        close(a);
        exit(0);
    }
    fprintf(1,"prime %d\n",first_prime);
    
    int pp[2];
    pipe(pp);

    if(fork()==0){
        close(a);       
        close(pp[1]);
        filter(pp[0]);
    }else {
        close(pp[0]);
        int buf;
        while(read(a,&buf,4)==4){
            if(buf%first_prime !=0){
                write(pp[1],&buf,4);
            }
        }
        close(a);
        close(pp[1]);
        wait(0);
        exit(0);
    }  
}

int
main(int argc, char* argv){
    int p[2];
    pipe(p); 

    if(fork()==0){
        close(p[1]);
        filter(p[0]);
    }else {
        close(p[0]);
        for(int i=2; i<=35; i++){
            write(p[1],&i,4);
        }
        close(p[1]);
        wait(0);
    }
    exit(0);
}
