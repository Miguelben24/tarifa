#include <iostream>
using namespace std;

class Nodo {
private:
    int valor;
    Nodo *sig;
public:
    Nodo(int v) {
        valor = v;
        sig = NULL;
    }
    int RetValor() {
        return valor;
    }
    void UnirCon(Nodo *n) {
        sig = n;
    }
    Nodo* RetSig() {
        return sig;
    }
};

class Cola {
private:
    Nodo *prim;
    Nodo *ult;
public:
    Cola() {
        prim = NULL;
        ult = NULL;
    }

    void Insertar(int v) {
        Nodo *n = new Nodo(v);
        if (ult == NULL) {
            prim = n;
            ult = n;
        } else {
            ult->UnirCon(n);
            ult = n;
        }
    }

    void Eliminar() {
        if (prim != NULL) {
            Nodo *aux = prim;
            prim = prim->RetSig();
            if (prim == NULL)
                ult = NULL;
            delete aux;
        }
    }

    int RetPrimero() {
        if (prim != NULL)
            return prim->RetValor();
        return -1;
    }

    bool EstaVacia() {
        return prim == NULL;
    }
};

int main() {
    Cola cola;
    int n, tipo, distancia;

    cout << "Cantidad de usuarios: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nUsuario " << i + 1 << endl;

        cout << "Tipo (1=Estudiante, 2=Adulto, 3=Adulto mayor): ";
        cin >> tipo;

        cout << "Distancia (km): ";
        cin >> distancia;

        int dato = tipo * 1000 + distancia;
        cola.Insertar(dato);
    }

    float tarifa = 1.5;

    while (!cola.EstaVacia()) {
        int dato = cola.RetPrimero();

        int tipo = dato / 1000;
        int distancia = dato % 1000;

        float total = distancia * tarifa;

        if (tipo == 1) {
            total *= 0.5;
        } else if (tipo == 3) {
            total *= 0.7;
        }

        cout << "\nUsuario procesado:";
        cout << "\nTipo: " << tipo;
        cout << "\nDistancia: " << distancia;
        cout << "\nTotal a pagar: S/ " << total << endl;

        cola.Eliminar();
    }

    return 0;
}
