#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{
  int pri = setpri(1);

  printf("%d", pri);
  exit(0);
}

