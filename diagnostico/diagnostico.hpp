#ifndef DIAGNOSTICO_HPP
#define DIAGNOSTICO_HPP
#include <ftxui/component/component.hpp>
#include <string>
#include <vector>

using namespace std;

struct SensorData {
    string id;
    string componente;
    double valor;
    double limite;
    string severidad; // "NORMAL", "ADVERTENCIA", "CRITICO"
    string timestamp;
};

ftxui::Component crearPantallaDiagnostico();
void simularDatosSensores();
vector<SensorData> obtenerDatosOrdenadosPorSeveridad();

#endif