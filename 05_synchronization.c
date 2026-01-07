#include <omp.h>
#include <stdio.h>

int main() {
  int x = 0;

// Without synchronization, this would be a race condition
#pragma omp parallel for
  for (int i = 0; i < 1000; i++) {
// atomic ensures that the update to x is done atomically
#pragma omp atomic
    x++;
  }

  printf("x (atomic) = %d\n", x);

  int y = 0;
#pragma omp parallel for
  for (int i = 0; i < 1000; i++) {
// critical section ensures only one thread executes this block at a time
#pragma omp critical
    {
      y++;
    }
  }

  printf("y (critical) = %d\n", y);

  return 0;
}
