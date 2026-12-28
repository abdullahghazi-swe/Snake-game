
#ifndef INPUT_HPP
#define INPUT_HPP

struct Inputs {
    char first;
    char second;
};

void init_input();
void reset_input();
Inputs read_input();

#endif