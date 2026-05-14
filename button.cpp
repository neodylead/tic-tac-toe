#include "button.hpp"
#include <iostream>
#include <string>
#include <functional>

using namespace genv;

Button::Button(int x, int y, int sx, int sy, std::string button_text, bool if_pressed, int b_r, int b_g, int b_b) :
    Widget(x, y, sx, sy), button_text(button_text), if_pressed(if_pressed), b_r(b_r), b_g(b_g), b_b(b_b){

}

void Button::draw(){

    //Main box
    gout << move_to(x,y) << color(b_r,b_g, b_b) << box(size_x,size_y) << move_to(x + size_x / 5, y + size_y / 3) << color(0,0,0) << text(button_text);

}

bool Button::handle(event ev) {

    if (ev.type == ev_mouse && ev.button == btn_left) {

        if (ev.pos_x >= x && ev.pos_x <= x + size_x && ev.pos_y >= y && ev.pos_y <= y + size_y) {

            gout << move_to(x,y) << color(255,255,255) << box(size_x,size_y) << move_to(x + size_x / 5, y + size_y / 3) << color(0,0,0) << text(button_text);

            if_pressed = !if_pressed;

            if (onClick) {
                    onClick();
            }

            return true;

        }

    }

    return false;

}

void Button::set_on_click(std::function<void()> f) {
    onClick = f;
}
