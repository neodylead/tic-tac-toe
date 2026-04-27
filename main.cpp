#include "graphics.hpp"
#include "widgets.hpp"
#include "static_text.hpp"
#include "line_in_text.hpp"
#include "num_widget.hpp"
#include "drop_down.hpp"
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
    gout.open(1000,800);
    vector<Widget*> w;


    for (Widget * wg : w) {
        wg->draw();
    }
    gout << refresh;
    event_loop(w);
    return 0;
}
