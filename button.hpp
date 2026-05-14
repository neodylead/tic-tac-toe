#ifndef BUTTON_HPP_INCLUDED
#define BUTTON_HPP_INCLUDED
#include <string>
#include <functional>
#include "widgets.hpp"

class Button : public Widget{

    protected:
        std::string button_text;
        bool if_pressed;
        int b_r, b_g, b_b;
        std::function<void()> onClick;

    public:
        Button(int x, int y, int sx, int sy, std::string button_text, bool if_pressed, int b_r, int b_g, int b_b);
        void draw() override;
        bool handle(genv::event ev) override;
        void set_on_click(std::function<void()> f);


};

#endif // BUTTON_HPP_INCLUDED
