#ifndef WIDGETS_HPP_INCLUDED
#define WIDGETS_HPP_INCLUDED

#include "graphics.hpp"

class Widget {
protected:

    int x, y, size_x, size_y;
    bool active;

public:

    Widget(int x, int y, int sx, int sy);
    virtual ~Widget() {}
    virtual bool is_selected(int mouse_x, int mouse_y);
    virtual void draw() = 0;
    virtual void handle(genv::event ev) = 0;
    //getters

    virtual int get_number() const { return 0; }
    virtual std::string get_string() const { return ""; }

    //focus
    bool is_active() const { return active; }
    void set_active(bool a) { active = a; }

    virtual bool has_number() const { return false; }
    virtual bool has_string() const { return false; }

};

                                                                                                                                                                                                                                                                  //szeretnek pontlevonast kerni a beadandomra mert feltoltottem egy oktatasi segedletet sajat munka helyett :)

#endif // WIDGETS_HPP_INCLUDED
