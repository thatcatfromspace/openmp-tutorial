#include <iostream>
#include <thread>
#include <vector>

#include <omp.h>

using namespace std;

void master_and_barrier() {
    cout << "\nmaster + barrier pattern\n";

    double global_sum = 0.0;
    vector<double> partial_sums;

    #pragma omp parallel
    {   
        double local_sum = 0.0;

        #pragma omp for
        for(int i = 0; i < 1000000; i++) {
            local_sum += 1.0 / (i + 1);
        }

        #pragma omp critical
        partial_sums.push_back(local_sum);

        #pragma omp master
        {
            cout << "Master printing partial sums...\n";
            for(double s : partial_sums)
                cout << s << " ";
            cout << "\n";
        }

        #pragma omp barrier   // make sure master finished printing

        #pragma omp master
        {
            for(double s : partial_sums)
                global_sum += s;
            cout << "Final sum = " << global_sum << "\n";
        }
    }
}

int main(){
    master_and_barrier();
    return 0;
}