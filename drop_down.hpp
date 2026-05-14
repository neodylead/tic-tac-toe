#ifndef DROP_DOWN_HPP_INCLUDED
#define DROP_DOWN_HPP_INCLUDED

#include "widgets.hpp"
#include <string>
#include  <vector>

class DropDown : public Widget {

    protected:
        std::string drop_text;
        std::vector<std::string> options;
        bool opened;
        int offset, visible;

    public:
        DropDown(int x, int y, int sx, int sy, std::string drop_text, std::vector<std::string> options, bool opened, int offset, int visible);
        void draw() override;
        bool handle(genv::event ev) override;

        void set_open(bool value);

        bool get_bool();

        std::string get_string() const override;

        bool has_string() const override;
};

#endif // DROP_DOWN_HPP_INCLUDED
