#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"



void filter(int pipe_1[], int arr_size){
  int pid = fork();

  if (pid == 0){
    int current_prime;
    read(pipe_1[0], &current_prime, sizeof(int));
    arr_size--;
    printf("%d\n", current_prime);
    
    int arr[arr_size];

    int pipe_2[2];
    pipe(pipe_2);

    read(pipe_1[0], arr, sizeof(arr));
    close(pipe_1[0]);

    int next_stage = 0;

    for (int i = 0; i < arr_size; i++){
      if ((arr[i] % current_prime) != 0) {
        next_stage++;
      }
    }

    if (next_stage == 0){
      exit(0);
    }

    int arr2[next_stage];
    int arr2_index = 0;
    for (int i = 0; i < arr_size; i++){
      if (arr[i] % current_prime != 0) {
        arr2[arr2_index] = arr[i];
        arr2_index++;
      } 
    }

    write(pipe_2[1], arr2, sizeof(arr2));
    close(pipe_2[1]);
    
    filter(pipe_2, next_stage);


  } else{
    wait(0);
    return;
  }

}

int
main(int argc, char *argv[])
{

  if(argc <= 1){
    fprintf(2, "Must specify atleast one number\n");
    exit(1);
  }

  int pipe_1[2];

  pipe(pipe_1);

  int lim = atoi(argv[1]);

  int arr[lim-1];

  for (int i = 0; i < lim-1; i++){
    arr[i] = i + 2;
  }
  
  write(pipe_1[1], arr, sizeof(arr));
  
  close(pipe_1[1]);

  filter(pipe_1, sizeof(arr)/sizeof(arr[0]));

  exit(0);
}


  