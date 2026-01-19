#include <iostream>
#include <thread>

#include <omp.h>

using namespace std;

void implicit_barrier() {
    cout << "\nImplicit barrier (at end of parallel region)\n";

    #pragma omp parallel num_threads(6)
    {
        int tid = omp_get_thread_num();

        cout << "Thread " << tid << " started\n";

        // All threads do different amount of work...
        this_thread::sleep_for(50ms * (tid % 4 + 1));

        // Here is implicit barrier!
        // No thread continues until ALL threads reach this point
    }

    cout << "All threads finished, past the implicit barrier\n";
}

int main(){
    implicit_barrier();
    return 0;
}
