#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include "diagnostico/diagnostico.hpp"
//#include "navegacion/navegacion.hpp"
//#include "bateria/bateria.hpp"
//#include "recursos/recursos.hpp"
#include <vector>
#include <string>
using namespace ftxui;

int main() {
    ScreenInteractive screen = ScreenInteractive::Fullscreen();

    // ───────────────────────────────────────────────
    //  TITULO ASCII
    // ───────────────────────────────────────────────
    auto titulo = vbox({
        text("                                      .         .                                                                            ") | color(Color::Blue) | bold,                          
        text("         ,8.       ,8.           ,o888888o.     8 888888888o.      8 8888888888   8 8888                   `8.`8888.      ,8'") | color(Color::Blue) | bold,
        text("        ,888.     ,888.       . 8888     `88.   8 8888    `^888.   8 8888         8 8888                    `8.`8888.    ,8' ") | color(Color::Blue) | bold,
        text("       .`8888.   .`8888.     ,8 8888       `8b  8 8888        `88. 8 8888         8 8888                     `8.`8888.  ,8'  ") | color(Color::Blue) | bold,
        text("      ,8.`8888. ,8.`8888.    88 8888        `8b 8 8888         `88 8 8888         8 8888                      `8.`8888.,8'   ") | color(Color::Blue) | bold,
        text("     ,8'8.`8888,8^8.`8888.   88 8888         88 8 8888          88 8 888888888888 8 8888                       `8.`88888'    ") | color(Color::Blue) | bold,
        text("    ,8' `8.`8888' `8.`8888.  88 8888         88 8 8888          88 8 8888         8 8888                       .88.`8888.    ") | color(Color::Blue) | bold,
        text("   ,8'   `8.`88'   `8.`8888. 88 8888        ,8P 8 8888         ,88 8 8888         8 8888                      .8'`8.`8888.   ") | color(Color::Blue) | bold,
        text("  ,8'     `8.`'     `8.`8888.`8 8888       ,8P  8 8888        ,88' 8 8888         8 8888                     .8'  `8.`8888.  ") | color(Color::Blue) | bold,
        text(" ,8'       `8        `8.`8888.` 8888     ,88'   8 8888    ,o88P'   8 8888         8 8888                    .8'    `8.`8888. ") | color(Color::Blue) | bold,
        text(",8'         `         `8.`8888.  `8888888P'     8 888888888P'      8 888888888888 8 888888888888           .8'      `8.`8888.") | color(Color::Blue) | bold
    });

    // ───────────────────────────────────────────────
    //  ASCII CAR
    // ───────────────────────────────────────────────
    auto auto_ascii = vbox({
        text("   ▄▐▀▀▀▀▀▀▀▀▀▀▀▌▄    ") | color(Color::White),
        text(" ▄▄▄█▄▄▄▄▄▄▄▄▄▄▄█▄▄▄  ") | color(Color::White),
        text(" █▄█░░█▓█▓█▓█▓█░░█▄█  ") | color(Color::White),
        text(" ▓▓█▀███████████▀█▓▓  ") | color(Color::White),
        text(" ▓▓▀▀           ▀▀▓▓  ") | color(Color::White)
    });

    // ───────────────────────────────────────────────
    //  MENU CON BOTONES (ALTERNATIVA)
    // ───────────────────────────────────────────────
    int pantalla_actual = 0;
    
    auto menu_container = Container::Vertical({});
    std::vector<Component> buttons;
    std::vector<std::string> menu_items = {
        "Navegación y Planificación de Rutas",
        "Gestión Inteligente de Batería",
        "Diagnóstico Predictivo de Fallos", 
        "Asignación de Recursos",
        "Salir"
    };

    for (int i = 0; i < menu_items.size(); ++i) {
        buttons.push_back(Button(menu_items[i], [&, i] {
            if (i == 4) screen.Exit();
            else pantalla_actual = i + 1;
        }));
        menu_container->Add(buttons[i]);
    }

    auto renderer = Renderer(menu_container, [&] {
    if (pantalla_actual == 0) {
        // Menú principal - DEBES RETORNAR algo aquí
        return vbox({
            titulo | center,
            separator(),
            auto_ascii | center,
            separator(),
            text("Sistema activado, ¿en qué puedo ayudarte hoy?") | bold | color(Color::Cyan) | center,
            separator(),
            menu_container->Render() | frame | center,
            separator(),
            text("Use ↑ ↓ para navegar, Enter para seleccionar") | color(Color::GrayLight) | center
        }) | border;
    } else {
        Component pantalla;
        switch(pantalla_actual) {
            //case 1: pantalla = crearPantallaNavegacion(); break;
            //case 2: pantalla = crearPantallaBateria(); break;
            case 3: pantalla = crearPantallaDiagnostico(); break;
            //case 4: pantalla = crearPantallaRecursos(); break;
            default: pantalla = Renderer([] { return text("Error"); }); // Caso por defecto
        }
        return pantalla->Render();
    }
});

    auto with_navigation = CatchEvent(renderer, [&](Event event) {
        if (event == Event::Character('m') || event == Event::Character('M')) {
            pantalla_actual = 0;
            return true;
        }
        return false;
    });

    screen.Loop(with_navigation);
    return 0;
}