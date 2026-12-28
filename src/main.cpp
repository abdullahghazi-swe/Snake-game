#include <iostream>
#include "snake.hpp"
#include "input.hpp"

#include <thread>
#include <chrono>

using namespace std;

int main() {
    snake_init();
    init_input();
    char next = '\0';
    while (true) {
        
        Inputs input =  read_input();
        if (input.first == 'q') {
            break;
        }
        if (input.first) {
            cout << "You pressed " << input.first << endl;
        }else if (next) {
            cout << "You previously pressed " << next << endl;
            next = '\0';
        }
        next = input.second;
        
        this_thread::sleep_until(chrono::steady_clock().now() + chrono::seconds(1));
    }
    reset_input();
}