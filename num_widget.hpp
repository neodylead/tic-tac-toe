#ifndef NUM_WIDGET_HPP_INCLUDED
#define NUM_WIDGET_HPP_INCLUDED

#include "widgets.hpp"
#include <string>

class NumWidget : public Widget {

    protected:
        int value, min_val, max_val, start;

    public:
        NumWidget(int x, int y, int sx, int sy, int min_val, int max_val, int start);
        void draw() override;
        bool handle(genv::event ev) override;

        int get_number() const override { return value; };

        bool has_number() const override { return true; }
};


#endif // NUM_WIDGET_HPP_INCLUDED
