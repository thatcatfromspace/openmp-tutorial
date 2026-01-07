#include <omp.h>
#include <stdio.h>

#define N 1000
#define CHUNKSIZE 100

int main() {
  int i, chunk;
  float a[N], b[N], c[N];

  // Some initializations
  for (i = 0; i < N; i++) {
    a[i] = i * 1.0;
    b[i] = i * 2.0;
  }
  chunk = CHUNKSIZE;

// Distribute iterations of the loop across threads
// shared(a,b,c,chunk) -> memory is shared among threads
// private(i) -> each thread has its own copy of loop iterator
// schedule(static, chunk) -> divide loop into chunks of size 100
#pragma omp parallel for shared(a, b, c, chunk) private(i)                     \
    schedule(static, chunk)
  for (i = 0; i < N; i++) {
    c[i] = a[i] + b[i];
    if (i % 200 == 0) {
      printf("Thread %d handling index %d\n", omp_get_thread_num(), i);
    }
  }

  printf("Done.\n");
  return 0;
}
