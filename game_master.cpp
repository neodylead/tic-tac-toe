#include "game_master.hpp"

GameMaster::GameMaster(int size)
    : board_size(size),
      current_player(1),
      game_over(false),
      winner(0)
{
    board.resize(size, std::vector<int>(size, 0));
}

bool GameMaster::place(int x, int y)
{
    if (game_over) return false;

    if (x < 0 || x >= board_size ||
        y < 0 || y >= board_size)
    {
        return false;
    }

    if (board[y][x] != 0) {
        return false;
    }

    board[y][x] = current_player;

    if (check_win(x, y)) {

        game_over = true;
        winner = current_player;

        return true;
    }

    if (board_full()) {

        game_over = true;
        winner = 0;

        return true;
    }

    // player switch
    if (current_player == 1)
        current_player = 2;
    else
        current_player = 1;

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
