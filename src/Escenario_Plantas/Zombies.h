
// Zombies de Jardin3D: utilizan cola de aparicion, movimiento y ataque a las planta
#include "raylib.h"
#include <stdlib.h>
#include <math.h>

#define TOTAL_ZOMBIES 30
#define TIEMPO_PRIMER_ZOMBIE 2.0f
#define INTERVALO_ZOMBIES 3.0f
#define VIDA_ZOMBIE 18
#define VELOCIDAD_ZOMBIE 1.0f
#define TIEMPO_MATAR_PLANTA 2.0f
#define VIDA_JEFE (VIDA_ZOMBIE * 5)
#define TAMANO_JEFE 10.0f

typedef struct Zombie{
    float tiempoAparicion;
    float x;
    float y;
    float z;
    float movimiento;
    int fila;
    int vida;
    float tiempo_lento;
    int casillaAtacada;
    float tiempoAtaquePlanta;
    bool atacandoPlanta;
    bool regresando;
    bool activo;
} Zombie;

// Cola de zombies pendientes
Zombie colaZombies[TOTAL_ZOMBIES];
int frenteZombies = 0;
int finalZombies = 0;

// Zombies que ya aparecieron(arreglo)
Zombie zombiesActivos[TOTAL_ZOMBIES];
int totalZombiesActivos = 0;
float tiempoZombies = 0;
float escalaZombies = 1.0f;

Zombie zombieJefe;
bool jefeActivo = false;
Model modeloZombie;
float escalaModeloZombie = 1.0f;
float alturaModeloZombie = 0;
float baseModeloZombie = 0;

//prototipos de funciones
void encolar_zombie(Zombie zombie);
Zombie desencolar_zombie(void);
void inicializar_zombies(float escala);
void restar_vida_zombie(int indice, int danio);
int columna_zombie(Zombie zombie);
void actualizar_ataques_zombies(float tiempoEntreActualizaciones);
void actualizar_zombies(float tiempoEntreActualizaciones);
void dibujar_zombies(void);
void inicializar_jefe(void);
void dibujar_jefe(void);
void dibujar_barra_jefe(void);

void encolar_zombie(Zombie zombie){
    colaZombies[finalZombies] = zombie;
    finalZombies++;
}

Zombie desencolar_zombie(void){
    Zombie zombie = colaZombies[frenteZombies];
    frenteZombies++;
    return zombie;
}

// funcion para crear 30 zombies en filas aleatorias del jardin
void inicializar_zombies(float escala){
    escalaZombies = escala;
    jefeActivo = false;

    for (int i = 0; i < TOTAL_ZOMBIES; i++){
        Zombie zombie = {0};
        zombie.tiempoAparicion = TIEMPO_PRIMER_ZOMBIE + i * INTERVALO_ZOMBIES;
        zombie.fila = rand() % FILAS_JARDIN + 1; // fila aleatoria entre 1 y 7 

        zombie.x = (18.46f + 1.0f) * escala; // coloca al zombie fuera del jardin aprox por la carretera
        zombie.y = 0.45f * escala;
        zombie.z = (INICIO_Z + (zombie.fila - 0.5f) * (PROFUNDIDAD_JARDIN / FILAS_JARDIN)) * escala; // coloca al zombie en el centro de su fila

        zombie.vida = VIDA_ZOMBIE;
        zombie.casillaAtacada = -1;
        encolar_zombie(zombie);
    }
}

void inicializar_jefe(void){
    zombieJefe = (Zombie){0};
    zombieJefe.x = (18.46f + 1.0f) * escalaZombies;
    zombieJefe.y = 0.45f * escalaZombies;
    zombieJefe.fila = rand() % FILAS_JARDIN + 1;
    zombieJefe.z = (INICIO_Z + (zombieJefe.fila - 0.5f) * (PROFUNDIDAD_JARDIN / FILAS_JARDIN)) * escalaZombies;
    zombieJefe.fila = 4;
    zombieJefe.vida = VIDA_JEFE;
    zombieJefe.activo = true;
    jefeActivo = true;
}

// funcion para restar vida a zombie 
void restar_vida_zombie(int indice, int danio){

    float xInicial = INICIO_X * escalaZombies;
    float xFinal = (INICIO_X + ANCHO_JARDIN) * escalaZombies;
    float zInicial = INICIO_Z * escalaZombies;
    float zFinal = (INICIO_Z + PROFUNDIDAD_JARDIN) * escalaZombies;

    Zombie *zombie = &zombiesActivos[indice];

    // solo recibe daño si esta dentro del jardin
    if (zombie->x < xInicial || zombie->x >= xFinal ||
        zombie->z < zInicial || zombie->z >= zFinal){
        return;
    }

    zombie->vida = zombie->vida - danio;

    if (zombie->vida <= 0){
        zombie->activo = false;
    }
}


// columna del jardin en la que esta el zombie
int columna_zombie(Zombie zombie){
    float anchoCasilla = ANCHO_JARDIN / COLUMNAS_JARDIN;
    float x_zombie = zombie.x / escalaZombies;
    float distancia = x_zombie - INICIO_X;
    int columna = distancia / anchoCasilla;

    return columna;
}

// funcion para definir los ataques de los zombies a plants
void actualizar_ataques_zombies(float tiempoEntreActualizaciones){

    float anchoCasilla = (ANCHO_JARDIN / COLUMNAS_JARDIN) * escalaZombies;
    float xInicial = INICIO_X * escalaZombies;
    float xFinal = xInicial + ANCHO_JARDIN * escalaZombies;

    for (int i = 0; i < totalZombiesActivos; i++){
        Zombie *zombie = &zombiesActivos[i]; // zombie actual

        if (!zombie->activo || zombie->regresando){
            continue;
        }

        if (zombie->atacandoPlanta){ // el zombie ya esta comiendo una planta

            zombie->tiempoAtaquePlanta -= tiempoEntreActualizaciones;
            if (zombie->tiempoAtaquePlanta <= 0){
                quitar_planta(zombie->casillaAtacada);
                zombie->atacandoPlanta = false;
            }
            continue;
        }

        if (zombie->x < xInicial || zombie->x >= xFinal){// si esta fuera del jardin no hace nada
            continue;
        }

        int columna = (int)((zombie->x - xInicial) / anchoCasilla);
        int indice = (zombie->fila - 1) * COLUMNAS_JARDIN + columna; // calcular cuadirto del jardin

        if (jardin[indice].ocupada){ // hay planta a atacar?

            zombie->x = jardin[indice].posicion.x + 0.02;
            zombie->atacandoPlanta = true;
            zombie->casillaAtacada = indice;
            zombie->tiempoAtaquePlanta = TIEMPO_MATAR_PLANTA;
        }
    }
}

//actualiza el estado de todos los zombies
void actualizar_zombies(float tiempoEntreActualizaciones){

    tiempoZombies += tiempoEntreActualizaciones; // tiempo de zombies, cuando debe aparecer cada zombie

    while (frenteZombies < finalZombies && tiempoZombies >= colaZombies[frenteZombies].tiempoAparicion){ // verifica si es tiempo de que salga nuevo zombie

        Zombie zombie = desencolar_zombie();
        zombie.activo = true;
        zombiesActivos[totalZombiesActivos] = zombie;
        totalZombiesActivos++;
    }

    // movimiento de cada zombie
    for (int i = 0; i < totalZombiesActivos; i++){

        Zombie *zombie = &zombiesActivos[i];
        if (!zombie->activo || zombie->atacandoPlanta){
            continue;
        }

        float velocidad = VELOCIDAD_ZOMBIE;

        if (zombie->tiempo_lento != 0){// es atacado por LGuisantes de hielo
            velocidad *= 0.45f;
        }

        if (zombie->regresando){ // es atacado por el hongo
            zombie->x += velocidad * escalaZombies * tiempoEntreActualizaciones;
        }
        else{
            zombie->x -= velocidad * escalaZombies * tiempoEntreActualizaciones;
        }

        // simular movimiento al caminar
        zombie->movimiento += tiempoEntreActualizaciones * 5.0f;
        zombie->y = (0.45f + sinf(zombie->movimiento) * 0.05f) * escalaZombies;

        if (zombie->x < -19.46f * escalaZombies ||+zombie->x > 52.0f * escalaZombies){ // desaparecer al salir del jardin
            zombie->activo = false;
        }
    }

    if (jefeActivo && zombieJefe.vida > 0){
        zombieJefe.x -= VELOCIDAD_ZOMBIE * escalaZombies * tiempoEntreActualizaciones;
        zombieJefe.movimiento += tiempoEntreActualizaciones * 5.0f;
        zombieJefe.y = (0.45f + sinf(zombieJefe.movimiento) * 0.05f) * escalaZombies;

        if (zombieJefe.x < -19.46f * escalaZombies){
            zombieJefe.activo = false;
        }
    }

    actualizar_ataques_zombies(tiempoEntreActualizaciones);
}

// dibujar zombie grande (aqui sera mi rostro)
void dibujar_jefe(void){

    if (!jefeActivo || !zombieJefe.activo || zombieJefe.vida <= 0) return;

    DrawModel( modeloZombie,
        (Vector3){ zombieJefe.x, zombieJefe.y - 0.45f * TAMANO_JEFE * escalaZombies - baseModeloZombie * TAMANO_JEFE, zombieJefe.z },
        escalaModeloZombie * TAMANO_JEFE, WHITE);
}
// barra de vida del zombie gigante
void dibujar_barra_jefe(void){

    if (!jefeActivo || zombieJefe.vida <= 0) return;

    float anchoBarra = 270;
    float altoBarra = 22;
    float x = GetScreenWidth() - 550;
    float y = 26;
    float porcentaje = (float)zombieJefe.vida / VIDA_JEFE;

    if (porcentaje < 0) porcentaje = 0;
    if (porcentaje > 1) porcentaje = 1;

    Color colorVida = GREEN;
    if (porcentaje <= 0.5f) colorVida = ORANGE;
    if (porcentaje <= 0.25f) colorVida = RED;

    DrawText("JEFE", x - 55, y - 2, 22, RED);
    DrawRectangle(x, y, anchoBarra, altoBarra, DARKGRAY);
    DrawRectangle(x, y, anchoBarra * porcentaje, altoBarra, colorVida);
    DrawRectangleLines(x, y, anchoBarra, altoBarra, BLACK);
    DrawText(TextFormat("%d / %d", zombieJefe.vida, VIDA_JEFE), x + 95, y + 3, 16, WHITE);
}
// dibuja los zombies con su modelo 3d
void dibujar_zombies(void){

    for (int i = 0; i < totalZombiesActivos; i++){

        if (!zombiesActivos[i].activo){
            continue;
        }

        DrawModel( modeloZombie, (Vector3){ zombiesActivos[i].x, zombiesActivos[i].y - 0.45f * escalaZombies - baseModeloZombie, zombiesActivos[i].z },
            escalaModeloZombie, WHITE
        );
    }

    dibujar_jefe();
}
