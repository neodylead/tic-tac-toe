#include "graphics.hpp"
#include "line_in_text.hpp"
#include <string>

using namespace genv;

LineInText::LineInText(int x, int y, int sx, int sy)
    : Widget(x,y,sx,sy)
{

}


void LineInText::draw()
{

    gout << move_to(_x, _y) << color(255,255,255) << box(100,30);

}

void LineInText::handle(event ev)
{
    if (ev.type == ev_mouse && is_selected(ev.pos_x, ev.pos_y) && ev.button==btn_left) {
        _checked = !_checked;
    }
}
