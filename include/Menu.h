//Menu
#ifndef MENU_H
#define MENU_H
#include "raylib.h"

class Menu{
    private:
        int opc;
        int estadoMenu; //0=menu principal, 1= submenu modo manual

    public:
        Menu();
        void dibujar();
        int seleccion();
        void reiniciar();
        static bool botonVolver();
        bool clicBoton=false;
};

#endif
