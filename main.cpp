#include <iostream>
#include <thread>
#include <mutex>
#include <fstream>
#include <string>
#include <ctime>
#include <chrono>
using namespace std;

struct TassiCambio {
    float time;
    float euroDollaro;
    float euroSterlina;
    float sterlinaDollaro;
};

TassiCambio tasso;
mutex mtx;
bool programmaAttivo = true;
time_t timestamp;
ofstream fileCSV("tassi.csv");

void GeneraEuroSterlina() {
    srand(time(NULL));
    while (programmaAttivo) {
        mtx.lock();
        tasso.time = timestamp;
        tasso.euroSterlina = (rand() % 30 + 90) / 100.0;
        tasso.euroDollaro = (rand() % 30 + 90) / 100.0;
        tasso.sterlinaDollaro = (rand() % 30 + 90) / 100.0;
        mtx.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void GeneraEuroDollaro() {
    srand(time(NULL));
    while (programmaAttivo) {
        mtx.lock();
        tasso.time = timestamp;
        tasso.euroDollaro = (rand() % 30 + 90) / 100.0;
        tasso.euroSterlina = (rand() % 30 + 90) / 100.0;
        tasso.sterlinaDollaro = (rand() % 30 + 90) / 100.0;
        mtx.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void GeneraSterlinaDollaro() {
    srand(time(NULL));
    while (programmaAttivo) {
        mtx.lock();
        tasso.time = timestamp;
        tasso.sterlinaDollaro = (rand() % 30 + 90) / 100.0;
        tasso.euroSterlina = (rand() % 30 + 90) / 100.0;
        tasso.euroDollaro = (rand() % 30 + 90) / 100.0;
        mtx.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void SalvaSuCSV() {
    while (programmaAttivo) {
        mtx.lock();
        fileCSV << to_string(tasso.time) << ","
                << to_string(tasso.euroDollaro) << ","
                << to_string(tasso.euroSterlina) << ","
                << to_string(tasso.sterlinaDollaro) << "\n";
        mtx.unlock();
        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main() {
    thread t1(GeneraEuroSterlina);
    thread t2(GeneraEuroDollaro);
    thread t3(GeneraSterlinaDollaro);
    thread t4(SalvaSuCSV);

    this_thread::sleep_for(chrono::seconds(10));
    programmaAttivo = false;

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    fileCSV.close();
    return 0;
}