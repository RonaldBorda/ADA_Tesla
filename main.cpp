#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include "diagnostico/diagnostico.hpp"
//#include "navegacion/navegacion.hpp"
#include "bateria/bateria.hpp"
//#include "recursos/recursos.hpp"
#include <vector>
#include <string>
using namespace ftxui;

int main() {
    ScreenInteractive screen = ScreenInteractive::Fullscreen();

    // ───────────────────────────────────────────────
    //  TITULO ASCII
    // ───────────────────────────────────────────────
    auto titulo_tesla = vbox({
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
  int pantalla_actual = 0; // 0 = menú principal
    
    // ───────────────────────────────────────────────
    //  MENÚ PRINCIPAL
    // ───────────────────────────────────────────────
    auto menu_container = Container::Vertical({});
    
    std::vector<std::string> opciones_menu = {
        "🚗 Navegación y Planificación de Rutas",
        "🔋 Gestión Inteligente de Batería", 
        "🔧 Diagnóstico Predictivo de Fallos",
        "⚡ Asignación de Recursos",
        "❌ Salir del Sistema"
    };

    for (int i = 0; i < opciones_menu.size(); ++i) {
        menu_container->Add(Button(opciones_menu[i], [&, i] {
            if (i == 4) screen.Exit();
            else pantalla_actual = i + 1;
        }));
    }

    auto volverAlMenu = [&] { pantalla_actual = 0; };

    // ───────────────────────────────────────────────
    //  RENDERIZADOR PRINCIPAL CORREGIDO
    // ───────────────────────────────────────────────
    auto renderizador_principal = Renderer(menu_container, [&] {
        if (pantalla_actual == 0) {
            return vbox({
                titulo_tesla | center,
                separator(),
                auto_ascii | center,
                separator(),
                text("SISTEMA DE NAVEGACIÓN TESLA ACTIVADO") | bold | color(Color::Cyan) | center,
                text("¿En qué puedo ayudarte hoy?") | color(Color::White) | center,
                separator(),
                menu_container->Render() | frame | center,
                separator(),
                text("Navegación: ↑ ↓ • Seleccionar: ENTER • Salir: ESC") | color(Color::GrayLight) | center,
                text("Desde cualquier pantalla: Presiona 'M' para volver al menú") | color(Color::GrayLight) | center
            }) | border | center;
        } else {
            Component pantalla_activa;
            
            switch(pantalla_actual) {
                case 1:
                    pantalla_activa = Renderer([] { 
                        return text("Navegación - No implementada"); 
                    });
                    break;
                    
                case 2:
                    // ✅ BATERÍA - INTEGRACIÓN CORRECTA
                    {
                        auto bateria_component = crearPantallaBateria(volverAlMenu);
                        pantalla_activa = bateria_component;
                    }
                    break;
                    
                case 3:
                    // DIAGNÓSTICO - igual que antes
                    pantalla_activa = crearPantallaDiagnostico();
                    break;
                    
                case 4:
                    pantalla_activa = Renderer([] { 
                        return text("Recursos - No implementada"); 
                    });
                    break;
                    
                default:
                    pantalla_activa = Renderer([] { 
                        return text("Error - Pantalla no encontrada"); 
                    });
            }
            
            return pantalla_activa->Render();
        }
    });

    // ───────────────────────────────────────────────
    //  NAVEGACIÓN
    // ───────────────────────────────────────────────
    auto con_navegacion = CatchEvent(renderizador_principal, [&](Event evento) {
        if ((evento == Event::Character('m') || evento == Event::Character('M')) && pantalla_actual != 0) {
            pantalla_actual = 0;
            return true;
        }
        return false;
    });

    screen.Loop(con_navegacion);
    return 0;
}