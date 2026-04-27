#ifndef STATIC_TEXT_HPP_INCLUDED
#define STATIC_TEXT_HPP_INCLUDED

#include "graphics.hpp"
#include "widgets.hpp"
#include <string>

class StaticText : public Widget {
protected:
    std::string s;
public:
    StaticText(int x, int y, int sx, int sy, std::string txt);
    virtual void draw() ;
    virtual void handle(genv::event ev);


};

#endif // STATIC_TEXT_HPP_INCLUDED
