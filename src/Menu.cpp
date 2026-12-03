#include "Menu.h"

Menu::Menu(){
    opc = 0;
     estadoMenu = 0; // Empezamos en el menú principal
}

void Menu::dibujar(){
    if(estadoMenu==0){
        DrawText("8-PUZZLE", 300, 100, 40, BLACK);
    
        DrawRectangleRounded(Rectangle{ 230, 190, 340, 40 }, 0.4f, 10, PURPLE);
        DrawText("1. Ver puntuaciones", 250, 200, 25, BLACK);
    
        DrawRectangleRounded(Rectangle{ 230, 240, 340, 40 }, 0.4f, 10, PURPLE);
        DrawText("2. Modo Manual", 250, 250, 25, BLACK);
    
        DrawRectangleRounded(Rectangle{ 230, 290, 340, 40 }, 0.4f, 10, PURPLE);
        DrawText("3. Modo Inteligente", 250, 300, 25, BLACK);
    }else if(estadoMenu==1){
         // SUBMENÚ MANUAL
        DrawText("MODO MANUAL", 300, 100, 40, BLACK);

        DrawRectangleRounded(Rectangle{ 230, 190, 340, 40 }, 0.4f, 10, PURPLE);
        DrawText("1. Facil (Sin tiempo)", 250, 200, 25, BLACK);

        DrawRectangleRounded(Rectangle{ 230, 240, 340, 40 }, 0.4f, 10, PURPLE);
        DrawText("2. Dificil (Contra reloj)", 250, 250, 25, BLACK);

        // Llamamos a tu función para dibujar el botón de volver
        botonVolver(); 
    }
}

int Menu::seleccion(){
    Vector2 mouse = GetMousePosition();
    int opcionDevuelta = 0;
    clicBoton=false;  // Reiniciamos el estado del clic del botón

    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if(estadoMenu == 0){ // clics en el menu principal
            if(mouse.x >= 250 && mouse.x <= 550 && mouse.y >= 200 && mouse.y <= 230){
                opc = 1; clicBoton = true; // puntajes
            } else if(mouse.x >= 250 && mouse.x <= 550 && mouse.y >= 250 && mouse.y <= 280){
                estadoMenu = 1; clicBoton = true; // entrar al submenú
            } else if(mouse.x >= 250 && mouse.x <= 550 && mouse.y >= 300 && mouse.y <= 330){
                opc = 3; clicBoton = true; // modo inteligente
            }
        }
        else if(estadoMenu == 1){ // clics en el submenú manual
            if(mouse.x >= 250 && mouse.x <= 550 && mouse.y >= 200 && mouse.y <= 230){
                opc = 2; // Fácil
                estadoMenu = 0;
                clicBoton = true;
            } else if(mouse.x >= 250 && mouse.x <= 550 && mouse.y >= 250 && mouse.y <= 280){
                opc = 4; // Difícil
                estadoMenu = 0;
                clicBoton = true;
            } else if(botonVolver()){
                estadoMenu = 0; clicBoton = true;// regresar al menú principal
            }
        }
    }

    opcionDevuelta = opc;
    opc = 0;
    return opcionDevuelta;
}

void Menu::reiniciar(){
    opc = 0;
    estadoMenu=0;
}

bool Menu::botonVolver(){
    DrawRectangleRounded(Rectangle{ 20, 540, 60, 40 }, 0.2f, 10, LIGHTGRAY);
    DrawText("<-", 38, 550, 20, BLACK);
    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (mouse.x >= 20 && mouse.x <= 80 && mouse.y >= 540 && mouse.y <= 580) {
            return true; // Se hizo clic
        }
    }
    return false;
}
