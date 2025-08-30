#include <iostream>
#include <memory>
#include <string>

using namespace std;

//   interfaz strategy
class EstrategiaRuta {
public:
    virtual ~EstrategiaRuta() = default;
    virtual void calculaRuta(const string& origen, const string& destino) = 0;
};

//  concrete strategies
class RutaPeaton : public EstrategiaRuta {
    public:
        void calculaRuta(const string& origen, const string& destino) override {
            cout << "calculando ruta PEATONAL desde " << origen << " hasta " << destino << endl;
            cout << "Ruta: Plaza -> Calle Principal -> " << destino << endl;
        }
};

class RutaCoche : public EstrategiaRuta {
    public:
        void calculaRuta(const string& origen, const string& destino) override {
            cout << "calculando ruta en COCHE desde " << origen << " hasta " << destino << endl;
            cout << "Ruta: Autopista -> Avenida -> " << destino << endl;
        }
};

class RutaTransportePublico : public EstrategiaRuta {
    public:
        void calculaRuta(const string& origen, const string& destino) override {
            cout << "calculando ruta en TRANSPORTE PUBLICO desde " << origen << " hasta " << destino << endl;
            cout << "Ruta: parada de colectivo -> Estacion -> " << destino << endl;
        }
};

// context
class Navegador {
    private:
        unique_ptr<EstrategiaRuta> estrategia; //puntero inteligente a strategy
    public:
        //cambiar estrategia ao vivo
        void setEstrategia(unique_ptr<EstrategiaRuta> nuevaEstrategia) {
            estrategia = move(nuevaEstrategia);
        }

        //delegar calculo de ruta a la estrategia activa
        void calcula(const string& origen, const string& destino) {
            if (estrategia)
            {
                estrategia->calculaRuta(origen, destino);
            }
            else
            {
                cout << "No se definio una estrategia de ruta." << endl;
            }
        }
};

//  cliente (main)
int main() {
    Navegador gps;
    string origen = "Casa";
    string destino = "Universidad";

    int opcion;
    cout << "Seleccione medio de transporte: \n";
    cout << "1. Peaton\n2.  Coche\n3.  Transporte Publico\nopcion: ";
    cin >> opcion;

    switch (opcion)
    {
    case 1:
        gps.setEstrategia(make_unique<RutaPeaton>());
        break;
    case 2:
        gps.setEstrategia(make_unique<RutaCoche>());
        break;
    case 3:
        gps.setEstrategia(make_unique<RutaTransportePublico>());
        break;
    default:
        cout << "Opcion invalida." << endl;
        return 0;
    }

    gps.calcula(origen, destino);

    return 0;
    
}