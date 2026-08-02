#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{
  int fd, i;

  if(argc <= 1){
    fprintf(2, "Must specify atleast one filename...\n");
    exit(1);
  }

  for(i = 1; i < argc; i++){
    if((fd = open(argv[i], O_RDONLY)) >= 0){
      close(fd);
      printf("touch: cannot create %s, it may already exist.\n", argv[i]);
      exit(1);
    }
    else if((fd = open(argv[i], O_CREATE)) < 0){
      printf("touch: cannot create %s\n", argv[i]);
      exit(1);
    }
    close(fd);
  }
  exit(0);
}
