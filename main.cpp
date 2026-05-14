#include "graphics.hpp"
#include "widgets.hpp"
#include "static_text.hpp"
#include "line_in_text.hpp"
#include "num_widget.hpp"
#include "drop_down.hpp"
#include "button.hpp"
#include "game_master.hpp"
#include "board_widget.hpp"

#include <vector>
#include <fstream>

using namespace std;
using namespace genv;

void build_menu(vector<Widget*>& widgets, int XX, int YY, bool& start_game, int& selected_size, bool& vs_ai)
{
    vector<string> size_options = {"15x15", "20x20", "25x25", "30x30"};
    vector<string> mode_options = {"PvP", "PvE"};

    DropDown* dd1 = new DropDown(XX / 2 - 125, YY / 2, 250, 50, "Select the size", size_options, false, 0, 2);

    DropDown* mode_dd = new DropDown(XX / 2 - 125, YY / 2 + 160, 250, 50, "Select mode", mode_options, false, 0, 2);

    StaticText* title = new StaticText(XX / 2, YY / 3, 300, 30, "Tic-Tac-Toe", 80);

    Button* start_button = new Button(XX / 2 - 85, YY / 2 - 80, 170, 50, "START", false, 0, 200, 100);

    start_button->set_on_click([&, dd1, mode_dd]() {

        if (dd1->get_string() != "Select the size") {

            selected_size = stoi(dd1->get_string());

            start_game = true;
        }

        if (mode_dd->get_string() == "PvE")
            vs_ai = true;
        else
            vs_ai = false;
    });

    widgets.push_back(dd1);
    widgets.push_back(title);
    widgets.push_back(start_button);
    widgets.push_back(mode_dd);
}

void build_game(vector<Widget*>& widgets, GameMaster*& gm, BoardWidget*& board, int size, int XX, int YY, StaticText*& turn_text, bool vs_ai)
{
    gm = new GameMaster(size, vs_ai);

    int board_pixels = 900;

    board = new BoardWidget((XX - board_pixels) / 2, (YY - board_pixels) / 2, board_pixels, board_pixels, *gm);

    widgets.push_back(board);

    turn_text = new StaticText(50,50,400,40,"Current player: X",40);

    widgets.push_back(turn_text);
}

void clear_widgets(vector<Widget*>& widgets)
{
    for (Widget* wg : widgets) {
        delete wg;
    }

    widgets.clear();
}

void event_loop(vector<Widget*>& widgets, GameMaster*& gm, BoardWidget*& board, int XX, int YY, StaticText*& turn_text)
{
    bool main_loop = true;
    bool start_game = false;
    bool restart_game = false;
    bool return_menu = false;
    bool end_widgets_created = false;
    bool vs_ai = false;

    int selected_size = 15;

    event ev;

    build_menu(widgets, XX, YY, start_game, selected_size, vs_ai);

    while (gin >> ev && main_loop) {

        for (int i = (int)widgets.size() - 1; i >= 0; i--) {

            if (widgets[i]->handle(ev)) {
                break;
            }
        }

        if (ev.type == ev_key && ev.keycode == key_escape) {
            main_loop = false;
        }

        // START GAME
        if (start_game) {

            start_game = false;
            end_widgets_created = false;

            clear_widgets(widgets);

            build_game(widgets, gm, board, selected_size, XX, YY, turn_text, vs_ai);
        }

        // RESTART GAME
        if (restart_game) {

            restart_game = false;
            end_widgets_created = false;

            int size = gm->get_size();

            clear_widgets(widgets);

            delete gm;

            build_game(widgets, gm, board, size, XX, YY, turn_text, vs_ai);
        }

        // RETURN MENU
        if (return_menu) {

            return_menu = false;
            end_widgets_created = false;

            clear_widgets(widgets);

            delete gm;
            gm = nullptr;

            build_menu(widgets, XX, YY, start_game, selected_size, vs_ai);
        }

        // GAME OVER SCREEN
        if (gm != nullptr && turn_text != nullptr) {

        if (gm->is_game_over()) {

            if (gm->get_winner() == 1)
                turn_text->set_text("Player X won!");

            else if (gm->get_winner() == 2)
                turn_text->set_text("Player O won!");

            else
                turn_text->set_text("Draw!");
        }

        else {

            if (gm->get_current_player() == 1)
                turn_text->set_text("Current player: X");

            else
                turn_text->set_text("Current player: O");
        }
    }
    // GAME OVER BUTTONS
            if (gm != nullptr &&
                gm->is_game_over() &&
                !end_widgets_created)
            {
                end_widgets_created = true;

                Button* restart_button = new Button(XX / 2 - 220, YY - 120, 180, 60, "Restart", false, 0, 200, 0);

                Button* menu_button = new Button(XX / 2 + 40, YY - 120, 180, 60, "Menu", false, 200, 100, 0);

                restart_button->set_on_click([&]() {

                    restart_game = true;
                });

                menu_button->set_on_click([&]() {

                    return_menu = true;
                });

                widgets.push_back(restart_button);
                widgets.push_back(menu_button);
            }


            // DRAW
            gout << move_to(0,0) << color(30,30,30) << box(XX,YY);

            for (Widget* w : widgets) {
                w->draw();
            }

            gout << refresh;
        }
}

int main()
{
    const int XX = 1920;
    const int YY = 1080;

    gout.open(XX, YY);

    vector<Widget*> widgets;

    GameMaster* gm = nullptr;
    BoardWidget* board = nullptr;
    StaticText* turn_text = nullptr;

    event_loop(widgets, gm, board, XX, YY, turn_text);

    clear_widgets(widgets);

    delete gm;

    return 0;
}
