#include <iostream>
#include <fstream>
#include <string>
#include "PilaConBicola.h"
#include "ColaConBicola.h"
#include "Item.h"

using namespace std;

string NOMBRE_ARCHIVO = "transmisiones.txt";

bool leerYEncolarTransmisiones(
    string nombreArchivo,
    ColaConBicola<Item *> &canal1,
    ColaConBicola<Item *> &canal2,
    ColaConBicola<Item *> &canal3);
void distribuirAMaquinas(
    ColaConBicola<Item *> &canal1,
    ColaConBicola<Item *> &canal2,
    ColaConBicola<Item *> &canal3,
    ColaConBicola<Item *> &escaner,
    ColaConBicola<Item *> &trituradora);
void ejecutarFaseDestruccion(ColaConBicola<Item *> &trituradora);
void ejecutarFaseGuardado(ColaConBicola<Item *> &escaner);
void invertirLoteEscaner(ColaConBicola<Item *> &escaner);
void pausarYSalir();

int main()
{
    ColaConBicola<Item *> canal1;
    ColaConBicola<Item *> canal2;
    ColaConBicola<Item *> canal3;

    ColaConBicola<Item *> escaner;
    ColaConBicola<Item *> trituradora;

    bool encontrado = leerYEncolarTransmisiones(NOMBRE_ARCHIVO, canal1, canal2, canal3);
    if (!encontrado)
    {
        pausarYSalir();
        return 0;
    }

    distribuirAMaquinas(canal1, canal2, canal3, escaner, trituradora);

    ejecutarFaseDestruccion(trituradora);

    ejecutarFaseGuardado(escaner);

    pausarYSalir();
    return 0;
}

bool leerYEncolarTransmisiones(
    string nombreArchivo,
    ColaConBicola<Item *> &canal1,
    ColaConBicola<Item *> &canal2,
    ColaConBicola<Item *> &canal3)
{
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open())
    {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        return false;
    }

    string linea;
    while (getline(archivo, linea))
    {
        if (linea.empty())
            continue;

        PilaConBicola<char> pilaControl;
        string idStr = "", canalStr = "", operacionStr = "", mensajeStr = "";
        string *campoActual = nullptr;

        for (char c : linea)
        {
            if (c == '(' || c == '[' || c == '<' || c == '{')
            {
                pilaControl.Apilar(c);
                if (c == '(')
                    campoActual = &idStr;
                if (c == '[')
                    campoActual = &canalStr;
                if (c == '<')
                    campoActual = &operacionStr;
                if (c == '{')
                    campoActual = &mensajeStr;
            }
            else if (c == ')' || c == ']' || c == '>' || c == '}')
            {
                if (!pilaControl.estaVacia())
                {
                    pilaControl.Desapilar();
                }
                campoActual = nullptr;
            }
            else if (campoActual != nullptr)
            {
                *campoActual += c;
            }
        }

        int id = stoi(idStr);
        int numCanal = stoi(canalStr);

        Item *nuevoItem = new Item(id, numCanal, operacionStr, mensajeStr);
        switch (numCanal)
        {
        case 1:
            canal1.Encolar(nuevoItem);
            break;
        case 2:
            canal2.Encolar(nuevoItem);
            break;
        case 3:
            canal3.Encolar(nuevoItem);
            break;
        default:
            cout << "Advertencia: Canal " << numCanal << " no reconocido. Registro descartado." << endl;
            delete nuevoItem;
            break;
        }
    }
    archivo.close();
    return true;
}

void invertirLoteEscaner(ColaConBicola<Item *> &escaner)
{
    PilaConBicola<Item *> pilaInversora;

    while (!escaner.estaVacia())
    {
        pilaInversora.Apilar(escaner.inicio());
        escaner.Desencolar();
    }
    while (!pilaInversora.estaVacia())
    {
        escaner.Encolar(pilaInversora.Tope());
        pilaInversora.Desapilar();
    }
}

void distribuirAMaquinas(
    ColaConBicola<Item *> &canal1,
    ColaConBicola<Item *> &canal2,
    ColaConBicola<Item *> &canal3,
    ColaConBicola<Item *> &escaner,
    ColaConBicola<Item *> &trituradora)
{
    ColaConBicola<ColaConBicola<Item *> *> ruedaCanales;

    if (!canal1.estaVacia())
        ruedaCanales.Encolar(&canal1);
    if (!canal2.estaVacia())
        ruedaCanales.Encolar(&canal2);
    if (!canal3.estaVacia())
        ruedaCanales.Encolar(&canal3);

    while (!ruedaCanales.estaVacia())
    {
        ColaConBicola<Item *> *canalActual = ruedaCanales.inicio();
        ruedaCanales.Desencolar();

        if (!canalActual->estaVacia())
        {
            Item *actual = canalActual->inicio();
            canalActual->Desencolar();

            int numCanal = actual->canal;

            switch (actual->operacion[0])
            {
            case 'G':
                escaner.Encolar(actual);
                cout << "[Canal " << numCanal << "] [ID " << actual->id << "] -> [GUARDAR]" << endl;
                break;

            case 'D':
                trituradora.Encolar(actual);
                cout << "[Canal " << numCanal << "] [ID " << actual->id << "] -> [DESTRUIR]" << endl;
                break;

            case 'I':
                cout << "[Canal " << numCanal << "] [ID " << actual->id
                     << "] -> [INVERTIR] Anomalia detectada. Invirtiendo lote del Escaner..." << endl;

                invertirLoteEscaner(escaner);
                delete actual;
                break;
            }

            if (!canalActual->estaVacia())
            {
                ruedaCanales.Encolar(canalActual);
            }
        }
    }
    cout << endl;
}

void ejecutarFaseDestruccion(ColaConBicola<Item *> &trituradora)
{
    cout << "====================================== " << endl;
    cout << " REGISTROS ELIMINADOS" << endl;
    cout << "====================================== " << endl;

    while (!trituradora.estaVacia())
    {
        Item *eliminado = trituradora.inicio();
        trituradora.Desencolar();

        cout << "ELIMINADO: [" << eliminado->id << "]" << endl;

        delete eliminado;
    }
    cout << endl;
}

void ejecutarFaseGuardado(ColaConBicola<Item *> &escaner)
{
    cout << "====================================== " << endl;
    cout << " REGISTROS GUARDADOS (DESCIFRADOS)" << endl;
    cout << "====================================== " << endl;

    while (!escaner.estaVacia())
    {
        Item *guardado = escaner.inicio();
        escaner.Desencolar();

        PilaConBicola<char> inversorTexto;
        for (char c : guardado->mensaje)
        {
            inversorTexto.Apilar(c);
        }

        string mensajeDescifrado = "";
        while (!inversorTexto.estaVacia())
        {
            mensajeDescifrado += inversorTexto.Tope();
            inversorTexto.Desapilar();
        }

        cout << "[ID " << guardado->id << "] " << mensajeDescifrado << endl;

        delete guardado;
    }
}
void pausarYSalir()
{
    cout << "\nPresiona ENTER para salir...";
    cin.ignore();
    cin.get();
}