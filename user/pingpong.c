#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{

  int child_one, child_two;

  int pipe_1[2];
  int pipe_2[2];

  pipe(pipe_1);
  pipe(pipe_2);

  write(pipe_1[1], "ping\n", 5);
  write(pipe_2[1], "ping\n", 5);

  child_one = fork();

  if (child_one == 0){
    char buf[5];
    read(pipe_1[0], buf, 5);
    if (strcmp(buf, "ping\n") == 0){
        printf("%d: pong\n", getpid());
        write(pipe_1[1], "ACK\n", 4);
    };
    exit(0);
  } else {
    	wait(0);

    	child_two = fork();

    	if (child_two == 0){
      	char buf[5];
      	read(pipe_2[0], buf, 5);
      	if (strcmp(buf, "ping\n") == 0){
        	printf("%d: pong\n", getpid());
        	write(pipe_2[1], "ACK\n", 4);
      	};
    	exit(0);
  		} 
		else {
			wait(0);
			char buf_1[4];
			char buf_2[4];
			read(pipe_1[0], buf_1, 4);
			read(pipe_2[0], buf_2, 4);

			close(pipe_1[0]);
			close(pipe_1[1]);
			close(pipe_2[0]);
			close(pipe_2[1]);

			if (strcmp(buf_1, "ACK\n") == 0 && (strcmp(buf_2, "ACK\n")) == 0){
					exit(0);
			}
			else {
				printf("Something went wrong");
			}
  		}

		}

  exit(0);
}
