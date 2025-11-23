#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <future>
#include <syncstream>

using namespace std;

void compute(const string& name, int duration_seconds) {
    this_thread::sleep_for(chrono::seconds(duration_seconds));
    osyncstream(cout) << name << " is done! (Time: " << duration_seconds << "s)" << endl;
}

void work() {
    auto start_time = chrono::high_resolution_clock::now();

    // A1, A3 - Повільні. A2, A4, B2 - Швидкі
    osyncstream(cout) << "Starting A1, A3, A2, A4, B2... (Parallel)" << endl;
    
    // A1 та A3 запускаємо в окремих асинхронних потоках
    future<void> future_A1 = async(launch::async, compute, "A1", 7);
    future<void> future_A3 = async(launch::async, compute, "A3", 7);
    
    // A2, A4, B2 виконуємо послідовно в основному потоці
    compute("A2", 1); 
    compute("A4", 1);
    compute("B2", 1);


    // Синхронізація для B1(A1, A2)
    osyncstream(cout) << "Waiting for A1 to complete before B1 starts..." << endl;
    future_A1.wait();
    
    future<void> future_B1 = async(launch::async, compute, "B1", 1);


    // Синхронізація для C(B1, B2)
    osyncstream(cout) << "Waiting for B1 to complete before C starts..." << endl;
    future_B1.wait(); // Основний потік чекає до t=8
    
    compute("C", 1); 

    // Додаткова синхронізація
    future_A3.wait(); 


    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::seconds>(end_time - start_time).count();


    osyncstream(cout) << "Total execution time: " << duration << " seconds" << endl;
    osyncstream(cout) << "Work is done!" << endl;
}

int main() {

    work();
    
    return 0;
}
