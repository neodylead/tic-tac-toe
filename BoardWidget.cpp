#include "board_widget.hpp"
#include "graphics.hpp"
#include <cmath>

using namespace genv;

BoardWidget::BoardWidget(int x, int y,
                         int sx, int sy,
                         GameMaster& gm)
    : Widget(x, y, sx, sy),
      gm(gm)
{
    cell_size = sx / gm.get_size();
}


void draw_circle(int cx, int cy, int r)
{
    for (int i = 0; i < 360; i++) {

        double a1 = i * M_PI / 180.0;
        double a2 = (i + 1) * M_PI / 180.0;

        int x1 = cx + r * cos(a1);
        int y1 = cy + r * sin(a1);

        int x2 = cx + r * cos(a2);
        int y2 = cy + r * sin(a2);

        genv::gout << genv::move_to(x1, y1)
                   << genv::line_to(x2, y2);
    }
}

void BoardWidget::draw()
{
    int size = gm.get_size();

    // background
    gout << move_to(x, y)
         << color(220,220,220)
         << box(size_x, size_y);

    // grid
    for (int i = 0; i <= size; i++) {

        gout << color(0,0,0);

        // vertical
        gout << move_to(x + i * cell_size, y)
             << line_to(x + i * cell_size,
                        y + size * cell_size);

        // horizontal
        gout << move_to(x, y + i * cell_size)
             << line_to(x + size * cell_size,
                        y + i * cell_size);
    }

    // pieces
    for (int row = 0; row < size; row++) {

        for (int col = 0; col < size; col++) {

            int value = gm.get(col, row);

            int center_x = x + col * cell_size + cell_size / 2;
            int center_y = y + row * cell_size + cell_size / 2;

            if (value == 1) {

                gout << color(255,0,0)
                     << move_to(center_x - 10, center_y - 10)
                     << line_to(center_x + 10, center_y + 10)

                     << move_to(center_x + 10, center_y - 10)
                     << line_to(center_x - 10, center_y + 10);
            }

            else if (value == 2) {

                gout << color(0,0,255)
                     << move_to(center_x, center_y);
                draw_circle(center_x,center_y, 12);
            }
        }
    }
}

bool BoardWidget::handle(event ev)
{
    if (ev.type == ev_mouse &&
        ev.button == btn_left)
    {
        if (ev.pos_x >= x &&
            ev.pos_x <= x + size_x &&
            ev.pos_y >= y &&
            ev.pos_y <= y + size_y)
        {
            int board_x =
                (ev.pos_x - x) / cell_size;

            int board_y =
                (ev.pos_y - y) / cell_size;

            gm.place(board_x, board_y);

            return true;
        }
    }

    return false;
}
