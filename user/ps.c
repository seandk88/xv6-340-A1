#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pstat.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{

  // int pid = getpid();
  struct pstat ps;
  for (int i = 0; i < NPROC; i++){
    getpinfo(&ps, i);
    if (ps.unused == 1){
      continue;
    }
    printf("Pid: %d, Priority %d \nPriority 1 ticks %d, Priority 2 ticks %d\nSleeping ticks %d, Runnable ticks %d\n\n", ps.pid, ps.priority, ps.p1_ticks, ps.p2_ticks, ps.sleeping_ticks, ps.runnable_ticks);
  }

  exit(0);
}

