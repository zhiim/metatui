#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <string>
#include <vector>

using namespace ftxui;

int main() {
    // Tab Selection
    std::vector<std::string> tab_names = {"Overview",    "Proxies", "Rules",
                                          "Connections", "Logs",    "Config"};
    int tab_selected = 0;
    auto tab_toggle = Toggle(&tab_names, &tab_selected);

    // Tab Overview
    std::vector<std::string> tab_1_entries{
        "Forest",
        "Water",
        "I don't know",
    };
    int tab_1_selected = 0;

    std::vector<std::string> tab_2_entries{
        "Hello",
        "Hi",
        "Hay",
    };
    int tab_2_selected = 0;

    std::vector<std::string> tab_3_entries{
        "Table",
        "Nothing",
        "Is",
        "Empty",
    };
    int tab_3_selected = 0;
    auto tab_container = Container::Tab(
        {
            Radiobox(&tab_1_entries, &tab_1_selected),
            Radiobox(&tab_2_entries, &tab_2_selected),
            Radiobox(&tab_3_entries, &tab_3_selected),
        },
        &tab_selected);

    auto container = Container::Vertical({
        tab_toggle,
        tab_container,
    });

    auto screen = ScreenInteractive::TerminalOutput();
    auto renderer = Renderer(container, [&] {
        return vbox({
                   tab_toggle->Render(),
                   separator(),
                   tab_container->Render(),
               }) |
               border;
    });
    auto main_ui = CatchEvent(renderer, [&](Event event) {
        if (event == Event::Character('q')) {
            screen.ExitLoopClosure()();
            return true;
        }
        return false;
    });

    screen.Loop(main_ui);
}
