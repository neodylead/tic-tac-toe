#include "graphics.hpp"
#include "static_text.hpp"
#include <string>

using namespace genv;

StaticText::StaticText(int x, int y, int sx, int sy, std::string txt, int text_size)
    : Widget(x,y,sx,sy)
{
 s = txt;
}


void StaticText::draw()
{

    gout << move_to(x, y) << color(255,255,255) << text(s);

}

bool StaticText::handle(event ev)
{
    return false;
}

void StaticText::set_text(std::string new_text)
{
    s = new_text;
}
