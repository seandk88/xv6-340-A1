// Per-process stats
struct pstat {

  // p->lock must be held when using these:
  int killed;           // If non-zero, have been killed
  int pid;              // Process ID

  // UOA
  int priority;
  uint p1_ticks;
  uint p2_ticks;
  uint runnable_ticks;
  uint sleeping_ticks;
  // 1 for not used
  uint unused;
};