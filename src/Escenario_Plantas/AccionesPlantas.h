// funciones especificas de las plantas(comer, lanzar, bombas etc)

#define MAX_PROYECTILES 250 // max de proyectiles activos al mismo tiempo
#define MAX_SOLES 20 // max de soles activos al mismo tiempo
#define VELOCIDAD_PROYECTIL 8.0f
#define INTERVALO_DISPARO 1.5f
#define INTERVALO_SOLES 7.0f

typedef struct{
    Vector3 posicion; // coordenadas x, y, z
    int danio;
    int fila;
    float tiempoVida;
    Color color;
    bool cubo;
    bool alentar;
    bool activo;
} ProyectilPlanta;

typedef struct{
    Vector3 posicion;
    bool activo;
} SolPlanta;

ProyectilPlanta proyectilesPlantas[MAX_PROYECTILES];
SolPlanta solesPlantas[MAX_SOLES];

float temporizadorPlanta[TOTAL_CASILLAS];
float tiempoEfectoPlanta[TOTAL_CASILLAS];// tiempo explocion
bool efectoLinea[TOTAL_CASILLAS]; // tipo de exploción

//prototipos de funciones
void inicializar_accion_planta(int indice);
void crear_proyectil_planta(Vector3 posicion, int fila, int danio, Color color, bool cubo, bool alentar);
void funcion_disparo(int indice, float tiempoEntreActualizaciones, float escala, int danio, Color color, bool cubo, bool alentar);
void actualizar_proyectiles_plantas(float tiempoEntreActualizaciones, float escala);
void dibujar_proyectiles_plantas(void);
void funcion_jalapeno(int indice, float tiempoEntreActualizaciones);
void funcion_carnivora(int indice, float tiempoEntreActualizaciones, float escala);
void funcion_hongo(int indice, float escala);
void funcion_batata(int indice, float tiempoEntreActualizaciones);
void funcion_girasol(int indice, float tiempoEntreActualizaciones, float escala);
void dibujar_soles_plantas(void);
bool recoger_soles(Ray rayo);
void actualizar_acciones_plantas(float tiempoEntreActualizaciones, float escala);
void dibujar_efectos_especiales(void);
void dibujar_acciones_plantas(void);

// inicializar todas las plantas con 1s de espera
void inicializar_accion_planta(int indice){

    tiempoEfectoPlanta[indice] = 0;
    efectoLinea[indice] = false;
    temporizadorPlanta[indice] = 1.0f;
}

// crear guisantes(proyectil)
void crear_proyectil_planta(Vector3 posicion, int fila, int danio, Color color, bool cubo, bool alentar){

    for (int i = 0; i < MAX_PROYECTILES; i++){

        if (!proyectilesPlantas[i].activo){ // agregar proyectil a arreglo (en pos libre)

            proyectilesPlantas[i].posicion = posicion;
            proyectilesPlantas[i].fila = fila;
            proyectilesPlantas[i].danio = danio;
            proyectilesPlantas[i].tiempoVida = 8.0f;
            proyectilesPlantas[i].color = color;
            proyectilesPlantas[i].cubo = cubo; // true: cubo, false: esfera
            proyectilesPlantas[i].alentar = alentar;
            proyectilesPlantas[i].activo = true;
            return;
        }
    }
}

// funcion que comprueba si ya paso el tiempo de espera y puede disparar más proyectiles
void funcion_disparo(int indice, float tiempoEntreActualizaciones, float escala, int danio, Color color, bool cubo, bool alentar){
    temporizadorPlanta[indice] -= tiempoEntreActualizaciones;

    if (temporizadorPlanta[indice] <= 0){
        Vector3 posicion = jardin[indice].posicion;
        posicion.x += 0.35f * escala;
        posicion.y += 0.65f * escala;
        crear_proyectil_planta(posicion, indice / COLUMNAS_JARDIN, danio, color, cubo, alentar);
        temporizadorPlanta[indice] = INTERVALO_DISPARO;
    }
}

// funcion que simula movimiento y colisiones de los proyectiles
void actualizar_proyectiles_plantas(float tiempoEntreActualizaciones, float escala){

    float xInicial = INICIO_X * escalaZombies;
    float xFinal = (INICIO_X + ANCHO_JARDIN) * escalaZombies;
    float zInicial = INICIO_Z * escalaZombies;
    float zFinal = (INICIO_Z + PROFUNDIDAD_JARDIN) * escalaZombies;

    for (int i = 0; i < MAX_PROYECTILES; i++){
        ProyectilPlanta *proyectil = &proyectilesPlantas[i];

        if (!proyectil->activo) continue;
        proyectil->posicion.x += VELOCIDAD_PROYECTIL * escala * tiempoEntreActualizaciones; // mueve en x
        proyectil->tiempoVida -= tiempoEntreActualizaciones;

        if (proyectil->tiempoVida <= 0){
            proyectil->activo = false;
            continue;
        }

        for (int j = 0; j < totalZombiesActivos; j++){

            if (!zombiesActivos[j].activo || zombiesActivos[j].fila != proyectil->fila + 1) continue; // ignora zombies inactivos o de otra fila

            if (zombiesActivos[j].x >= proyectil->posicion.x - 0.35f * escalaZombies && zombiesActivos[j].x <= proyectil->posicion.x + 0.35f * escalaZombies){

                restar_vida_zombie(j, proyectil->danio);
                if (proyectil->alentar){
                    zombiesActivos[j].tiempo_lento = -1.0f;
                }

                proyectil->activo = false;
                break;
            }
        }

        if (proyectil->activo && jefeActivo && zombieJefe.activo &&
            abs((proyectil->fila + 1) - zombieJefe.fila) <= 3 &&
            zombieJefe.x >= xInicial && zombieJefe.x < xFinal && zombieJefe.z >= zInicial && zombieJefe.z < zFinal){

            float radioJefe = 0.45f * TAMANO_JEFE * escalaZombies;

            if (proyectil->posicion.x >= zombieJefe.x - radioJefe &&
                proyectil->posicion.x <= zombieJefe.x + radioJefe){

                zombieJefe.vida -= proyectil->danio;

                if (proyectil->alentar){
                    zombieJefe.tiempo_lento = -1.0f;
                }

                if (zombieJefe.vida <= 0){
                    zombieJefe.vida = 0;
                    zombieJefe.activo = false;
                    jefeActivo = false;
                }

                proyectil->activo = false;
            }
        }
    }
}

// dibujar los proyectiles
void dibujar_proyectiles_plantas(void){

    for (int i = 0; i < MAX_PROYECTILES; i++){

        if (!proyectilesPlantas[i].activo){
            continue;
        }
        if (proyectilesPlantas[i].cubo){
            DrawCube(proyectilesPlantas[i].posicion, 0.15f, 0.15f , 0.15f , proyectilesPlantas[i].color);
        }
        else{
            DrawSphere(proyectilesPlantas[i].posicion, 0.12f , proyectilesPlantas[i].color);
        }
    }
}

// Jalapeño, quema toda la fila de zombies
void funcion_jalapeno(int indice, float tiempoEntreActualizaciones){

    temporizadorPlanta[indice] -= tiempoEntreActualizaciones;
    if (temporizadorPlanta[indice] <= 0){

        int fila = indice / COLUMNAS_JARDIN;

        for (int i = 0; i < totalZombiesActivos; i++){
            if (zombiesActivos[i].activo && zombiesActivos[i].fila == fila + 1){
                restar_vida_zombie(i, 1000);
            }
        }

        efectoLinea[indice] = true;
        tiempoEfectoPlanta[indice] = 1.0f;
        quitar_planta(indice);
    }
}

// Carnivora: se come al zombie que tiene enfrente
void funcion_carnivora(int indice, float tiempoEntreActualizaciones, float escala){

    if (temporizadorPlanta[indice] > 0){
        temporizadorPlanta[indice] -= tiempoEntreActualizaciones;
        return;
    }

    int fila = indice / COLUMNAS_JARDIN;
    float anchoCasilla = (ANCHO_JARDIN / COLUMNAS_JARDIN) * escala;

    for (int i = 0; i < totalZombiesActivos; i++){

        if (!zombiesActivos[i].activo || zombiesActivos[i].regresando || zombiesActivos[i].fila != fila + 1){
            continue;
        }

        if (zombiesActivos[i].x >= jardin[indice].posicion.x && zombiesActivos[i].x <= jardin[indice].posicion.x + anchoCasilla - 0.05){
            restar_vida_zombie(i, 1000);
            temporizadorPlanta[indice] = 5.0f;
            return;
        }
    }
}

// hongo hipnotico: el zombie regresa por donde vino
void funcion_hongo(int indice, float escala){

    int fila = indice / COLUMNAS_JARDIN;
    float anchoCasilla = (ANCHO_JARDIN / COLUMNAS_JARDIN) * escala;

    for (int i = 0; i < totalZombiesActivos; i++){

        if (!zombiesActivos[i].activo || zombiesActivos[i].regresando || zombiesActivos[i].fila != fila + 1){
            continue;
        } 

        if (zombiesActivos[i].x >= jardin[indice].posicion.x && zombiesActivos[i].x <= jardin[indice].posicion.x + anchoCasilla){

            zombiesActivos[i].regresando = true;
            zombiesActivos[i].atacandoPlanta = false;
            quitar_planta(indice);
            return;
        }
    }
}

// Batatamina: explota en cruz (arr, abaj, izq, der)
void funcion_batata(int indice, float tiempoEntreActualizaciones){
    temporizadorPlanta[indice] -= tiempoEntreActualizaciones;

    if (temporizadorPlanta[indice] <= 0){
        int filaPlanta = indice / COLUMNAS_JARDIN;
        int columnaPlanta = indice % COLUMNAS_JARDIN;

        for (int i = 0; i < totalZombiesActivos; i++){
            if (!zombiesActivos[i].activo) continue;

            int filaZombie = zombiesActivos[i].fila - 1;
            int columnaZombie = columna_zombie(zombiesActivos[i]);
            int distanciaColumna = abs(columnaZombie - columnaPlanta);
            int distanciaFila = abs(filaZombie - filaPlanta);

            if ((filaZombie == filaPlanta && distanciaColumna <= 3) || (columnaZombie == columnaPlanta && distanciaFila <= 3)){
                restar_vida_zombie(i, 1000);
            }
        }

        tiempoEfectoPlanta[indice] = 0.8f;
        quitar_planta(indice);
    }
}

// girasol: genera soles para sembrar mas plantas
void funcion_girasol(int indice, float tiempoEntreActualizaciones, float escala){

    temporizadorPlanta[indice] -= tiempoEntreActualizaciones;
    if (temporizadorPlanta[indice] <= 0){
        for (int i = 0; i < MAX_SOLES; i++){
            if (!solesPlantas[i].activo){

                solesPlantas[i].posicion = jardin[indice].posicion;
                solesPlantas[i].posicion.y += 2.5f * escala;
                solesPlantas[i].activo = true;
                break;
            }
        }

        temporizadorPlanta[indice] = INTERVALO_SOLES;
    }
}

// Dibujar soles del girasol
void dibujar_soles_plantas(void){

    for (int i = 0; i < MAX_SOLES; i++){

        if (!solesPlantas[i].activo){
            continue;
        }
        DrawSphere(solesPlantas[i].posicion, 0.28f * escalaZombies, GOLD);
    }
}

// funcion para poder recoger un sol haciendo clic sobre este
bool recoger_soles(Ray rayo){

    for (int i = 0; i < MAX_SOLES; i++){

        if (!solesPlantas[i].activo) continue;

        RayCollision colision = GetRayCollisionSphere(rayo, solesPlantas[i].posicion, 0.65f * escalaZombies);

        if (colision.hit){

            solesPlantas[i].activo = false;
            solesDisponibles += 50;
            return true;
        }
    }

    return false;
}

// actualizar todas las habilidades de las plants
void actualizar_acciones_plantas(float tiempoEntreActualizaciones, float escala){

    for (int i = 0; i < TOTAL_CASILLAS; i++){
        if (!jardin[i].ocupada){

            if (tiempoEfectoPlanta[i] > 0){ // no esta ocupada la casilla pero si hay tiempo de efecto
                tiempoEfectoPlanta[i] -= tiempoEntreActualizaciones;
            }
            continue;
        }

        Planta *planta = jardin[i].planta;

        if (es_planta(planta, "Maiz")){
            funcion_disparo(i, tiempoEntreActualizaciones, escala, 2, GOLD, true, false);
        }
        else if (es_planta(planta, "Lanzaguisantes azul")){
            funcion_disparo(i, tiempoEntreActualizaciones, escala, 2, BLUE, false, true);
        }
        else if (es_planta(planta, "Mininocturnas")){
            funcion_disparo(i, tiempoEntreActualizaciones, escala, 1, (Color){255, 255, 190, 155}, true, false);
        }
        else if (es_planta(planta, "Lanzaguisantes")){
            funcion_disparo(i, tiempoEntreActualizaciones, escala, 2, GREEN, false, false);
        }
        else if (es_planta(planta, "Jalapeno")){
            funcion_jalapeno(i, tiempoEntreActualizaciones);
        }
        else if (es_planta(planta, "Carnivora morada")){
            funcion_carnivora(i, tiempoEntreActualizaciones, escala);
        }
        else if (es_planta(planta, "Hongo hipno")){
            funcion_hongo(i, escala);
        }
        else if (es_planta(planta, "Batatamina")){
            funcion_batata(i, tiempoEntreActualizaciones);
        }
        else if (es_planta(planta, "Girasol")){
            funcion_girasol(i, tiempoEntreActualizaciones, escala);
        }
    }

    actualizar_proyectiles_plantas(tiempoEntreActualizaciones, escala);
}

// dibujar lineas de fuego y explosiones (jalapeño y batata)
void dibujar_efectos_especiales(void){

    for (int i = 0; i < TOTAL_CASILLAS; i++){
        if (tiempoEfectoPlanta[i] <= 0){
            continue;
        }

        if (efectoLinea[i]){ // efecto del jalapeño

            float centroX = (INICIO_X + ANCHO_JARDIN / 2.0f) * escalaZombies;
            float altura = 0.25f * escalaZombies;

            /* Linea roja principal */
            DrawCube((Vector3){centroX, altura + 0.08f * escalaZombies, jardin[i].posicion.z}, ANCHO_JARDIN * escalaZombies, 0.20f * escalaZombies, 0.55f * escalaZombies, (Color){255, 15, 0, 230});
        }
        else{

            DrawSphere(jardin[i].posicion, (0.7f + tiempoEfectoPlanta[i]) * escalaZombies, (Color){255, 100, 20, 130});
        }
    }
}

// Dibujar todo los tipos de ataque
void dibujar_acciones_plantas(void){

    dibujar_proyectiles_plantas();
    dibujar_soles_plantas();
    dibujar_efectos_especiales();
}