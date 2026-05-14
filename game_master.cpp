#include "game_master.hpp"
#include <cstdlib>
#include <ctime>

GameMaster::GameMaster(int size, bool vs_ai) : board_size(size),current_player(1),game_over(false),winner(0), vs_ai(vs_ai)

{
    board.resize(size, std::vector<int>(size, 0));
    srand(time(0));
}

bool GameMaster::place(int x, int y)
{
    // game already ended
    if (game_over)
        return false;

    // outside board
    if (x < 0 || x >= board_size ||
        y < 0 || y >= board_size)
    {
        return false;
    }

    // occupied cell
    if (board[y][x] != 0)
        return false;

    // place piece
    board[y][x] = current_player;

    // win check
    if (check_win(x, y)) {

        game_over = true;
        winner = current_player;

        return true;
    }

    // draw check
    if (board_full()) {

        game_over = true;
        winner = 0;

        return true;
    }

    // PLAYER VS AI
    if (vs_ai) {

        if (current_player == 1) {

            current_player = 2;

            ai_move();
        }

        else {

            current_player = 1;
        }
    }

    // PLAYER VS PLAYER
    else {

        if (current_player == 1)
            current_player = 2;

        else
            current_player = 1;
    }

    return true;
}

bool GameMaster::check_direction(
    int x, int y,
    int dx, int dy
)
{
    int player = board[y][x];

    int count = 1;

    // forward
    int cx = x + dx;
    int cy = y + dy;

    while (
        cx >= 0 && cx < board_size &&
        cy >= 0 && cy < board_size &&
        board[cy][cx] == player
    )
    {
        count++;

        cx += dx;
        cy += dy;
    }

    // backward
    cx = x - dx;
    cy = y - dy;

    while (
        cx >= 0 && cx < board_size &&
        cy >= 0 && cy < board_size &&
        board[cy][cx] == player
    )
    {
        count++;

        cx -= dx;
        cy -= dy;
    }

    return count >= 5;
}

bool GameMaster::check_win(int x, int y)
{
    return
        check_direction(x,y,1,0) ||
        check_direction(x,y,0,1) ||
        check_direction(x,y,1,1) ||
        check_direction(x,y,1,-1);
}

bool GameMaster::board_full() const
{
    for (int y = 0; y < board_size; y++) {

        for (int x = 0; x < board_size; x++) {

            if (board[y][x] == 0) {
                return false;
            }
        }
    }

    return true;
}

bool GameMaster::try_move(int x, int y, int player)
{
    if (board[y][x] != 0)
        return false;

    board[y][x] = player;

    bool win = check_win(x, y);

    board[y][x] = 0;

    return win;
}

void GameMaster::ai_move()


{
    std::cout << "AI MOVE" << std::endl;
    if (game_over)
        return;

    // try winning move
    for (int y = 0; y < board_size; y++) {

        for (int x = 0; x < board_size; x++) {

            if (try_move(x, y, 2)) {

                board[y][x] = 2;

                if (check_win(x, y)) {
                    game_over = true;
                    winner = 2;
                }

                current_player = 1;

                return;
            }
        }
    }

    // try blocking move
    for (int y = 0; y < board_size; y++) {

        for (int x = 0; x < board_size; x++) {

            if (try_move(x, y, 1)) {

                board[y][x] = 2;

                current_player = 1;

                return;
            }
        }
    }

    // random move
    while (true) {

        int x = rand() % board_size;
        int y = rand() % board_size;

        if (board[y][x] == 0) {

            board[y][x] = 2;

            if (check_win(x, y)) {

                game_over = true;
                winner = 2;
            }

            current_player = 1;

            return;
        }
    }
}

int GameMaster::get(int x, int y) const
{
    return board[y][x];
}

int GameMaster::get_size() const
{
    return board_size;
}

int GameMaster::get_current_player() const
{
    return current_player;
}

bool GameMaster::is_game_over() const
{
    return game_over;
}

int GameMaster::get_winner() const
{
    return winner;
}
