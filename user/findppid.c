#include "kernel/types.h"
#include "user/user.h"

void spawn(int cps){
  if (cps <= 0) return;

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
        spawn(cps);
      }
      printf("my ID is %d, ", getpid());
      printf("my parent ID is %d\n", getppid());
      exit(0);
    }
  }
}

int
main(int argc, char *argv[])
{
  int cps;
  cps = atoi(argv[1]);

  if(argc != 2){
    fprintf(2, "Must provide one integer argument...\n");
    exit(1);
  }

  spawn(cps);

  exit(0);
}
