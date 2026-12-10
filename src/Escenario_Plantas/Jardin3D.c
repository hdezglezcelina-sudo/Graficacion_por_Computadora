
#include "raylib.h"
#include <math.h>

#include "../Animación_Inicial/Granjera.h"
#include "../main/BotonesControl.h"
#include <stdlib.h>

#define TOTAL_CUADROS 16
#define COLUMNAS_JARDIN 11
#define FILAS_JARDIN 7
#define TOTAL_CASILLAS (COLUMNAS_JARDIN * FILAS_JARDIN)
#define ANCHO_JARDIN 33.0f
#define PROFUNDIDAD_JARDIN 21.0f
#define INICIO_X -18.46f // coordenada X donde comienza el jardin
#define INICIO_Z -10.46f // coordenada Z donde comienza el jardin

#include "Plantas.h"
#include "Zombies.h"
#include "AccionesPlantas.h"
#include "Rayo_Click.h"

Music musica;
enum BotonesInterfaz { CERRAR, PAUSAR, REANUDAR, REINICIAR };
Texture2D imagenesbotones[4]; // cerrar pausar etc
Texture2D imagenes_dia_noche[2]; // elegir ambientacion dia noche


// prototipos
Camera3D crear_camara_interfaz(void);
void actualizar_camara(Camera3D *camara, float *angulo, float *inclinacion, float *distancia, float dt);
Vector3 posicion_pantalla(int x, int y);
void inicializar_casillas_jardin(float escala);
int obtener_casilla(Vector2 mouse, Camera3D camara, float escala);
Rectangle panel_seleccion(void);
Rectangle cuadro_seleccion(int i);
Rectangle boton_ok(void);
Rectangle cuadro_patio(int i);
void dibujar_costo(int x, int y, int ancho, int soles);
void dibujar_sol(int x, int y, int radio);
void dibujar_seleccion(Planta plantas[], NodoPlanta *lista, int actual, bool aviso, Camera3D camaraOrtho);
void casillas_plantasjugables(Rectangle cuadro);
void dibujar_patio(NodoPlanta *lista, Camera3D camaraOrtho);


// camara ortho se manda a llamar cuando se dibujan los que simulan 2d, y ya la normal es la perspective
// camara de interfaz, es la igualdad a hacerlo en opengl con glOrtho()
Camera3D crear_camara_interfaz(void){
    Camera3D camara = {0};
    camara.position = (Vector3){0, 0, 30};
    camara.target = (Vector3){0, 0, 0};
    camara.up = (Vector3){0, 1, 0};
    camara.fovy = 14;
    camara.projection = CAMERA_ORTHOGRAPHIC;
    return camara;
}

// actualizar camara
void actualizar_camara(Camera3D *camara, float *angulo, float *inclinacion, float *distancia, float dt){
    float velocidad = 75 * dt;
    float zoom = 4 * dt;

    if (IsKeyDown(KEY_LEFT)) *angulo -= velocidad;
    if (IsKeyDown(KEY_RIGHT)) *angulo += velocidad;
    if (IsKeyDown(KEY_UP)) *inclinacion += velocidad;
    if (IsKeyDown(KEY_DOWN)) *inclinacion -= velocidad;
    if (IsKeyDown(KEY_ONE)) *distancia -= zoom;
    if (IsKeyDown(KEY_TWO)) *distancia += zoom;

}

// convierte coordenadas 2D de pantalla (pixeles) a coordenadas 3D
Vector3 posicion_pantalla(int x, int y) { // permite colocar las plantas justo donde estan sus cuadros en pantalla

    float valor_pixel = 14.0f / GetScreenHeight();
    float centro_x = GetScreenWidth() / 2.0f;
    float centro_y = GetScreenHeight() / 2.0f;
    float posicion_x = (x - centro_x) * valor_pixel;
    float posicion_y = (centro_y - y) * valor_pixel;
    float posicion_z = 0;
    Vector3 posicion = {posicion_x, posicion_y, posicion_z};

    return posicion;
}


// inicializar las casillas del jardin donde se pueden colocar plantas
void inicializar_casillas_jardin(float escala){
    float ancho_casiila = ANCHO_JARDIN / COLUMNAS_JARDIN;
    float profundidad = PROFUNDIDAD_JARDIN / FILAS_JARDIN;

    for (int fila = 0; fila < FILAS_JARDIN; fila++){// recorre el jardin como matrix
        for (int columna = 0; columna < COLUMNAS_JARDIN; columna++){
            int i = fila * COLUMNAS_JARDIN + columna; // indice de casilla

            float posicionX = (INICIO_X + (columna + 0.5f) * ancho_casiila) * escala;
            float posicionY = 0.015f;
            float posicionZ = (INICIO_Z + (fila + 0.5f) * profundidad) * escala;

            jardin[i].posicion = (Vector3){posicionX, posicionY, posicionZ};

            jardin[i].planta = NULL;
            jardin[i].ocupada = false;
        }
    }
}

// en que casilla del jardin hizo click el jugador utilizando el mouse
int obtener_casilla(Vector2 mouse, Camera3D camara, float escala){
    Vector3 punto;
    if (!punto_suelo(mouse, camara, &punto)) return -1;

    // limites del jardin
    float x = INICIO_X * escala;
    float z = INICIO_Z * escala;
    float ancho = ANCHO_JARDIN * escala;
    float profundidad = PROFUNDIDAD_JARDIN * escala;

    if (punto.x < x || punto.x >= x + ancho || punto.z < z || punto.z >= z + profundidad){
        return -1; // click dentro de jardin
    }

    int columna = (int)((punto.x - x) / (ancho / COLUMNAS_JARDIN));
    int fila = (int)((punto.z - z) / (profundidad / FILAS_JARDIN));

    return fila * COLUMNAS_JARDIN + columna; // retorna indice de jardin
}


// rectangulo principal donde aparece el panel de seleccion de plantas
Rectangle panel_seleccion(void){
    return (Rectangle){580, 215, 760, 650};
}

// 16 cuadros de seleccion de plantas
Rectangle cuadro_seleccion(int i){
    return (Rectangle){
        652 + (i % 4) * 157,
        335 + (i / 4) * 117,
        145, 105
    };
}
// bton de ok al seleccionar plantas
Rectangle boton_ok(void){
    return (Rectangle){875, 800, 170, 45};
}
//cuadros de plantas a jugar en el jardin
Rectangle cuadro_patio(int i){
    return (Rectangle){188 + i * 108, 30, 100, 115};
}

// dibujar costo(num soles) de plantas
void dibujar_costo(int x, int y, int ancho, int soles){
    DrawRectangle(x + 5, y, ancho - 10, 21, (Color){91, 48, 25, 255});
    DrawRectangleLines(x + 5, y, ancho - 10, 21, (Color){55, 29, 17, 255});

    DrawText(TextFormat("%d", soles),  x + ancho / 2 - 15 , y + 2, 17, YELLOW);

    DrawCircle(x + ancho / 2 + 22, y + 10, 7, GOLD);
}

// dibuja un circulo simulando el sol que nos da el girasol
void dibujar_sol(int x, int y, int radio){
    DrawCircle(x, y, radio, GOLD);
}

// dibujar seleccion de plantas
void dibujar_seleccion(Planta plantas[], NodoPlanta *lista, int actual, bool aviso, Camera3D camaraOrtho){
    Rectangle panel = panel_seleccion();

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 128});
    DrawRectangleRec(panel, (Color){105, 48, 25, 255}); // cuadro grande

    DrawText("SELECCIONA TUS PLANTAS", panel.x + 105, panel.y + 25, 32, (Color){240, 190, 80, 255});
    DrawText("Seleccionadas:", panel.x + 30, panel.y + 78, 22, RAYWHITE);
    DrawText(TextFormat("%d / %d", contar_plantas(lista), MAX_PLANTAS), panel.x + 210, panel.y + 78, 22, YELLOW);

    // cuadros de plantas
    for (int i = 0; i < TOTAL_CUADROS; i++){
        Rectangle cuadro = cuadro_seleccion(i);

        DrawRectangleRec(cuadro, (Color){75, 35, 20, 255});
        DrawRectangle(cuadro.x + 5, cuadro.y + 5, cuadro.width - 10, cuadro.height - 10, (Color){115, 65, 38, 255});

        if (i < TOTAL_PLANTAS && esta_seleccionada(lista, &plantas[i])){ // rectangulo amarillo 
            DrawRectangle(cuadro.x + 9, cuadro.y + 9, cuadro.width - 18, cuadro.height - 18, (Color){210, 180, 95, 255});
        }
    }

    BeginMode3D(camaraOrtho);// activa la cámara 3D para dibujar los modelos
    // dibuja las plantas en sus cuadros
    for (int i = 0; i < TOTAL_PLANTAS; i++){
        Rectangle cuadro = cuadro_seleccion(i);
        Vector3 posicion = posicion_pantalla(cuadro.x + cuadro.width / 2, cuadro.y + 39);
        dibujar_modelo_3D(&plantas[i], posicion.x, posicion.y);
    }

    EndMode3D();
    // dibuja costos
    for (int i = 0; i < TOTAL_CUADROS; i++){
        Rectangle cuadro = cuadro_seleccion(i);

        if (i < TOTAL_PLANTAS){
            dibujar_costo(cuadro.x, cuadro.y + cuadro.height - 25, cuadro.width, plantas[i].soles);
        }
    }

    Rectangle boton = boton_ok();

    DrawRectangleRec(boton, (Color){170, 85, 35, 255});
    DrawText("OK", boton.x + 65, boton.y + 9, 27, YELLOW);

    if (aviso){
        int x = 680;
        int y = 500;

        DrawRectangle(x, y, 520, 150, (Color){75, 35, 25, 255});
        DrawText("Tienes que esocger un total de", x + 35, y + 35, 25, RAYWHITE);
        DrawText(" 5 plantas ", x + 205, y + 75, 25, YELLOW);
    }
}

//borde de los cuadros donde aparecen las plantas seleccionadas
void casillas_plantasjugables(Rectangle cuadro){
    DrawRectangleRec(cuadro, (Color){65, 39, 24, 255});
    DrawRectangle(cuadro.x + 4, cuadro.y + 4, cuadro.width - 8, cuadro.height - 8, (Color){151, 105, 54, 255});
}

// patio con soles y plantas
void dibujar_patio(NodoPlanta *lista, Camera3D camaraOrtho){
    Rectangle cuadro = cuadro_patio(-1); // cuadro de los soles que tiene eljugador

    casillas_plantasjugables(cuadro);
    dibujar_sol(cuadro.x + cuadro.width / 2, cuadro.y + 43, 17);

    DrawRectangle(cuadro.x + 5, cuadro.y + cuadro.height - 27, cuadro.width - 10, 22, (Color){91, 48, 25, 255});
    DrawText(TextFormat("%d", solesDisponibles), cuadro.x + 25, cuadro.y + cuadro.height - 24, 19, YELLOW);
    // dibuja los cuadros donde aparecen las plantas que el jugador selecciono
    for (int i = 0; i < MAX_PLANTAS; i++){
        casillas_plantasjugables(cuadro_patio(i));
    }

    BeginMode3D(camaraOrtho);

    NodoPlanta *actual = lista;

    for (int i = 0; i < MAX_PLANTAS && actual != NULL; i++){
        cuadro = cuadro_patio(i);
        Vector3 posicion = posicion_pantalla(cuadro.x + cuadro.width / 2, cuadro.y + 42);
        dibujar_modelo_3D(actual->planta, posicion.x, posicion.y);
        actual = actual->siguiente;
    }

    EndMode3D();

    actual = lista;
    for (int i = 0; i < MAX_PLANTAS && actual != NULL; i++){
        cuadro = cuadro_patio(i);
        dibujar_costo(cuadro.x, cuadro.y + cuadro.height - 25, cuadro.width, actual->planta->soles);
        actual = actual->siguiente;
    }
}





// programa principal
int main(void){
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(GetMonitorWidth(0), GetMonitorHeight(0), "Jardin 3D"); // se usa asi porque al pasar de escena a escena se veia una pantalla blanca y despues cargadaba la pantalla completa

    Model modelo = LoadModel("../../assets/modelos_3d/jardin3d.glb");
    BoundingBox limites = GetModelBoundingBox(modelo);

    float ancho = limites.max.x - limites.min.x;
    float alto = limites.max.y - limites.min.y;
    float profundidad = limites.max.z - limites.min.z;
    float mayor = ancho;

    if (alto > mayor){
        mayor = alto;
    }
    if (profundidad > mayor){
        mayor = profundidad;
    }

    float escala = 1.0f;
    
    Vector3 posicion = {0, 0, 0};

    Camera3D camara = {0};
    camara.target = (Vector3){0, 0, 0};
    camara.up = (Vector3){0, 1, 0};
    camara.fovy = 45;
    camara.projection = CAMERA_PERSPECTIVE;

    float angulo = 25;
    float inclinacion = 20, distanciaCamara = 28.0f;

    InitAudioDevice();
    musica = LoadMusicStream("../../assets/audio.wav");
    musica.looping = true;
    SetMusicVolume(musica, 0.5f);
    PlayMusicStream(musica);

    Camera3D camaraOrtho = crear_camara_interfaz();

    Planta plantas[TOTAL_PLANTAS];
    cargar_plantas(plantas);
    CargarGranjera();

    modeloZombie = LoadModel("../../assets/modelos_3d/zombie.glb");
    alturaModeloZombie = 1.0f;
    escalaModeloZombie = 0.9f * escala;
    baseModeloZombie = 0.0f;

    inicializar_casillas_jardin(escala);
    inicializar_zombies(escala);


    bool panelActivo = false, aviso = false, seleccionTerminada = false;
    bool partidaIniciada = false, noche = false, gameOver = false, victoria = false;
    int pausado = 0;

    int zombiesEliminados = 0, indicePlantaSeleccionada = 0;
    bool jefeAparecio = false;
    bool irADialogos = false;

    NodoPlanta *listaPlantas = NULL;

    imagenesbotones[CERRAR] = LoadTexture("../../assets/btn_cerrar.png");
    imagenesbotones[PAUSAR] = LoadTexture("../../assets/btn_pausar.png");
    imagenesbotones[REANUDAR] = LoadTexture("../../assets/btn_reanudar.png");
    imagenesbotones[REINICIAR] = LoadTexture("../../assets/btn_reiniciar.png");
    imagenes_dia_noche[0] = LoadTexture("../../assets/btn_dia.png");
    imagenes_dia_noche[1] = LoadTexture("../../assets/btn_noche.png");

    SetTargetFPS(60);
    while (!WindowShouldClose()){
        float tiempoActualizaciones = GetFrameTime();

        int w = GetScreenWidth(), h = GetScreenHeight();
        Vector2 mouse = GetMousePosition();
        bool clic = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);// comprueba si se acaba de presionar el boton izquierdo del mouse
        bool clicControl = false;
        // TEMPORAL: W salta directo a la pantalla de victoria
        if (IsKeyPressed(KEY_W)){
            victoria = true;
        }

        Rectangle btnVamos = {w / 2 - 110, h / 2 + 165, 220, 65};
        Rectangle btnAmbiente[2] = {{w / 2 - 230, h / 2 + 35, 190, 75}, {w / 2 + 40, h / 2 + 35, 190, 75}};

        // giro inicial de la camara
        if (angulo < 745){
            angulo += 80 * tiempoActualizaciones;
            if (angulo > 745){
                angulo = 745;
                panelActivo = true;
            }
        }

        camara.position = (Vector3){
            distanciaCamara * cosf(inclinacion * PI / 180.0f) * sinf(angulo * PI / 180.0f),
            distanciaCamara * sinf(inclinacion * PI / 180.0f),
            distanciaCamara * cosf(inclinacion * PI / 180.0f) * cosf(angulo * PI / 180.0f)
        };

        // si no esta pausado repruduce tiempo y musica
        if (!pausado){
            UpdateMusicStream(musica);
            tiempoAnimacion += tiempoActualizaciones;
        }
        // actualizar movs
        if (partidaIniciada && !pausado && !gameOver && !victoria){
            actualizar_zombies(tiempoActualizaciones);
            actualizar_acciones_plantas(tiempoActualizaciones, escala);
            // cuenta zombies eli
            for (int i = 0; i < totalZombiesActivos; i++){
                
                // zombie llego hasta el lim izquierdo del jardin
                if (zombiesActivos[i].activo && zombiesActivos[i].vida > 0 && zombiesActivos[i].x < -19.46f * escalaZombies){
                    gameOver = true;
                } 
            }

            // el jefe sale cuando ya no quedan zombies en cola ni activos (sin importar como desaparecieron)
            bool quedanZombies = frenteZombies < finalZombies;
            for (int i = 0; i < totalZombiesActivos; i++){
                if (zombiesActivos[i].activo) quedanZombies = true;
            }

            if (!quedanZombies && !jefeAparecio){
                inicializar_jefe();
                jefeAparecio = true;
            }

            // el jefe llego al lado izquierdo del jardin
            if (jefeAparecio && jefeActivo && zombieJefe.vida > 0 && zombieJefe.x < -19.46f * escalaZombies){
                gameOver = true;
            }
            // se gana cuando se elimina al jefe
            if (jefeAparecio && !jefeActivo){
                victoria = true;
            }
        }


        // botones de controles (reiniciar, salir, etc)
        if (clic){
            AccionBotonControl accion = BotonesControl_detectar(mouse.x, mouse.y, true, w, &pausado, partidaIniciada);

            if (accion == ACCION_SALIR) break;

            clicControl = accion == ACCION_PAUSAR || accion == ACCION_REPRODUCIR || accion == ACCION_REINICIAR;

            if (accion == ACCION_REPRODUCIR){
                ResumeMusicStream(musica);
            }
            // reiniciar partida
            else if (accion == ACCION_REINICIAR){

                // liberar espacios de plantas
                liberar_lista_plantas(listaPlantas);
                listaPlantas = NULL;

                for (int i = 0; i < TOTAL_CASILLAS; i++){
                    jardin[i].planta = NULL;
                    jardin[i].ocupada = false;
                    inicializar_accion_planta(i);
                }

                // reiniciar zombies
                frenteZombies = 0;
                finalZombies = 0;
                totalZombiesActivos = 0;
                tiempoZombies = 0;
                zombiesEliminados = 0;
                zombiesMuertos = 0;
                jefeAparecio = false;
                inicializar_zombies(escala);
                // reiniciar proyectiles
                for (int i = 0; i < MAX_PROYECTILES; i++){
                    proyectilesPlantas[i].activo = false;
                }
                // reiniciar soles
                for (int i = 0; i < MAX_SOLES; i++){
                    solesPlantas[i].activo = false;
                }
                // reiniciar efectos de plantas
                for (int i = 0; i < TOTAL_CASILLAS; i++){
                    temporizadorPlanta[i] = 0;
                    tiempoEfectoPlanta[i] = 0;
                    efectoLinea[i] = false;
                }
                // reiniciar plantas y recursos
                plantaSeleccionada = NULL;
                solesDisponibles = 100000;
                tiempoAnimacion = 0;

                for (int i = 0; i < TOTAL_PLANTAS; i++){
                    plantas[i].rotacion = 0;
                }

                // reiniciar camara
                inclinacion = 20;
                distanciaCamara = 28.0f;
                angulo = 745;

                // volver al menu inicial
                panelActivo = true;
                aviso = false;
                partidaIniciada = false;
                seleccionTerminada = false;
                noche = false;
                gameOver = false;
                victoria = false;
                pausado = 0;
                indicePlantaSeleccionada = 0;

                ResumeMusicStream(musica);
            }
        }

        // seleccion de plantas
        if (panelActivo && !seleccionTerminada && !clicControl){
            if (aviso){
                if (clic) aviso = false;
            }
            else{
                if (clic && CheckCollisionPointRec(mouse, boton_ok())){
                    if (contar_plantas(listaPlantas) == MAX_PLANTAS) seleccionTerminada = true;
                    else aviso = true;
                }
                else if (clic){// seleccionar o quitar una planta de la lista haciendo clic
                    for (int i = 0; i < TOTAL_PLANTAS; i++){ // recorre todos los recuadros
                        if (CheckCollisionPointRec(mouse, cuadro_seleccion(i))){ // si hice click en ese 
                            indicePlantaSeleccionada = i;
                            if (!alternar_planta(&listaPlantas, &plantas[i])){ // devuelve flase si no se puede agregar(hay mas de 5)
                                aviso = true;
                            }
                            break;
                        }
                    }
                }
            }
        }

        // elegir ambiente
        if (seleccionTerminada && !partidaIniciada && !clicControl && clic){
            if (CheckCollisionPointRec(mouse, btnAmbiente[0])){
                noche = false;
                partidaIniciada = true;
            }
            else if (CheckCollisionPointRec(mouse, btnAmbiente[1])){
                noche = true;
                partidaIniciada = true;
            }
        }

        // interaccion con el patio
        if (partidaIniciada && !pausado && !gameOver && !victoria && !clicControl){
            actualizar_camara(&camara, &angulo, &inclinacion, &distanciaCamara, tiempoActualizaciones);
            recoger_soles(crear_rayo_mouse(mouse, camara));
            if (clic){
                // verifica si el click fue en algun cuadro de la planta
                for (int i = 0; i < MAX_PLANTAS; i++){
                    if (CheckCollisionPointRec(mouse, cuadro_patio(i))){
                        plantaSeleccionada = obtener_planta_patio(listaPlantas, i);
                        break;
                    }
                }
                // colocar la planta seleccionada en una casilla del jardin
                if (plantaSeleccionada != NULL){
                    int indice = obtener_casilla(mouse, camara, escala);

                    if (indice >= 0 && !jardin[indice].ocupada){
                        if (solesDisponibles >= plantaSeleccionada->soles){
                            solesDisponibles -= plantaSeleccionada->soles;
                            jardin[indice].planta = plantaSeleccionada;
                            jardin[indice].ocupada = true;
                            inicializar_accion_planta(indice);
                        }
                        plantaSeleccionada = NULL;
                    }
                }
            }
        }

        // dibujar
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camara);
        DrawModel(modelo, posicion, escala, WHITE);

        if (partidaIniciada){
            dibujar_plantas_sembradas(escala);
            dibujar_zombies();
            dibujar_acciones_plantas();
            if (plantaSeleccionada != NULL){
                planta_siguiendo_mouse(mouse, camara, escala);
            }
        }
        EndMode3D();

        if (noche){
            DrawRectangle(0, 0, w, h, (Color){8, 14, 65, 105});
        }

        if (panelActivo && !seleccionTerminada){
            dibujar_seleccion(plantas, listaPlantas, indicePlantaSeleccionada, aviso, camaraOrtho);
        }
        if (partidaIniciada){
            dibujar_patio(listaPlantas, camaraOrtho);
        }

        // menu de ambientacion
        if (seleccionTerminada && !partidaIniciada){
            const char *pregunta = "¿En qué ambientación quieres jugar?";

            DrawRectangle(0, 0, w, h, (Color){0, 0, 0, 145});
            DrawRectangle(w / 2 - 300, h / 2 - 115, 720, 270, (Color){75, 35, 25, 250});
            DrawText(pregunta, 750, h / 2 - 65, 30, RAYWHITE);

            for (int i = 0; i < 2; i++){
                DrawTexturePro(imagenes_dia_noche[i],
                    (Rectangle){0, 0, imagenes_dia_noche[i].width, imagenes_dia_noche[i].height},
                    btnAmbiente[i], (Vector2){0, 0}, 0, WHITE);
            }
        }

        if (gameOver || victoria){
            const char *mensaje = victoria ? "¡VICTORIA!" : "¡GAME OVER!";

            DrawRectangle(0, 0, w, h, (Color){0, 0, 0, 175});
            DrawText(mensaje, 750, h / 2 - 65, 65, RED);

            if (victoria){
                const char *avisoJefe = "El jefe de los zombies quiere hablar contigo";
                Color cafe = {75, 35, 25, 255};

                DrawText(avisoJefe, 700, h / 2 + 115, 28, (Color){150, 255, 160, 255});
                DrawRectangleRec(btnVamos, (Color){200, 150, 55, 255});
                DrawText("Vamos", w / 2 - 60, (int)btnVamos.y + 15, 34, cafe);
                // entrar a arbol de dialogos
                if (clic && CheckCollisionPointRec(mouse, btnVamos)){
                    irADialogos = true;
                }
            }
        }

        if (irADialogos){
            system("gcc platica_rostroVillano.c -o platica_rostroVillano.exe -lfreeglut -lopengl32 -lglu32 -lgdi32");
            system("start \"\" platica_rostroVillano.exe");
            irADialogos = false;
            break;
        }

        // botones de control
        int botones[3] = {BOTON_CONTROL_SALIR, BOTON_CONTROL_REPRODUCIR_PAUSAR, BOTON_CONTROL_REINICIAR};
        int texturas[3] = {CERRAR, pausado ? REANUDAR : PAUSAR, REINICIAR};

        int totalBotones = 2; // salir , pausar
        if (partidaIniciada){
            totalBotones = 3;// reiniciar
        }

        for (int i = 0; i < totalBotones; i++){// dibujar botones cerrar, reiniciar, etc
            RectanguloBotonControl p = BotonesControl_posicion(botones[i], w);

            Texture2D imagen = imagenesbotones[texturas[i]];
            Rectangle areaImagen = {0, 0, imagen.width, imagen.height};
            Rectangle areaBoton = {p.x, p.y, p.width, p.height};

            DrawTexturePro(imagen, areaImagen, areaBoton, (Vector2){0, 0}, 0, WHITE);
        }

        dibujar_barra_jefe();
        DibujarGranjera();
        
        if (pausado){
            PauseMusicStream(musica);
            DrawRectangle(0, 0, w, h, (Color){0, 0, 0, 115});
            DrawText("PAUSADO", w / 2 - MeasureText("PAUSADO", 45) / 2, h / 2 - 22, 45, RAYWHITE);
        }
        EndDrawing();
    }


    
    // liberar memoria
    UnloadModel(modelo);
    liberar_lista_plantas(listaPlantas);
    liberar_memoria_plants(plantas);
    LiberarGranjera();
    UnloadModel(modeloZombie);
    UnloadMusicStream(musica);
    for (int i = 0; i < 4; i++){
        UnloadTexture(imagenesbotones[i]);
    } 
    for (int i = 0; i < 2; i++){
        UnloadTexture(imagenes_dia_noche[i]);
    } 
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
