#ifndef COLACONBICOLA_H
#define COLACONBICOLA_H

#include <iostream>
#include "bicola.h"

template <typename T>
class ColaConBicola
{
private:
    Bicola<T> miBicola;

public:
    ColaConBicola();
    ~ColaConBicola();
    bool estaVacia();
    void Encolar(T nuevoDato);
    void Desencolar();
    T inicio();
};

template <typename T>
ColaConBicola<T>::ColaConBicola()
{
}

template <typename T>
ColaConBicola<T>::~ColaConBicola()
{
}

template <typename T>
bool ColaConBicola<T>::estaVacia()
{
    return miBicola.estaVacia();
}

template <typename T>
void ColaConBicola<T>::Encolar(T nuevoDato)
{
    miBicola.encolarAlFinal(nuevoDato);
}

template <typename T>
void ColaConBicola<T>::Desencolar()
{
    miBicola.desencolarAlInicio();
}

template <typename T>
T ColaConBicola<T>::inicio()
{
    return miBicola.obtenerInicio();
}

#endif