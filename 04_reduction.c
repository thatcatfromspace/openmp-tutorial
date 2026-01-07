#include <omp.h>
#include <stdio.h>

int main() {
  int i, n = 100;
  int sum = 0;
  int a[100];

  for (i = 0; i < n; i++) {
    a[i] = i;
  }

// reduction(+:sum) creates a private copy of sum for each thread
// initialized to 0. At the end, all private copies are added
// to the global sum.
#pragma omp parallel for reduction(+ : sum)
  for (i = 0; i < n; i++) {
    sum += a[i];
  }

  printf("Sum = %d\n", sum);
  return 0;
}
