#include <iostream>
#include <thread>
#include <vector>

#include <omp.h>

using namespace std;

void print_with_thread_info2(const string& msg) {
    #pragma omp critical(io)
    cout << "[T" << omp_get_thread_num() << "/" << omp_get_num_threads() << "] " << msg << "\n";
}


void explicit_barrier() {
    cout << "\nExplicit barrier\n";

    vector<int> data(12);

    #pragma omp parallel num_threads(6)
    {
        int tid = omp_get_thread_num();

        // each thread fills its part
        #pragma omp for
        for(int i = 0; i < 12; i++) {
            data[i] = tid * 100 + i;
            this_thread::sleep_for(20ms);
        }

        print_with_thread_info2("finished filling, waiting at barrier...");

        #pragma omp barrier   // ← EXPLICIT barrier

        print_with_thread_info2("passed barrier, now everyone sees filled data");

        if (tid == 0) {
            cout << "Data after barrier: ";
            for(int x : data) cout << x << " ";
            cout << "\n";
        }
    }
}

int main(){
    explicit_barrier();
    return 0;
}