#include <iostream>
#include <thread>
#include <vector>

#include <omp.h>

using namespace std;

void print_with_thread_info(const string& msg) {
    #pragma omp critical(io)
    cout << "[T" << omp_get_thread_num() << "/" << omp_get_num_threads() << "] " << msg << "\n";
}


void barrier_vs_nowait() {
    cout << "\nbarrier vs nowait\n";

    #pragma omp parallel num_threads(4)
    {
        int tid = omp_get_thread_num();

        #pragma omp for nowait   // ← threads don't wait at end of this loop!
        for(int i = 0; i < 100; i++) {
            // simulate long work
            this_thread::sleep_for(10ms);
        }

        print_with_thread_info("finished my loop chunk (nowait → no implicit barrier!)");

        #pragma omp barrier   // ← we want to synchronize here anyway

        print_with_thread_info("after explicit barrier - safe to proceed");
    }
}

int main(){
    barrier_vs_nowait();
    return 0;
}