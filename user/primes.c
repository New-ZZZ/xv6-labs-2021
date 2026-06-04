#include "kernel/types.h"
#include "user/user.h"

void filter(int read_fd){
    int newp[2];
    pipe(newp);

    int prime;

    if(read(read_fd,&prime,sizeof(prime)) == 0)
	exit(0);

    printf("prime %d\n",prime);

    int pid = fork();

    if(pid == 0){
    	close(newp[1]);
	filter(newp[0]);
	exit(0);
    }
    else{
	close(newp[0]);
	int num;
    	while(read(read_fd,&num,sizeof(num)) > 0){
	    if(num % prime != 0){
	    	write(newp[1],&num,sizeof(num));
	    }
	}
	close(read_fd);
	close(newp[1]);
	wait(0);
	exit(0);
    }
}

int main(){
    int p[2];
    pipe(p);

    int pid = fork();

    if(pid == 0){
    	close(p[1]);
	filter(p[0]);
	exit(0);
    }
    else{
    	close(p[0]);

	for(int i = 2;i < 36;i++){
	    write(p[1],&i,sizeof(i));
	}
	close(p[1]);
	wait(0);
	exit(0);
    }
}
