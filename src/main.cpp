#include "raylib.h"
#include "Menu.h"
#include "Tablero.h"
#include "ModoInteligente.h"
#include "Puntajes.h"
#include "Solucionador.h"
#include "Nivel.h"
#include <string>
#include <cstdlib>
#include <ctime>

// Se agregaron highlightFila y highlightCol para el resaltado
void DibujarTablero(const Tablero& tablero, int offsetX, int offsetY, int highlightFila = -1, int highlightCol = -1) {
    int tamCelda = 100;
    int margen = 2;
    int margenExterior = 6;
    
    Rectangle bordeRect = {(float)(offsetX - margenExterior), (float)(offsetY - margenExterior), (float)(tamCelda * 3 + margenExterior *2), (float)(tamCelda * 3 + margenExterior * 2)};
    DrawRectangleRounded(bordeRect, 0.1f, 10, DARKPURPLE);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int num = tablero.getCelda(i, j);
            
            Rectangle rect = {(float)(offsetX + j * tamCelda + margen), (float)(offsetY + i * tamCelda + margen), (float)(tamCelda - margen * 2), (float)(tamCelda - margen * 2)};
            
            if (num != 0) {
                DrawRectangleRounded(rect, 0.2f, 10, PURPLE);
                const char* texto = TextFormat("%d", num);
                int anchoTexto = MeasureText(texto, 40);
                DrawText(texto, rect.x + (rect.width - anchoTexto) / 2, rect.y + (rect.height - 40) / 2, 40, BLACK);
            }
            
            // Si esta es la celda sugerida, le dibujamos un borde amarillo
            if (i == highlightFila && j == highlightCol) {
                DrawRectangleLinesEx(rect, 4, YELLOW);
            }
        }
    }
}

int main(){
    //Inicializar semilla aleatoria 
    srand((unsigned)time(nullptr));

    InitWindow(880, 600, "8-Puzzle");
    //Audio
    InitAudioDevice();
    SetTargetFPS(60);

    Sound sonidoClick = LoadSound("sound/click.wav");
    Sound sonidoDeslizar = LoadSound("sound/deslizar.wav");
    Sound sonidoVictoria = LoadSound("sound/victoria.wav");
    Sound sonidoDerrota = LoadSound("sound/derrota.wav");
    Music musicaReloj = LoadMusicStream("sound/cronometro.wav");
    musicaReloj.looping  = false;
    
    Menu menu;
    Tablero tablero;
    ModoInteligente modoInteligente;
    NivelFacil nivelFacil;
    NivelDificil nivelDificil;
    Nivel* nivelActual = &nivelFacil;
    tablero.inicializarAleatorio(nivelActual->getMezclas());

    int estadoActual = 0;  //variable para saber la pantalla
    bool juegoTerminado = false;
    bool perdioPorTiempo = false; 
    bool relojActivo = false;
    float tiempoInicio = 0.0f;
    float tiempoLimite = 60.0f;

    bool pidiendoAlias = false;
    std::string aliasJugador = "";

    int sugerenciaFila = -1;
    int sugerenciaCol = -1;
    bool haySugerencia = false;
    std::string mensajeSugerencia = "";

    while(!WindowShouldClose()){
        UpdateMusicStream(musicaReloj); //necesario para que la musica suene
        BeginDrawing();
        ClearBackground(RAYWHITE);
        //detiene el cronometro
        if ((juegoTerminado || estadoActual != 2) && IsMusicStreamPlaying(musicaReloj)) {
            StopMusicStream(musicaReloj);
        }
        //menu
        if(estadoActual == 0){
            menu.dibujar();
            int opcionElegida = menu.seleccion();
            if(menu.clicBoton) PlaySound(sonidoClick); //reproduce el sonido del click del mouse
            if (opcionElegida != 0){
                estadoActual = opcionElegida; 
                menu.reiniciar(); 
                
                if(estadoActual == 2 || estadoActual == 4){
                    StopMusicStream(musicaReloj);
                    if (estadoActual == 4) { 
                        nivelActual = &nivelDificil;
                        relojActivo = true;
                        tiempoInicio = GetTime();
                        PlayMusicStream(musicaReloj);
                    } else { 
                        nivelActual = &nivelFacil;
                        relojActivo = false;
                    }
                    
                    tablero.inicializarAleatorio(nivelActual->getMezclas());
                    juegoTerminado = false; 
                    perdioPorTiempo = false;
                    pidiendoAlias = false;
                    aliasJugador = "";
                    haySugerencia = false;
                    sugerenciaFila = -1;
                    sugerenciaCol = -1;
                    mensajeSugerencia = "";

                    estadoActual = 2;
                }

                if(estadoActual == 3){
                    relojActivo = false;
                    nivelActual = &nivelFacil; //modo inteligente no tiene cronometro
                    modoInteligente.reiniciar(nivelActual->getMezclas());
                }
            }
        }
        //puntuaciones
        else if(estadoActual == 1){
            DrawText("MEJORES PUNTAJES", 300, 50, 30, BLACK);
            std::vector<RegistroPuntaje> lista = Puntajes::mejoresPuntajes();
            int y =120;

            for(int i = 0; i < lista.size() && i < 10; i++){
                std::string texto = std::to_string(i + 1) + ". " + lista[i].alias +  " - " + std::to_string(lista[i].puntaje) + " pts - " + lista[i].fecha;
                DrawText(texto.c_str(), 200, y, 25, BLACK);
                y += 35;
            }

            if(Menu::botonVolver()){
                estadoActual = 0;
                PlaySound(sonidoClick);
            }
        }
        //modo manual
        else if(estadoActual == 2){
            if (relojActivo && !juegoTerminado) {
                float tiempoRestante = tiempoLimite - (GetTime() - tiempoInicio);
                if (tiempoRestante <= 0) {
                    juegoTerminado = true;
                    perdioPorTiempo = true;
                    StopMusicStream(musicaReloj);
                    PlaySound(sonidoDerrota);
                }
            }

            //texto superior
            const char* textoManual = "Modo Manual - Mueve las fichas con el ratón";
            int anchoManual = MeasureText(textoManual, 20);
            DrawText(textoManual, (880 - anchoManual) / 2, 35, 20, DARKGRAY);
            std::string textoNivel = "Nivel: " + nivelActual->getNombre();
            DrawText(textoNivel.c_str(), 730, 35, 20, DARKGRAY);

            //Reloj
            if (relojActivo && !juegoTerminado) {
                float tiempoRestante = tiempoLimite - (GetTime() - tiempoInicio);
                Color colorTiempo = (tiempoRestante < 10) ? RED : BLACK;
                DrawText(TextFormat("Tiempo: %.1f", tiempoRestante), 30, 300, 30, colorTiempo);
            }
            
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !juegoTerminado) {
                Vector2 mouse = GetMousePosition();
                
                if (mouse.x >= 290 && mouse.x <= 590 && mouse.y >= 500 && mouse.y <= 540) {
                    PlaySound(sonidoClick);
                    tablero.inicializarAleatorio(nivelActual->getMezclas());
                    juegoTerminado = false;
                    perdioPorTiempo = false;
                    if (relojActivo){
                        tiempoInicio = GetTime();
                        StopMusicStream(musicaReloj);   // reinicia desde cero
                        PlayMusicStream(musicaReloj);
                    }
                    haySugerencia = false;
                    sugerenciaFila = -1;
                    sugerenciaCol = -1;
                    mensajeSugerencia = "";
                }
                else if (mouse.x >= 290 && mouse.x <= 590 && mouse.y >= 550 && mouse.y <= 590){ 
                    PlaySound(sonidoClick);
                    if (!juegoTerminado) {
                        Solucionador sol;
                        std::vector<Tablero> camino = sol.resolver(tablero, Tablero());
                        
                        if (camino.size() >= 2) {
                            int nuevaFilaVacia = camino[1].getFilaVacia();
                            int nuevaColVacia = camino[1].getColVacia();
                            
                            sugerenciaFila = nuevaFilaVacia;
                            sugerenciaCol = nuevaColVacia;
                            haySugerencia = true;
                            
                            int ficha = tablero.getCelda(sugerenciaFila, sugerenciaCol);
                            mensajeSugerencia = "Sugerencia: mueve la ficha " + std::to_string(ficha);
                        } else if (camino.size() == 1) {
                            mensajeSugerencia = "El tablero ya esta resuelto.";
                            haySugerencia = false;
                        } else {
                            mensajeSugerencia = "No se encontro solucion.";
                            haySugerencia = false;
                        }
                    }
                }
                else { 
                    int offsetX = 290, offsetY = 150;
                    int tamCelda = 100;

                    //validacion estricta del clic dentro del tablero
                    if(mouse.x >= offsetX && mouse.x < offsetX + 3 * tamCelda && mouse.y >= offsetY && mouse.y < offsetY + 3 * tamCelda){
                        int col = (mouse.x - offsetX) / tamCelda;
                        int fila = (mouse.y - offsetY) / tamCelda;

                        if(tablero.mover(fila, col)){
                            PlaySound(sonidoDeslizar);
                            haySugerencia = false;
                            sugerenciaFila = -1;
                            sugerenciaCol = -1;
                            mensajeSugerencia = "";

                            Tablero meta;
                            if(tablero.esMeta(meta)){
                                PlaySound(sonidoVictoria);
                                juegoTerminado = true;
                            }
                        }
                    }
                }
            }

            if(IsKeyPressed(KEY_ESCAPE) || Menu::botonVolver()){
                estadoActual = 0;
            }

            DibujarTablero(tablero, 290, 150, sugerenciaFila, sugerenciaCol);

            if (!mensajeSugerencia.empty()) {
                DrawText(mensajeSugerencia.c_str(), 290, 465, 20, DARKGREEN);
            }

            //mensaje de victoria o derrota depende el caso
            if(juegoTerminado){
                DrawRectangle(0, 0, 880, 600, Fade(BLACK, 0.6f));
                if (perdioPorTiempo) {
                    //perdio por tiempo -Modo dificil-
                    const char* textoAgotado = "¡TIEMPO AGOTADO!";
                    int anchoAgotado = MeasureText(textoAgotado, 40);
                    DrawText(textoAgotado, (880 - anchoAgotado) / 2, 260, 40, RED);
                    
                    const char* textoEnter = "Presiona ENTER para volver al menú";
                    int anchoEnter = MeasureText(textoEnter, 20);
                    DrawText(textoEnter, (880 - anchoEnter) / 2, 320, 20, WHITE);
                    
                    if(IsKeyPressed(KEY_ENTER)){
                        juegoTerminado = false;
                        estadoActual = 0;
                    }
                }else{
                    if(!pidiendoAlias){
                        const char* textoFelicidades = "Felicidades Pequeño Saltamontes";
                        int anchoFelicidades = MeasureText(textoFelicidades, 30);
                        DrawText(textoFelicidades, (880 - anchoFelicidades) / 2, 250, 30, GOLD);

                        const char* textoGuardar = "Presiona ENTER para guardar tu record";
                        int anchoGuardar = MeasureText(textoGuardar, 20);
                        DrawText(textoGuardar, (880 - anchoGuardar) / 2, 300, 20, WHITE);
    
                        if(IsKeyPressed(KEY_ENTER)){
                            pidiendoAlias = true;
                        }
                    }else{
                        const char* textoAlias = "Ingresa tu alias y presiona ENTER";
                        int anchoAlias = MeasureText(textoAlias, 25);
                        DrawText(textoAlias, (880 - anchoAlias) / 2, 200, 25, WHITE);
                        int anchoJugador = MeasureText(aliasJugador.c_str(), 40);
                        DrawText(aliasJugador.c_str(), (880 - anchoJugador) / 2, 260, 40, GOLD);

                        //captura del alias
                        int key = GetCharPressed();
                        while(key > 0){
                            if((key >=32) && (key <=125) && (key != ',') && (aliasJugador.length() < 15)){
                                aliasJugador += (char)key;
                            }
                            key = GetCharPressed();
                        }
                        if(IsKeyPressed(KEY_BACKSPACE) && !aliasJugador.empty()){
                            aliasJugador.pop_back();
                        }
                        if(IsKeyPressed(KEY_ENTER) && !aliasJugador.empty()){
                            //puntaje segun el nivel y bonus por tiempo restante
                            int puntos = 100;
                            if(nivelActual->getNombre() == "DIFICIL"){
                                puntos = 200;
                                if(relojActivo){
                                    int bonus = (int)(tiempoLimite -(GetTime() - tiempoInicio));
                                    if(bonus > 0) puntos += bonus;
                                }
                            }
                            Puntajes::guardar(aliasJugador, puntos);
                            pidiendoAlias = false;
                            juegoTerminado = false; //quitar el mensaje
                            aliasJugador = "";
                            estadoActual = 1; //mandar a la pantalla de puntuaciones
                        }
                    }
                }
            }
            
            if (!juegoTerminado) {
                DrawRectangle(290, 500, 300, 40, LIGHTGRAY);
                DrawText("Generar Nuevo Juego", 340, 510, 20, BLACK);
                
                DrawRectangle(290, 550, 300, 40, LIGHTGRAY);
                DrawText("Sugerir Movimiento", 340, 560, 20, BLACK);
            }
        }       
        //modo inteligente
        else if(estadoActual == 3){
            modoInteligente.actualizar();   // procesa clics (tableros y botones)
            modoInteligente.dibujar();      // dibuja la pantalla actual
            if(Menu::botonVolver()){
                PlaySound(sonidoClick);
                estadoActual = 0; 
            }
        }

        EndDrawing();
    }
    //liberar audio
    UnloadSound(sonidoClick);
    UnloadSound(sonidoDeslizar);
    UnloadSound(sonidoVictoria);
    UnloadSound(sonidoDerrota);
    UnloadMusicStream(musicaReloj);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}