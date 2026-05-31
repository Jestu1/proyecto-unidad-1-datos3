#ifndef PILACONBICOLA_H
#define PILACONBICOLA_H

#include <iostream>
#include "bicola.h"

template <typename T>

class PilaConBicola
{
private:
    Bicola<T> miBicola;

public:
    PilaConBicola();
    ~PilaConBicola();
    bool estaVacia();
    void Apilar(T nuevoDato);
    void Desapilar();
    T Tope();
};

template <typename T>
PilaConBicola<T>::PilaConBicola()
{
}

template <typename T>
PilaConBicola<T>::~PilaConBicola()
{
}

template <typename T>
bool PilaConBicola<T>::estaVacia()
{
    return miBicola.estaVacia();
}
template <typename T>
void PilaConBicola<T>::Apilar(T nuevoDato)
{
    miBicola.encolarAlFinal(nuevoDato);
}

template <typename T>
void PilaConBicola<T>::Desapilar()
{
    miBicola.desencolarAlFinal();
}
template <typename T>
T PilaConBicola<T>::Tope()
{
    return miBicola.obtenerFinal();
}

#endif