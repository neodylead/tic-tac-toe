#include "num_widget.hpp"
#include <string>

using namespace genv;

NumWidget::NumWidget(int x, int y, int sx, int sy, int value_min, int value_max, int start) : Widget(x, y, sx, sy), value(start), min_val(value_min), max_val(value_max){

    if (value < min_val) value = min_val;
    if (value > max_val) value = max_val;

}

void NumWidget::draw() {

    gout << move_to(x, y) << color(255,255,255) << box(size_x, size_y) << color(0,0,0)
         << move_to(x + size_x / 2 - 5, y + size_y/2 + 5) << text(std::to_string(value))
         // "-"
         << color(0,0,0) << move_to(x + 5 , y + (size_y / 2) - 2) << box(15, 5)
         // "+"
         << move_to(x + size_x - 15, y + (size_y/2) - 15) << color(0,0,0) << move_to(x + size_x - 15 , y + (size_y/2 - 7)) << box(5, 15)
         << move_to(x + size_x - 20, y + (size_y/2) - 2 ) << box(15, 5);

}

bool NumWidget::handle(event ev) {

    if (ev.type == ev_mouse && ev.button == btn_left) {

        active = false;

        // bal gomb
        if (ev.pos_x >= x && ev.pos_x <= x +15 && ev.pos_y >= y + (size_y/ 2 -5) && ev.pos_y <= y + (size_y/2) + 5) {

            active = true;

            if (value > min_val) {

                value--;
            }

            return true;
        }

        // jobb gomb
        else if (ev.pos_x >= x + size_x - 20 && ev.pos_x <= x + size_x - 5 && y + (size_y/ 2 -5) && ev.pos_y <= y + (size_y/2) + 5) {

            active = true;

            if (value < max_val) {

                value++;

            }

            return true;
        }

        return false;
    }

    if (ev.type == ev_key && active && ev.keycode == key_up) {

        if (value < max_val){value++;}
        return true;

    }

    if (ev.type == ev_key && active && ev.keycode == key_down) {

        if (value > min_val){value--;}
        return true;

    }

    if (ev.type == ev_key && active && ev.keycode == key_pgup) {

        if (value < max_val - 9){value += 10;}
        return true;

    }

    if (ev.type == ev_key && active && ev.keycode == key_pgdn) {

        if (value > min_val + 9){value -= 10; }
        return true;

    }

    return false;

}
