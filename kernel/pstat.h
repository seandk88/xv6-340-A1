// Per-process state
struct pstat {
  struct spinlock lock;

  // p->lock must be held when using these:
  enum procstate state; // Process state
  void *chan;           // If non-zero, sleeping on chan
  int killed;           // If non-zero, have been killed
  int pid;              // Process ID

  // UOA
  int priority;
  uint runnable_ticks_p1;
  uint runnable_ticks_p2;
  uint sleeping_ticks;
};