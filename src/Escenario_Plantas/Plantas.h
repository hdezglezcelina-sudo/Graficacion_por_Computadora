#ifndef PLANTAS_H
#define PLANTAS_H
// Plantas en listas, aquí anima, elimina, dibuja etc las plantas
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Rayo_Click.h"

#define TOTAL_PLANTAS 10
#define MAX_PLANTAS 5 
#define PROPORCION_PLANTA_CASILLA 0.60f

typedef struct Planta{ // datos de cada tipo de planta
    const char *nombre;
    int soles;
    const char *archivo;
    Model modelo;
    float escala;
    Vector3 posicion;
    float rotacion;
} Planta;

typedef struct NodoPlanta{ // lista de plantas
    Planta *planta;
    struct NodoPlanta *siguiente;
} NodoPlanta;

typedef struct{ // info de las casillas del jardin
    Vector3 posicion;
    Planta *planta;
    bool ocupada;
} Casilla;

Casilla jardin[TOTAL_CASILLAS];
Planta *plantaSeleccionada = NULL;
float tiempoAnimacion = 0;
int solesDisponibles = 100000;

//prototipos de funciones
void planta_siguiendo_mouse(Vector2 mouse, Camera3D camara, float escala);
int es_planta(Planta *planta, const char *nombre);
void quitar_planta(int indice);
void normalizar(Planta *planta);
void cargar_plantas(Planta plantas[]);
void liberar_memoria_plants(Planta plantas[]);
void agregar_planta(NodoPlanta **lista, Planta *planta);
void eliminar_planta(NodoPlanta **lista, Planta *planta);
int contar_plantas(NodoPlanta *lista);
int esta_seleccionada(NodoPlanta *lista, Planta *planta);
bool alternar_planta(NodoPlanta **lista, Planta *planta);
Planta *obtener_planta_patio(NodoPlanta *lista, int indice);
void liberar_lista_plantas(NodoPlanta *lista);
void dibujar_modelo_3D(Planta *planta, float x, float y);
float rebote_planta(float tiempo, int indice, float escala);
float escala_planta_jardin(Planta *planta, float escala);
void dibujar_plantas_sembradas(float escala);

// funcion para obtener el tipo de planta
int es_planta(Planta *planta, const char *nombre){
    return strcmp(planta->nombre, nombre) == 0;
}

// quitar la planta de una casilla
void quitar_planta(int indice){

    jardin[indice].ocupada = false;
    jardin[indice].planta = NULL;
}

// Normalizar modelos
void normalizar(Planta *planta){

    BoundingBox limites = GetModelBoundingBox(planta->modelo);
    Vector3 centro = { (limites.min.x + limites.max.x) / 2.0f,  (limites.min.y + limites.max.y) / 2.0f, (limites.min.z + limites.max.z) / 2.0f};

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

    planta->escala = 1.0f / mayor;

    planta->posicion = (Vector3){ -centro.x * planta->escala, -centro.y * planta->escala +0.5f, -centro.z * planta->escala };
}

// cargar los modelos de todas las plantas disponibles en el juego y sus datos (en arreglo)
void cargar_plantas(Planta plantas[]){

    plantas[0] = (Planta){"Carnivora morada",150,"../../assets/modelos_3d/carnivora_morada.glb"};
    plantas[1] = (Planta){"Hongo hipno",75,"../../assets/modelos_3d/hongo_hipno.glb"};
    plantas[2] = (Planta){"Batatamina",125,"../../assets/modelos_3d/batatamina_.glb"};
    plantas[3] = (Planta){"Lanzaguisantes azul",175,"../../assets/modelos_3d/lanzaG_azuul.glb"};
    plantas[4] = (Planta){"Mininocturnas",150,"../../assets/modelos_3d/mininocturnas.glb"};
    plantas[5] = (Planta){"Lanzaguisantes",100,"../../assets/modelos_3d/Lguizantes.glb"};
    plantas[6] = (Planta){"Girasol",50,"../../assets/modelos_3d/Girasol.glb"};
    plantas[7] = (Planta){"Nuez",50,"../../assets/modelos_3d/nuez.glb"};
    plantas[8] = (Planta){"Jalapeno",125,"../../assets/modelos_3d/jalapeno.glb"};
    plantas[9] = (Planta){"Maiz",100,"../../assets/modelos_3d/maiz.glb"};

    for (int i = 0; i < TOTAL_PLANTAS; i++){

        plantas[i].modelo = LoadModel(plantas[i].archivo);
        plantas[i].rotacion = 0;
        normalizar(&plantas[i]);
    }
}

// liberar memoria de los modelos 3D de las plantas
void liberar_memoria_plants(Planta plantas[]){

    for (int i = 0; i < TOTAL_PLANTAS; i++){
        UnloadModel(plantas[i].modelo);
    }
}

// lista enlazada de plantas seleccionadas
void agregar_planta(NodoPlanta **lista, Planta *planta){

    NodoPlanta *nuevo = malloc(sizeof(NodoPlanta));
    nuevo->planta = planta;
    nuevo->siguiente = NULL;

    if (*lista == NULL){
        *lista = nuevo;
    }
    else{
        NodoPlanta *actual = *lista;

        while (actual->siguiente != NULL){
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
    }
}

// eliminar nodo de la lista enlazada
void eliminar_planta(NodoPlanta **lista, Planta *planta){
    NodoPlanta *actual = *lista;
    NodoPlanta *anterior = NULL;

    while (actual != NULL){
        if (actual->planta == planta){

            if (anterior == NULL){
                *lista = actual->siguiente;
            }
            else{
                anterior->siguiente = actual->siguiente;
            }

            free(actual);
            return;
        }

        anterior = actual;
        actual = actual->siguiente;
    }
}

// total de plantas seleccionadas para el juego
int contar_plantas(NodoPlanta *lista){

    int total = 0;
    while (lista != NULL){
        total++;
        lista = lista->siguiente;
    }
    return total;
}

// sirve para evitar que una misma planta se agregue dos veces a la lista de seleccionadas
int esta_seleccionada(NodoPlanta *lista, Planta *planta){

    while (lista != NULL){
        if (lista->planta == planta){
            return 1;
        }
        lista = lista->siguiente;
    }

    return 0;
}

// seleccionar o quitar una planta de la seleccion total de 5 para el juego
bool alternar_planta(NodoPlanta **lista, Planta *planta){
    if (esta_seleccionada(*lista, planta)){
        eliminar_planta(lista, planta);
    }
    else if (contar_plantas(*lista) < MAX_PLANTAS){
        agregar_planta(lista, planta);
    }
    else{
        return false;
    }

    return true;
}

// busca una planta dentro de la lista segun su posicion
Planta *obtener_planta_patio(NodoPlanta *lista, int indice){

    for (int i = 0; i < indice && lista != NULL; i++){
        lista = lista->siguiente;
    }

    if (lista != NULL){
        return lista->planta;
    }
    return NULL;
}

// libera la memoria de todos los nodos de la lista enlazada
void liberar_lista_plantas(NodoPlanta *lista){

    while (lista != NULL){
        NodoPlanta *temporal = lista;
        lista = lista->siguiente;
        free(temporal);
    }
}

// dibujar las plantas en los cuadros cafes de la seleccion de plantas a jugar
void dibujar_modelo_3D(Planta *planta, float x, float y){ // coordenadas del lugar donde se dibujara la planta (cuadro cafe)

    float escalaFinal = planta->escala * 0.80f;

    Vector3 posicion = {x + planta->posicion.x * 0.80f , y + planta->posicion.y * 0.80f - 0.5, planta->posicion.z * 0.80f};
    Vector3 ejeRotacion = {0, 1, 0};
    Vector3 escala = {escalaFinal, escalaFinal, escalaFinal};

    DrawModelEx(planta->modelo, posicion, ejeRotacion, planta->rotacion, escala, WHITE);
}

// simula rebote de las plantas o movimiento en el jardin
float rebote_planta(float tiempo, int indice, float escala){

    float rebote = sinf(tiempo * 3.2f + indice * 0.7f);
    if (rebote < 0){
        rebote = -rebote;
    }
    return rebote * 0.20f * escala;
}

// tamaño final de planta cuando se dibuje en una casilla del jardin
float escala_planta_jardin(Planta *planta, float escala){

    float anchoCasilla = (ANCHO_JARDIN / COLUMNAS_JARDIN) * escala;
    float escalaFinal = planta->escala * anchoCasilla * PROPORCION_PLANTA_CASILLA;

    if (es_planta(planta, "Nuez")){
        escalaFinal *= 0.75f;
    }
    if (es_planta(planta, "Mininocturnas")){
        escalaFinal *= 0.80f;
    }
    return escalaFinal;
}

// dibujar plantas sembradas
void dibujar_plantas_sembradas(float escala){

    for (int i = 0; i < TOTAL_CASILLAS; i++){

        if (jardin[i].ocupada == false){ // ignora las vacias
            continue;
        }

        Planta *planta = jardin[i].planta;
        float escalaFinal = escala_planta_jardin(planta, escala);
        float factorPosicion = escalaFinal / planta->escala;
        float ajusteAltura = 0; // por errores lo agregue (se veia solo la mitad del LG azul)

        if (es_planta(planta, "Lanzaguisantes azul")){
            ajusteAltura = 0.03f;
        }
        if (es_planta(planta, "Hongo hipno")){
            ajusteAltura = 0.03f;
        }
        if (es_planta(planta, "Nuez")){
            ajusteAltura = -0.025f;
        }

        float rotacion = 90.0f;
        if (es_planta(planta, "Carnivora morada") ||  es_planta(planta, "Mininocturnas")){
            rotacion += 180.0f;
        }

        if (es_planta(planta, "Lanzaguisantes")){
            rotacion -= 90.0f;
        }

        Vector3 posicion = { jardin[i].posicion.x + planta->posicion.x * factorPosicion,
            jardin[i].posicion.y + planta->posicion.y * factorPosicion + ajusteAltura + rebote_planta(tiempoAnimacion, i, escala),
            jardin[i].posicion.z + planta->posicion.z * factorPosicion
        };
        Vector3 ejeRotacion = {0, 1, 0};
        Vector3 tamanio = {escalaFinal, escalaFinal, escalaFinal};

        DrawModelEx(planta->modelo, posicion, ejeRotacion, rotacion, tamanio, WHITE);
    }
}

// dibuja la planta seleccionada y hace que siga el mouse
void planta_siguiendo_mouse(Vector2 mouse, Camera3D camara, float escala){
    Vector3 punto;
    if (!punto_suelo(mouse, camara, &punto)) return;

    float Tam_FinalPlanta = escala_planta_jardin(plantaSeleccionada, escala);
    float factorPosicion = Tam_FinalPlanta / plantaSeleccionada->escala;
    float rotacion = 90;

    if (es_planta(plantaSeleccionada, "Carnivora morada") || es_planta(plantaSeleccionada, "Mininocturnas")){
        rotacion += 180;
    }
    if (es_planta(plantaSeleccionada, "Lanzaguisantes")){
        rotacion -= 90;
    }

    DrawModelEx(plantaSeleccionada->modelo,
        (Vector3){punto.x + plantaSeleccionada->posicion.x * factorPosicion,
            0.03f + plantaSeleccionada->posicion.y * factorPosicion + rebote_planta(tiempoAnimacion, 0, escala),
            punto.z + plantaSeleccionada->posicion.z * factorPosicion},
        (Vector3){0, 1, 0}, rotacion,
        (Vector3){Tam_FinalPlanta, Tam_FinalPlanta, Tam_FinalPlanta}, WHITE
    );
}

#endif
