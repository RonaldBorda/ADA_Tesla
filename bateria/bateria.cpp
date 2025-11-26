#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include "bateria.hpp"

using namespace ftxui;
using namespace std;

Component crearPantallaBateria(function<void()> volverCallback) {
    // Estado interno
    auto mostrar_resultados = make_shared<bool>(true); // Siempre mostrar resultados
    auto nivel_bateria = make_shared<int>(75);
    
    // SIMULAMOS que los botones fueron presionados (para mostrar los resultados)
    *mostrar_resultados = true;
    
    return Renderer([=] {
        vector<Element> contenido;
        
        // Título principal
        contenido.push_back(text("🚗 SISTEMA INTELIGENTE DE BATERÍA TESLA") | bold | center | color(Color::Red));
        contenido.push_back(separator());
        
        // Información del viaje predefinido
        contenido.push_back(text("VIAJE PROGRAMADO: LIMA → AREQUIPA") | bold | color(Color::Cyan));
        contenido.push_back(text("Distancia: 1,025 km • Tiempo estimado: 14 hrs"));
        contenido.push_back(text("Clima: Despejado • Temperatura: 22°C"));
        contenido.push_back(separator());
        
        // GRÁFICO DE BATERÍA ASCII
        string barra_bateria = "";
        int bloques = (*nivel_bateria) / 5;
        for (int i = 0; i < 20; i++) {
            if (i < bloques) {
                if (*nivel_bateria > 70) barra_bateria += "█";
                else if (*nivel_bateria > 30) barra_bateria += "▓";
                else barra_bateria += "▒";
            } else {
                barra_bateria += "░";
            }
        }
        
        contenido.push_back(hbox({
            text("Nivel de batería: "),
            text(to_string(*nivel_bateria) + "%") | color(
                *nivel_bateria > 70 ? Color::Green : 
                *nivel_bateria > 30 ? Color::Yellow : Color::Red
            ),
            text(" [" + barra_bateria + "]")
        }));
        
        // ESTADO DE CARGA
        contenido.push_back(separator());
        contenido.push_back(text("ESTACIONES DE CARGA EN RUTA:") | bold | color(Color::Cyan));
        
        // Mapa ASCII de la ruta
        contenido.push_back(vbox({
            text("LIMA ────[45km]────> ICA ────[180km]────> NAZCA"),
            text("  │                    │                    │"),
            text("  │                    │                    │"),
            text("CARGA 1            CARGA 2            CARGA 3"),
            text("  $0.28/kWh         $0.32/kWh         $0.25/kWh")
        }) | color(Color::GrayLight));
        
        contenido.push_back(separator());
        
        // BOTÓN SIMULADO (solo visual, no funcional)
        contenido.push_back(
            hbox({
                text("🔋 SIMULACIÓN COMPLETADA - "),
                text("RUTA ÓPTIMA CALCULADA") | bold | color(Color::Green)
            }) | center
        );
        
        contenido.push_back(separator());
        
        // RESULTADOS DE SIMULACIÓN (siempre visibles)
        if (*mostrar_resultados) {
            contenido.push_back(text("🎯 RESULTADOS DE SIMULACIÓN - ESTRATEGIA ÓPTIMA") | bold | color(Color::Green));
            contenido.push_back(separator());
            
            // Estrategia óptima
            contenido.push_back(text("RECOMENDACIÓN:") | bold);
            contenido.push_back(text("• Cargar en NAZCA (45 min) - $0.25/kWh"));
            contenido.push_back(text("• Carga rápida en AREQUIPA (20 min) - $0.30/kWh"));
            contenido.push_back(text("• Evitar ICA - precios elevados"));
            
            contenido.push_back(separator());
            
            // Métricas de rendimiento
            contenido.push_back(hbox({
                vbox({
                    text("⚡ CONSUMO ENERGÉTICO") | center,
                    separator(),
                    text("285 Wh/km") | bold | color(Color::Cyan) | center,
                    text("+5% eficiente") | color(Color::Green) | center
                }) | border | flex,
                
                text(" "),
                
                vbox({
                    text("💰 COSTO TOTAL") | center,
                    separator(),
                    text("$45.60") | bold | color(Color::Green) | center,
                    text("-15% vs promedio") | color(Color::Green) | center
                }) | border | flex,
                
                text(" "),
                
                vbox({
                    text("⏱️ TIEMPO TOTAL") | center,
                    separator(),
                    text("14h 20m") | bold | color(Color::Yellow) | center,
                    text("+35 min carga") | color(Color::GrayLight) | center
                }) | border | flex
            }));
            
            // GRÁFICO DE EFICIENCIA
            contenido.push_back(separator());
            contenido.push_back(text("EFICIENCIA DE BATERÍA EN RUTA:") | bold);
            contenido.push_back(vbox({
                text("100% ────┐"),
                text("         │████████▊"),
                text(" 75%     │███████████████▌"),
                text("         │█████████████████████▎"),
                text(" 50%     │██████████████████████████"),
                text("         │███████████████████████████████"),
                text(" 25%     │████████████████████████████████████"),
                text("         └────────────────────────────────────"),
                text("          Lima    Ica   Nazca   Arequipa")
            }) | color(Color::BlueLight));
            
            contenido.push_back(separator());
            contenido.push_back(text("✅ Vida útil proyectada: +2.3 años • Reducción de desgaste: 18%") | color(Color::Green));
        }
        
        contenido.push_back(separator());
        contenido.push_back(text("Presione 'M' para volver al menú principal • Tesla Navigation System v2.1") | color(Color::GrayLight) | center);
        
        return vbox(contenido) | border | frame;
    });
}