#include "render.hpp"
#include "game.hpp"
#include "types.hpp"

using namespace std;

deque<Position> snake;

void init_snake() {
    Position head = {board.width / 2, board.height / 2};
    snake.push_back(head);
    for (int body = 1; body <= 3; body++) {
        Position b = {head.x + body, head.y};
        snake.push_back(b);
    }
}

void init_game() {
    init_board();
    init_snake();
    render_snake(snake);
    restore_cursor();
}


