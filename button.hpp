#ifndef BUTTON_HPP_INCLUDED
#define BUTTON_HPP_INCLUDED
#include <string>
#include "widgets.hpp"

class Button : public Widget{

    protected:
        std::string button_text;
        bool if_pressed;
        int b_r, b_g, b_b;

    public:
        Button(int x, int y, int sx, int sy, std::string button_text, bool if_pressed, int b_r, int b_g, int b_b);
        void draw() override;
        void handle(genv::event ev) override;


};

#endif // BUTTON_HPP_INCLUDED
