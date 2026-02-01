#include <iostream>
#include <omp.h>
#include <cstdlib>   // rand, srand
#include <ctime>     // time

#define N 1000
#define MOSTRAR 10
#define CHUNK 100


void imprimeArreglo(const float* d) {
    for (int i = 0; i < MOSTRAR; i++) {
        std::cout << d[i] << "  ";
    }
    std::cout << "\n";
}

int main() {
    std::cout << "Sumando Arreglos en Paralelo!\n";

    float a[N], b[N], c[N];

    // 1) Fill arrays with random values
    srand((unsigned)time(nullptr));
    for (int i = 0; i < N; i++) {
        a[i] = (float)(rand() % 100); // 0..99
        b[i] = (float)(rand() % 100); // 0..99
    }

    // 2) Parallel sum (each i is independent)
    double t0 = omp_get_wtime();

    #pragma omp parallel for schedule(static, CHUNK)
for (int i = 0; i < N; i++) {
    c[i] = a[i] + b[i];

    // Print only when we're at the start of a chunk
    if (i % CHUNK == 0) {
        int tid = omp_get_thread_num();
        #pragma omp critical
        std::cout << "Hilo " << tid << " calcula indices [" << i << " .. " << (i + CHUNK - 1) << "]\n";
    }
}


    double t1 = omp_get_wtime();
    std::cout << "Tiempo (seg): " << (t1 - t0) << "\n\n";

    // 3) Print first values to verify
    std::cout << "Primeros " << MOSTRAR << " valores del arreglo a:\n";
    imprimeArreglo(a);

    std::cout << "Primeros " << MOSTRAR << " valores del arreglo b:\n";
    imprimeArreglo(b);

    std::cout << "Primeros " << MOSTRAR << " valores del arreglo c = a + b:\n";
    imprimeArreglo(c);

    return 0;
}
