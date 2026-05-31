#ifndef ITEM_H
#define ITEM_H

#include <string>

using namespace std;


class Item {
public:
    int id;
    int canal;
    string operacion;
    string mensaje;

    Item(int id, int canal, std::string operacion, std::string mensaje) {
        this->id = id;
        this->canal = canal;
        this->operacion = operacion; 
        this->mensaje = mensaje;
    }
};

#endif