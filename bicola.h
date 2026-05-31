#ifndef BICOLA_H
#define BICOLA_H

#include <iostream>
#include <string>

template <typename T>
struct Nodo
{
    T dato;
    Nodo<T> *siguiente;
    Nodo<T> *anterior;

    Nodo(T nuevoDato)
    {
        dato = nuevoDato;
        siguiente = nullptr;
        anterior = nullptr;
    }
};

template <typename T>
class Bicola
{
private:
    Nodo<T> *inicio;
    Nodo<T> *final;

public:
    Bicola();
    ~Bicola();
    bool estaVacia();
    void encolarAlInicio(T nuevoDato);
    void encolarAlFinal(T nuevoDato);
    void desencolarAlInicio();
    void desencolarAlFinal();
    T obtenerInicio();
    T obtenerFinal();
};

template <typename T>
Bicola<T>::Bicola()
{
    inicio = nullptr;
    final = nullptr;
}

template <typename T>
bool Bicola<T>::estaVacia()
{
    return inicio == nullptr;
}

template <typename T>
void Bicola<T>::encolarAlInicio(T nuevoDato)
{
    Nodo<T> *nuevoNodo = new Nodo<T>(nuevoDato);
    if (estaVacia())
    {
        inicio = nuevoNodo;
        final = inicio;
    }
    else
    {
        nuevoNodo->siguiente = inicio;
        inicio->anterior = nuevoNodo;
        inicio = nuevoNodo;
    }
}
template <typename T>
void Bicola<T>::encolarAlFinal(T nuevoDato)
{
    Nodo<T> *nuevoNodo = new Nodo<T>(nuevoDato);
    if (estaVacia())
    {
        final = nuevoNodo;
            inicio = final;
    }
    else
    {
        nuevoNodo->anterior = final;
        final->siguiente = nuevoNodo;
        final = nuevoNodo;
    }
}
template <typename T>
void Bicola<T>::desencolarAlInicio()
{
    if (estaVacia())
        return;
    Nodo<T> *temporal = inicio;
    inicio = inicio->siguiente;
    if (inicio == nullptr)
        final = nullptr;
    else
        inicio->anterior = nullptr;
    delete temporal;
}
template <typename T>
void Bicola<T>::desencolarAlFinal()
{
    if (estaVacia())
        return;
    Nodo<T> *temporal = final;
    final = final->anterior;
    if (final == nullptr)
        inicio = nullptr;
    else
        final->siguiente = nullptr;
    delete temporal;
}
template <typename T>
T Bicola<T>::obtenerInicio()
{
    return inicio->dato;
}
template <typename T>
T Bicola<T>::obtenerFinal()
{
    return final->dato;
}
template <typename T>
Bicola<T>::~Bicola()
{
    while (!estaVacia())
    {
        desencolarAlInicio();
    }
}
#endif