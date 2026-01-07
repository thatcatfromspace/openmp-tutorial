#include <omp.h>
#include <stdio.h>

void funcA() { printf("In funcA: this is thread %d\n", omp_get_thread_num()); }

void funcB() { printf("In funcB: this is thread %d\n", omp_get_thread_num()); }

int main() {
#pragma omp parallel sections
  {
#pragma omp section
    {
      funcA();
    }

#pragma omp section
    {
      funcB();
    }
  }

  return 0;
}
