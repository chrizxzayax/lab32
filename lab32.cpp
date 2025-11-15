// // comsc 210 | lab32 | Christian Molina

#include <iostream>
#include <deque>
#include <iomanip>
#include <string>
#include <ctime>
#include <cstdlib>

#include "Car.h"

const int INITIAL_SIZE = 2;
const double PROB_PAY = 0.55; 

void print_queue(const std::deque<Car> &q) {
    if (q.empty()) {
        std::cout << "    Empty\n";
        return;
    }
    for (const Car &c : q) {
        std::cout << "    ";
        c.print();
    }
}

int main(int argc, char** argv) {
    unsigned seed;
    if (argc >= 2) {
        try {
            seed = static_cast<unsigned>(std::stoul(argv[1]));
        } catch(...) {
            seed = static_cast<unsigned>(std::time(nullptr));
        }
    } else {
        seed = static_cast<unsigned>(std::time(nullptr));
    }
    std::srand(static_cast<unsigned>(seed));

    std::deque<Car> lane;

    // Milestone 1: populate deque with INITIAL_SIZE Car objects
    for (int i = 0; i < INITIAL_SIZE; ++i) lane.emplace_back();

    std::cout << "This simulation ran until the queue was empty; your results will vary.\n\n";
    std::cout << "Initial queue:\n";
    print_queue(lane);
    std::cout << "\n";

    int time = 0;
    int cycles = 0;
    while (!lane.empty()) {
        ++time;
        ++cycles;
        double r = static_cast<double>(std::rand()) / static_cast<double>(RAND_MAX);
        if (r < PROB_PAY) {
            // head pays and leaves
            std::cout << "Time: " << time << " Operation: Car paid: ";
            Car c = lane.front();
            c.print();
            lane.pop_front();
        } else {
            // another car joins
            Car newcomer;
            std::cout << "Time: " << time << " Operation: Joined lane: ";
            newcomer.print();
            lane.push_back(newcomer);
        }
        std::cout << "Queue:\n";
        print_queue(lane);
        std::cout << "\n";
    }
    // Milestone 2: print total cycles
    std::cout << "This simulation ran " << cycles << " cycles until the queue was empty; your results will vary.\n";
    return 0;
}