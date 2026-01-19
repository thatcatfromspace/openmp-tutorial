#include <iostream>
#include <thread>
#include <vector>

#include <omp.h>

using namespace std;

void ordered() {
    cout << "\nordered + implicit barrier\n";

    cout << "Ordered output (should be 0,1,2...):\n";

    #pragma omp parallel for ordered num_threads(8)
    for(int i = 0; i < 16; i++) {
        // do something...
        this_thread::sleep_for(30ms * (rand()%3));

        #pragma omp ordered
        cout << i << " ";
    }

    cout << "\nafter ordered loop there is implicit barrier.\n";
}

int main(){
    ordered();
    return 0;
}