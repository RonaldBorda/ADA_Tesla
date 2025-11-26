#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/util/ref.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <ctime>
#include <sstream>
#include <iomanip>
#include "diagnostico.hpp"

using namespace ftxui;
using namespace std;

// formatear numero
string formatoDouble(double valor) {
    stringstream ss;
    ss << fixed << setprecision(1) << valor;
    return ss.str();
}

Element crearTabla(const vector<SensorData>& sensores, const string& titulo) {
    Elements filas;
    
    // Título de la tabla
    filas.push_back(text(titulo) | bold | color(Color::White) | center);
    filas.push_back(separator());
    
    // Cabecera de la tabla
    auto cabecera = hbox({
        text(" SENSOR     ") | bold | size(WIDTH, EQUAL, 12),
        text(" COMPONENTE ") | bold | size(WIDTH, EQUAL, 12), 
        text(" VALOR  ") | bold | size(WIDTH, EQUAL, 8),
        text(" LÍMITE ") | bold | size(WIDTH, EQUAL, 8),
        text(" ESTADO    ") | bold | size(WIDTH, EQUAL, 12),
        text(" FECHA / HORA   ") | bold | size(WIDTH, EQUAL, 16)
    });
    filas.push_back(cabecera);
    filas.push_back(separator());
    
    // Filas de datos
    for (const auto& sensor : sensores) {
        Color colorSeveridad = sensor.severidad == "CRITICO" ? Color::Red : 
                              sensor.severidad == "ADVERTENCIA" ? Color::Yellow : Color::Green;
        
        auto fila = hbox({
            text(" " + sensor.id) | size(WIDTH, EQUAL, 12),
            text(" " + sensor.componente) | size(WIDTH, EQUAL, 12),
            text(" " + formatoDouble(sensor.valor)) | size(WIDTH, EQUAL, 8),
            text(" " + formatoDouble(sensor.limite)) | size(WIDTH, EQUAL, 8),
            text(" " + sensor.severidad) | color(colorSeveridad) | size(WIDTH, EQUAL, 12),
            text(" " + sensor.timestamp) | size(WIDTH, EQUAL, 16)
        });
        
        filas.push_back(fila);
    }
    
    return vbox(filas) | border;
}

// tablaHash
unordered_map<string, SensorData> tablaHashSensores;
vector<SensorData> datosOriginales;

// quickSort
int particion(vector<SensorData>& datos, int low, int high) {
    auto valorSeveridad = [](const string& s) {
        if (s == "CRITICO") return 3;
        if (s == "ADVERTENCIA") return 2;
        return 1;
    };
    
    SensorData pivot = datos[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (valorSeveridad(datos[j].severidad) > valorSeveridad(pivot.severidad)) {
            i++;
            swap(datos[i], datos[j]);
        }
    }
    swap(datos[i + 1], datos[high]);
    return i + 1;
}

void quicksort(vector<SensorData>& datos, int low, int high) {
    if (low < high) {
        int pi = particion(datos, low, high);
        quicksort(datos, low, pi - 1);
        quicksort(datos, pi + 1, high);
    }
}

void simularDatosSensores() {
    vector<SensorData> sensores = {
        {"SENSOR_A", "Motor", 85.5, 90.0, "NORMAL", "2025-11-15 10:30"},
        {"SENSOR_B", "Frenos", 45.2, 40.0, "ADVERTENCIA", "2025-11-15 10:31"},
        {"SENSOR_C", "Batería", 95.1, 95.0, "CRITICO", "2025-11-15 11:32"},
        {"SENSOR_D", "Neumáticos", 32.1, 35.0, "NORMAL", "2025-10-15 10:33"},
        {"SENSOR_E", "Temperatura", 105.2, 100.0, "CRITICO", "2025-10-15 10:34"},
        {"SENSOR_F", "Suspensión", 78.9, 80.0, "NORMAL", "2025-01-15 09:35"}
    };
    
    datosOriginales = sensores;
    
    for (const auto& sensor : sensores) {
        tablaHashSensores[sensor.id] = sensor;
    }
    
}

vector<SensorData> obtenerDatosOrdenados() {
    vector<SensorData> datos = datosOriginales;
    if (!datos.empty()) {
        quicksort(datos, 0, datos.size() - 1);
    }
    return datos;
}

Component crearPantallaDiagnostico() {
    simularDatosSensores();
    auto datosOrdenados = obtenerDatosOrdenados();
    
    int criticos = 0, advertencias = 0, normales = 0;
    for (const auto& sensor : datosOrdenados) {
        if (sensor.severidad == "CRITICO") criticos++;
        else if (sensor.severidad == "ADVERTENCIA") advertencias++;
        else normales++;
    }
    
    return Renderer([=] {
        Elements contenido;
    
        contenido.push_back(text("Diagnóstico Predictivo") | bold | center | color(Color::Red));
        contenido.push_back(separator());
        
        contenido.push_back(text("Reporte:") | bold | color(Color::Cyan));
        contenido.push_back(hbox({
            text(" CRÍTICOS: " + to_string(criticos)) | color(Color::Red) | flex,
            text(" ADVERTENCIAS: " + to_string(advertencias)) | color(Color::Yellow) | flex,
            text(" NORMALES: " + to_string(normales)) | color(Color::Green) | flex
        }));
        contenido.push_back(separator());
        
        // SECCIÓN 1: DATOS SIN ORDENAR - CON TABLA
        contenido.push_back(crearTabla(datosOriginales, "Datos detectados por los sensores:"));
        contenido.push_back(separator());
        
        // SECCIÓN 2: ORDENAMIENTO POR QUICKSORT - CON TABLA
        contenido.push_back(crearTabla(datosOrdenados, "Ordenamiento por QuickSort: CRÍTICO → ADVERTENCIA → NORMAL"));
        contenido.push_back(separator());
        
        // INFORMACIÓN TÉCNICA
        contenido.push_back(hbox({
            text("Precaución: ") | bold,
            text("Realizar los mantenimientos preventivos.") | color(Color::Green)
        }) | center);
        
        contenido.push_back(separator());
        contenido.push_back(text("Presiona 'M' para volver al menú") | color(Color::Yellow) | center);
        
        return vbox(contenido) | border | center;
    });
}