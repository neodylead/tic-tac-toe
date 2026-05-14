#ifndef STATIC_TEXT_HPP_INCLUDED
#define STATIC_TEXT_HPP_INCLUDED

#include "graphics.hpp"
#include "widgets.hpp"
#include <string>

class StaticText : public Widget {
protected:
    std::string s;
    int text_size;
public:
    StaticText(int x, int y, int sx, int sy, std::string txt, int text_size);
    virtual void draw() ;
    virtual bool handle(genv::event ev);
    void set_text(std::string new_text);

};

#endif // STATIC_TEXT_HPP_INCLUDED
