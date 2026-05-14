#ifndef GAME_MASTER_HPP_INCLUDED
#define GAME_MASTER_HPP_INCLUDED


#include <iostream>
#include <vector>


using namespace std;

class GameMaster {

    private:
        vector<vector<int>> board;

        int current_player;

        bool game_over;

        int winner;

        bool vs_ai;

        int board_size;


    public:
        GameMaster(int board_size, bool vs_ai);

        bool place(int x, int y);

        int get(int x, int y) const;

        bool check_win(int x, int y);

        int get_current_player() const;

        bool is_game_over() const;

        int get_winner() const;

        int get_size() const;

        bool check_direction(
            int x, int y,
            int dx, int dy
        );

        bool board_full() const;

        void ai_move();

        bool try_move(int x, int y, int player);


};


#endif // GAME_MASTER_HPP_INCLUDED
