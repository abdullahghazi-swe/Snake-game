
#ifndef RENDER_HPP
#define RENDER_HPP

#include <deque>
#include "types.hpp"

extern Size board;

void init_board();
void restore_cursor();
void render_snake(std::deque<Position>& snake);
void print_on_cell(char ch, int x, int y);

#endif