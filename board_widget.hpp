#ifndef BOARD_WIDGET_HPP
#define BOARD_WIDGET_HPP

#include "widgets.hpp"
#include "game_master.hpp"

class BoardWidget : public Widget {

private:
    GameMaster& gm;

    int cell_size;

public:
    BoardWidget(int x, int y,
                int sx, int sy,
                GameMaster& gm);

    void draw() override;

    bool handle(genv::event ev) override;
};

#endif
