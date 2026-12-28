#include <termios.h>
#include <unistd.h>
#include <cerrno>

#include "input.hpp"

struct termios orignal;
struct termios modified;

bool input_initialized = false;

void init_input() {
    if (input_initialized)
        return;
    
    if (!isatty(STDIN_FILENO))
    return;

    int get_status = tcgetattr(STDIN_FILENO, &orignal);
    if (get_status == -1) {
        return;
    }
    modified = orignal;

    modified.c_lflag &= ~ICANON;
    modified.c_lflag &= ~ECHO;
    modified.c_cc[VMIN] = 0;
    modified.c_cc[VTIME] = 0;

    int set_status = tcsetattr(STDIN_FILENO, TCSANOW, &modified);
    if (set_status == -1) {
        return;
    }
    input_initialized = true;
}

void reset_input() {
    if (!input_initialized) {
        return;
    }

    int set_status = tcsetattr(STDIN_FILENO, TCSANOW, &orignal);
    if (set_status == -1) {
        return;
    }
    input_initialized = false;
}

char read_arrow() {
    char seq[2];

    if (read(STDIN_FILENO, &seq[0], 1) != 1) {
        return '\0';
    }

    if (seq[0] != '[') {
        return '\0';
    }
    

    if (read(STDIN_FILENO, &seq[1], 1) != 1) {
        return '\0';
    }

    switch (seq[1]) {
        case 'A':
            return 'w';
        case 'B':
            return 's';
        case 'C':
            return 'd';
        case 'D':
            return 'a';
    }
    return '\0';
}

Inputs read_input() {
    Inputs buff = {'\0', '\0'};
    ssize_t status = 1;
    
    while (status > 0) {
        char key = '\0';
        status = read(STDIN_FILENO, &key, 1);
        if (status < 0 && errno == EINTR) {
            continue;
        }

        if (status < 0) {
            break;
        }

        if (key == '\e') {
            key = read_arrow();
        }

        if (key == '\0') {
            continue;
        }

        if (buff.first == '\0') {
            buff.first = key;
        } else if (buff.second == '\0') {
            buff.second = key;
        }
    }
    return buff;
}