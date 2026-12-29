#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include "symbols.hpp"

using namespace std;
using namespace Symbols;
struct Size {
    int height;
    int width;
};

Size DEFAULT_SIZE = {25, 80};

Size board;

Size get_terminal_size() {
    struct winsize ws;
    Size t;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {
        cerr << "Failded to get terminal size";
        t.height = 0;
        t.width = 0;
        return t;
    }
    t.height = ws.ws_row;
    t.width = ws.ws_col;

    return t;
}

void set_board_size() {
    Size terminal = get_terminal_size();
    board.height = min(terminal.height -2, DEFAULT_SIZE.height);
    board.width = min((terminal.width / 2) -2, DEFAULT_SIZE.width);
}

void init_board() {
    set_board_size();
    cout << ESC << BRACKET << H_CHAR;
    for (int col = 1; col <= board.width + 2; col++) {
        cout << BORDER << SPACE;
    }
    cout << NEWLINE;
    for (int row = 1; row <= board.height; row++) {
        cout << BORDER << SPACE;

        for (int col = 1; col <= board.width; col++) {
            cout << SPACE << SPACE;
        }
        cout << BORDER << SPACE << NEWLINE;
    }
    for (int col = 1; col <= board.width + 2; col++) {
        cout << BORDER << SPACE;
    }
    cout.flush();
}

void hide_cursor() {
    cout << ESC << BRACKET << "?25l";
}

void show_cursor() {
    cout << ESC << BRACKET << "?25h";
}

