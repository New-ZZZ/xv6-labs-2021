#include "kernel/types.h"
#include "user/user.h"


int main(){
    int p1[2],p2[2];
    char a[20] = "hello ping";
    char b[20] = "hello pong";
    pipe(p1);
    pipe(p2);

    int pid = fork();
    if(pid == 0){
    	read(p1[0],&a[0],strlen(a));
	printf("%d: received ping\n",getpid());
	write(p2[1],&b[0],strlen(b));
	exit(0);
    }
    else{
    	write(p1[1],&a[0],strlen(a));
	read(p2[0],&b[0],strlen(b));
	printf("%d: received pong\n",getpid());
	wait(0);
	exit(0);
    }
}
