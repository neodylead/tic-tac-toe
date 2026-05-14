#include "drop_down.hpp"
#include <string>

using namespace genv;

DropDown::DropDown(int x, int y, int sx, int sy, std::string drop_text, std::vector<std::string> options, bool opened, int offset, int visible) :
Widget(x, y, sx, sy), drop_text(drop_text),options(options), opened(opened), offset(offset), visible(visible){



}
void DropDown::draw(){

    int cx = x + size_x - 20;
    int cy = y + size_y / 2;

    //Main box
    gout << move_to(x, y) << color(255,255,255) << box(size_x, size_y) << move_to(x, y + size_y - 1) << color(0,0,0) << box(size_x, 1)
    << move_to(x + size_x - 30, y + (size_y / 5)) << box((size_y / 5 * 3), (size_y / 5 * 3))
    //Main text
    << move_to(x + (size_x / 3) - drop_text.size() * 2, y + size_y / 2 + 5) << text(drop_text)
    //Triangle
    << color(255,255,255) << move_to(cx - 5, cy - 3) << line_to(cx + 5, cy - 3) << line_to(cx,cy + 5) << line_to(cx - 5, cy - 3);

    //Options
    if (opened) {
        for (int i = 1; i <= visible; i++) {

            int index = offset + i - 1;


            if (index >= options.size()) break;

            //Box
            gout << move_to(x, y + size_y * i) << color(0,255,255) << box(size_x, size_y) << move_to(x, y + size_y * i - 2) << color(0,0,0) << box(size_x, 1)


            //text
            << move_to(x + (size_x / 3) - options[index].size() * 2, y + size_y * (i + 1) - size_y  / 2 + 5) << text(options[index]);

        }
    }



}


bool DropDown::handle(event ev){

    if (ev.type == ev_mouse && ev.button == btn_left) {

        if (ev.pos_x >= x + size_x - 30 && ev.pos_x <=x + size_x && ev.pos_y >= y + size_y/ 5 && ev.pos_y <= y + size_y + (size_y / 5)) {

            opened = !opened;

            return true;
        }

        for (int i = 1; i <= visible; i++) {

            int index = offset + i - 1;

            if (ev.pos_x >= x && ev.pos_x <= x + size_x && ev.pos_y >= y + size_y * i  && ev.pos_y <= y + size_y * (i + 1) && opened) {

                opened = false;
                drop_text = options[index];
                return true;

            }

        }

        return false;

    }

    if (ev.type == ev_mouse) {

        // scroll up
        if (ev.button == btn_wheelup) {
            if (offset > 0) {
                offset--;
            }
        }

        // scroll down
        if (ev.button == btn_wheeldown) {
            if (offset + visible < options.size()) {
                offset++;
            }
        }

        return false;
    }

    return false;

}

void DropDown::set_open(bool value) {
    opened = value;
}

bool DropDown::get_bool() {
    return opened;
}

std::string DropDown::get_string() const {
    return drop_text;
}

bool DropDown::has_string() const {
    return true;
}

