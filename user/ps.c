#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{
  int pri = setpri(2);
  printf("%d", pri);

//   getpinfo();

  exit(0);
}

