#include "graphics.hpp"
#include "widgets.hpp"
#include "static_text.hpp"
#include "line_in_text.hpp"
#include "num_widget.hpp"
#include "drop_down.hpp"
#include "button.hpp"
#include <vector>
#include <fstream>
using namespace std;
using namespace genv;

void event_loop(vector<Widget*>& widgets) {
    bool main_loop = true;
    event ev;
    int focus = -1;

    while(gin >> ev && main_loop) {
        if (ev.type == ev_mouse && ev.button==btn_left) {
            for (size_t i=0; i<widgets.size(); i++) {
                if (widgets[i]->is_selected(ev.pos_x, ev.pos_y)) {
                        focus = i;
                }
            }
        }

        if (ev.type == ev_key && ev.keycode == key_escape) {


            main_loop = false;

        }

        if (focus!=-1) {
            widgets[focus]->handle(ev);
        }

        for (Widget * w : widgets) {
            w->draw();
        }
        gout << refresh;
    }
}


int main()
{
    const int XX = 1920;
    const int YY = 1080;

    vector<string> size_options = {"15x15", "20x20", "25x25", "30x30"};

    gout.open(XX,YY);
    vector<Widget*> w;
    DropDown * dd1 = new DropDown(XX / 2- 125,YY / 2, 250, 50, "Select the size", size_options, false, 0, 2);
    StaticText * title = new StaticText(XX/2, YY/3, 300, 30, "Tic-Tac-Toe", 80);

    Button * start_button = new Button(XX / 2 - 75, YY/2 - 50, 170, 40, "Press me!", false, 255,0,0);

    w.push_back(dd1);
    w.push_back(title);
    w.push_back(start_button);

    for (Widget * wg : w) {
        wg->draw();
    }
    gout << refresh;
    event_loop(w);
    return 0;
}
