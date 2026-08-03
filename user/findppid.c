#include "kernel/types.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{
  int cps;
  cps = atoi(argv[1]);


  if(argc != 2){
    fprintf(2, "Must provide one integer argument...\n");
    exit(1);
  }

  if (cps > 256) {
    fprintf(2, "Integer input must be less than 256.\n");
    exit(1);
  }

  printf("%d\n", getpid());

  void spawn(void){
    int pid;
    if (cps > 0){
      cps = cps-1;
      pid = fork();
      if (pid < 0) {
        printf("Fork failed");
        exit(1);
      } else if (pid > 0){
        wait(0);
        printf("my ID is %d, ", getpid());
        printf("my parent ID is %d\n", getppid());
        exit(0);
      } else {
        if (cps > 0){
          spawn();
        }
        printf("my ID is %d, ", getpid());
        printf("my parent ID is %d\n", getppid());
        exit(0);
      }
    }
  }

  spawn();

  exit(0);
}
