
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TEX_WIDTH 64
#define TEX_HEIGHT 64
#define MAX_VOXELES 60000

// struct para guardar la lista de vecinos de cada punto
typedef struct Vecino{
    int destino;
    struct Vecino *sig;
}Vecino;

// struct para guardar la info de cada punto
typedef struct{
    int id;
    char nombre[50];
    float x;
    float y;
    float z;
    float h;
    float v;
    Vecino *adyacente;
}Punto;

// ARBOL BINARIO DE DIALOGOS
typedef struct Nodo {
    int dato;
    const char *texto;
    int expresion;
    int final_num;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

// texturas: piel, ceja y boca
static GLuint textura_piel;
static GLuint textura_ceja;
static GLuint textura_boca;
static GLuint textura_ojos_negro;
static GLuint textura_ojos_blanco;

// variables para manejar el grafo
Punto *grafo;
Punto *grafos_expresion[4];
int total_puntos;
int estado_actual = 0;
int *ids_pintar;

// controlar la visualizacion de la malla
int mostrar_malla = 0;

// rotacion
float rot_x = 0.0f;
float rot_y = 0.0f;
float rot_z = 0.0f;
float rotacion_expresion = 0.0f;
int direccion_enojado = 1;

// traslacion
static float tras_x = 0.0f;
static float tras_y = 0.0f;
static float tras_z = 0.0f;

// escalar
static float escala = 1.0f;

// tipos de camara
int currentProjection = 2;

// luz
const GLfloat light_ambient[]  = {0.50f, 0.50f, 0.50f, 1.0f};
const GLfloat light_diffuse[]  = {0.60f, 0.60f, 0.60f, 1.0f};
const GLfloat light_specular[] = {0.50f, 0.50f, 0.50f, 1.0f};
const GLfloat light_position[] = {-3.0f, 3.0f, 5.0f, 1.0f};

// materiales
GLfloat mat_ambient[]   = {1.0f, 1.0f, 1.0f, 1.0f};
GLfloat mat_diffuse[]   = {1.0f, 1.0f, 1.0f, 1.0f};
const GLfloat mat_specular[]  = {0.15f, 0.15f, 0.15f, 1.0f};
const GLfloat mat_shininess[] = {15.0f};

// la boca
const GLfloat mat_specular_boca[]  = {0.45f, 0.45f, 0.45f, 1.0f};
const GLfloat mat_shininess_boca[] = {40.0f};

// voz de la muñeca
typedef struct{
    int x;
    int y;
    int z;
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Voxel;

Voxel voxeles[MAX_VOXELES];
int total_voxeles = 0;
#define MUN_ESCALA_ESCENA (1.0f / 95.0f)

float MUN_CENTRO_X = 57.0f;//Centro X de la muñeca
float MUN_CENTRO_Y = 285.0f;//Centro Y de la muñeca
float MUN_CENTRO_Z = 3.0f;//Centro Z de la muñeca
float MUN_ANCHO_OJOS = 26.0f;//Distancia entre los ojos
float MUN_OJOS_X = 57.0f;//Posición X de los ojos
float MUN_OJOS_Y = 318.5f;//Posición Y de los ojos
float MUN_CARA_Z = 31.0f;//Profundidad de la cara


// prototipos de funciones
void crear_punto(int idx, int id, char *nombre, float x, float y);
int contar_puntos(const char *txt_puntos);
Punto* leer_puntos(const char *txt_puntos);
void leer_triangulos(int **triangulos, int *total_triangulos);
void imprimir_puntos(Punto *grafo);
void crear_arista(int origen, int destino);
int contar_aristas(const char *txt_aristas);
void leer_aristas(Punto *g, const char *txt_aristas);
void setCamara(void);

char* obtener_region(int id, float x, float y);
void leer_expresiones(const char *txt_ids, int *ids);
void mover_punto(Punto *grafo_actual, int id, float dx, float dy);
void modi_caras(int *ids);
void feliz(Punto *grafo, int *ids);
void enojado(Punto *grafo, int *ids);
void triste(Punto *grafo, int *ids);
void keyboard01(unsigned char key, int x, int y);

void crear_textura(GLuint *id, int r, int g, int b);
void cargar_texturas(void);
void rellenar_region(const char *nombre, GLuint textura);
void rellenar_triangulos(GLuint textura, int *borde, int cantidad_borde);
void aplicar_material(int es_boca);
void actualizar_material(void);

void display(void);
void init(void);
void reshape(int width, int height);
void specialKeys(int tecla, int x, int y);
void animar_expresion(int valor);

// funciones de l cuerpo
int leer_muneca(void);
void dibujar_muneca(void);
void superponer_cara(void);

// arboles de dialogo
Nodo* crear_nodo(int dato, const char *texto, int expresion, int final_num);
Nodo* insertar(Nodo *raiz, int dato, const char *texto, int expresion, int final_num);
Nodo* buscar(Nodo *raiz, int dato);
void construir_arbol_dialogos(void);
void dialogo_entrar_nodo(Nodo *n);
void dialogo_paso_siguiente(void);
void dialogo_dibujar_caja_principal(void);
void dialogo_dibujar_opciones(void);
void dialogo_dibujar_final(void);
void dialogo_color(int r, int g, int b);
void dibujar_texto_2d(float x, float y, const char *texto);
void dialogo_texto(const char *str, float x, float y, int r, int g, int b);
void caja_dialogo(float x, float y, float w, float h);


static Nodo *arbol_nodo = NULL;

static int dialogo_fase = 1;
static Nodo *dialogo_nodo = NULL;
static Nodo *dialogo_hijo = NULL;
static int dialogo_expr = 0;


// PUNTOS

// funcion para crear puntos de la cara
void crear_punto(int idx, int id, char *nombre, float x, float y){
    grafo[idx].id = id;
    strcpy(grafo[idx].nombre, nombre);
    grafo[idx].x = x;
    grafo[idx].y = y;
    grafo[idx].h = (x + 1.0f) / 2.0f;
    grafo[idx].v = (y + 1.0f) / 2.0f;
    grafo[idx].adyacente = NULL;
}

// obtener region
char* obtener_region(int id, float x, float y){
    float ojo_izq_x1 = 136.0f/368.0f, ojo_izq_x2 = 179.0f/368.0f, ojo_izq_y1 = 154.0f/421.0f, ojo_izq_y2 = 172.0f/421.0f;
    float nariz_x1 = 184.0f/368.0f, nariz_x2 = 218.0f/368.0f, nariz_y1 = 158.0f/421.0f, nariz_y2 = 221.0f/421.0f;
    float ojo_der_x1 = 221.0f/368.0f, ojo_der_x2 = 263.0f/368.0f, ojo_der_y1 = 150.0f/421.0f, ojo_der_y2 = 167.0f/421.0f;

    int ceja_izq_ids[11] = {55, 86, 120, 123, 180, 162, 311, 221, 325, 76, 77};
    int ceja_der_ids[8] = {25, 288, 63, 89, 96, 103, 111, 48};
    int pupila_der[6] = {396, 46, 1, 397, 8, 379};
    int pupila_izq[8] = {368, 53, 372, 0, 382, 110, 376, 154};

    int boca_ids[46] = {59, 100, 102, 130, 164, 168, 174, 177, 179, 195, 209, 212, 213, 214, 216, 217, 219, 232, 234, 238,
    243, 244, 249, 259, 264, 265, 271, 284, 289, 294, 301, 307, 308, 313, 314, 318, 328, 329, 337, 342, 344, 347, 357, 380, 386, 390};

    for(int i = 0; i < 11; i++){
        if(id == ceja_izq_ids[i]){
            return "CejaIzq";
        }
    }

    for(int i = 0; i < 8; i++){
        if(id == ceja_der_ids[i]){
            return "CejaDer";
        }
    }

    for(int i = 0; i < 8; i++){
        if(id == pupila_izq[i]){
            return "PupilaIzq";
        }
    }

    for(int i = 0; i < 6; i++){
        if(id == pupila_der[i]){
            return "PupilaDer";
        }
    }

    for(int i = 0; i < 46; i++){
        if(id == boca_ids[i]){
            return "Boca";
        }
    }

    if(x >= ojo_izq_x1 && x <= ojo_izq_x2 && y >= ojo_izq_y1 && y <= ojo_izq_y2){
        return "OjoIzq";
    }

    if(x >= ojo_der_x1 && x <= ojo_der_x2 && y >= ojo_der_y1 && y <= ojo_der_y2){
        return "OjoDer";
    }

    if(x >= nariz_x1 && x <= nariz_x2 && y >= nariz_y1 && y <= nariz_y2){
        return "Nariz";
    }

    return "PuntoExtraDeLaCara";
}

// funcion para contar el total de puntos en el txt
int contar_puntos(const char *txt_puntos){
    int contador = 0;
    char linea[100];

    FILE *archivo = fopen(txt_puntos, "r");

    if(archivo == NULL){
        printf("No se puede abrir el archivo, bye\n");
        exit(1);
    }

    while(fgets(linea, sizeof(linea), archivo) != NULL){
        contador++;
    }

    fclose(archivo);

    return contador;
}

// leer los puntos/coordenadas del txt para graficar la cara
Punto* leer_puntos(const char *txt_puntos){
    float x, y, z;
    char nombre[50];

    total_puntos = contar_puntos(txt_puntos);

    Punto *g = (Punto*)malloc(total_puntos * sizeof(Punto));
    grafo = g;

    FILE *archivo = fopen(txt_puntos, "r");

    if(archivo == NULL){
        printf("Error al abrir el archivo %s\n", txt_puntos);
        exit(1);
    }

    for(int i = 0; i < total_puntos; i++){
        fscanf(archivo, "%f %f %f", &x, &y, &z);
        strcpy(nombre, obtener_region(i, x, y));
        crear_punto(i, i, nombre, x * 2.0f - 1.0f, 1.0f - y * 2.0f);
        g[i].z = z;
    }

    fclose(archivo);

    return g;
}

// desplega lista de nodos con id nombre y coordenadas
void imprimir_puntos(Punto *grafo){
    for(int i = 0; i < total_puntos; i++){
        printf("%d   %s   %f    %f\n", grafo[i].id, grafo[i].nombre, grafo[i].x, grafo[i].y);
    }
}

// ARISTAS

// crea una arista y verifica que aun no este creada
void crear_arista(int origen, int destino){
    Vecino *actual = grafo[origen].adyacente;

    while(actual != NULL){
        if(actual->destino == destino){
            return;
        }

        actual = actual->sig;
    }

    Vecino *nuevo = (Vecino*)malloc(sizeof(Vecino));

    nuevo->destino = destino;
    nuevo->sig = grafo[origen].adyacente;
    grafo[origen].adyacente = nuevo;
}

// cuenta el numero de aristas que tenemos
int contar_aristas(const char *txt_aristas){
    int contador = 0;
    char linea[100];

    FILE *archivo = fopen(txt_aristas, "r");

    if(archivo == NULL){
        printf("No se puede abrir el archivo, bye\n");
        exit(1);
    }

    while(fgets(linea, sizeof(linea), archivo) != NULL){
        contador++;
    }

    fclose(archivo);

    return contador;
}

// lee las aristas o uniones del txt
void leer_aristas(Punto *g, const char *txt_aristas){
    int total_aristas = contar_aristas(txt_aristas);
    int origen, destino;

    grafo = g;

    FILE *archivo = fopen(txt_aristas, "r");

    if(archivo == NULL){
        printf("Error al abrir el archivo %s\n", txt_aristas);
        exit(1);
    }

    for(int i = 0; i < total_aristas; i++){
        fscanf(archivo, "%d %d", &origen, &destino);
        crear_arista(origen, destino);
        crear_arista(destino, origen);
    }

    fclose(archivo);
}

// lee los ids a mover para cada expresion
void leer_expresiones(const char *txt_ids, int *ids){
    FILE *archivo = fopen(txt_ids, "r");
    char nombre[50];

    if(archivo == NULL){
        printf("Error al abrir el archivo expresiones%s\n", txt_ids);
        exit(1);
    }

    for(int i = 0; i < 12; i++){
        fscanf(archivo, "%s %d", nombre, &ids[i]);
    }

    fclose(archivo);
}

// mover los puntos en el eje x o y
void mover_punto(Punto *grafo_actual, int id, float dx, float dy){
    if(id < 0 || id >= total_puntos){
        return;
    }

    grafo_actual[id].x = grafo_actual[id].x + dx;
    grafo_actual[id].y = grafo_actual[id].y + dy;
}

// sirve para generar las 4 caras
void modi_caras(int *ids){
    grafos_expresion[0] = leer_puntos("puntos_micara.txt");
    grafos_expresion[1] = leer_puntos("puntos_micara.txt");
    grafos_expresion[2] = leer_puntos("puntos_micara.txt");
    grafos_expresion[3] = leer_puntos("puntos_micara.txt");

    feliz(grafos_expresion[1], ids);
    enojado(grafos_expresion[2], ids);
    triste(grafos_expresion[3], ids);
}

// cara feliz
void feliz(Punto *grafo, int *ids){
    mover_punto(grafo, ids[0], -0.025f, 0.025f);
    mover_punto(grafo, ids[1],  0.025f, 0.025f);
    mover_punto(grafo, ids[2], 0.0f, 0.012f);
    mover_punto(grafo, ids[3], 0.0f, 0.005f);
    mover_punto(grafo, ids[6], 0.0f, -0.015f);
    mover_punto(grafo, ids[7], 0.0f,  0.015f);
    mover_punto(grafo, ids[9], 0.0f, -0.015f);
    mover_punto(grafo, ids[10], 0.0f,  0.015f);
}

// cara enojada
void enojado(Punto *grafo, int *ids){
    mover_punto(grafo, ids[4],  0.04f, -0.045f);
    mover_punto(grafo, ids[5], -0.04f, -0.045f);
    mover_punto(grafo, ids[0],  0.012f, -0.03f);
    mover_punto(grafo, ids[1], -0.012f, -0.03f);
    mover_punto(grafo, ids[2], 0.0f, -0.015f);
    mover_punto(grafo, ids[3], 0.0f,  0.025f);
    mover_punto(grafo, ids[6], 0.0f, -0.01f);
    mover_punto(grafo, ids[7], 0.0f,  0.01f);
    mover_punto(grafo, ids[9], 0.0f, -0.01f);
    mover_punto(grafo, ids[10], 0.0f,  0.01f);

}

// cara triste
void triste(Punto *grafo, int *ids){
    mover_punto(grafo, ids[0],  0.015f, -0.05f);
    mover_punto(grafo, ids[1], -0.015f, -0.05f);
    mover_punto(grafo, ids[4],  0.015f, 0.05f);
    mover_punto(grafo, ids[5], -0.015f, 0.05f);
    mover_punto(grafo, ids[8], 0.0f, -0.015f);
    mover_punto(grafo, ids[11], 0.0f, -0.015f);

}

// animacion de rotacion segun la expresion
void animar_expresion(int valor){
    if(estado_actual == 2){
        rotacion_expresion += 2.5f * direccion_enojado;

        if(rotacion_expresion >= 12.0f){
            direccion_enojado = -1;
        }
        else if(rotacion_expresion <= -12.0f){
            direccion_enojado = 1;
        }
    }
    else if(estado_actual == 3){
        if(rotacion_expresion < 15.0f){
            rotacion_expresion += 0.15f;
        }
    }
    else{
        rotacion_expresion = 0.0f;
        direccion_enojado = 1;
    }

    glutPostRedisplay();
    glutTimerFunc(16, animar_expresion, 0);
}

void actualizar_material(void){
    if(estado_actual == 2){
        mat_ambient[0] = 1.0f;
        mat_ambient[1] = 0.25f;
        mat_ambient[2] = 0.25f;

        mat_diffuse[0] = 1.0f;
        mat_diffuse[1] = 0.35f;
        mat_diffuse[2] = 0.35f;

        mat_ambient[3] = 0.65f;
        mat_diffuse[3] = 0.65f;
    }
    else if(estado_actual == 3){
        mat_ambient[0] = 0.25f;
        mat_ambient[1] = 0.35f;
        mat_ambient[2] = 1.0f;

        mat_diffuse[0] = 0.35f;
        mat_diffuse[1] = 0.45f;
        mat_diffuse[2] = 1.0f;

        mat_ambient[3] = 0.65f;
        mat_diffuse[3] = 0.65f;
    }
    else{
        mat_ambient[0] = 1.0f;
        mat_ambient[1] = 1.0f;
        mat_ambient[2] = 1.0f;

        mat_diffuse[0] = 1.0f;
        mat_diffuse[1] = 1.0f;
        mat_diffuse[2] = 1.0f;

        mat_ambient[3] = 1.0f;
        mat_diffuse[3] = 1.0f;
    }
}


// funcion para alterar con el teclado los estados de la cara
void keyboard01(unsigned char key, int x, int y){
    if(key == '1'){
        estado_actual = 0;
        rotacion_expresion = 0.0f;
        direccion_enojado = 1;
        grafo = grafos_expresion[0];
    }
    else if(key == '2'){
        estado_actual = 1;
        rotacion_expresion = 0.0f;
        direccion_enojado = 1;
        grafo = grafos_expresion[1];
    }
    else if(key == '3'){
        estado_actual = 2;
        rotacion_expresion = 0.0f;
        direccion_enojado = 1;
        grafo = grafos_expresion[2];
    }
    else if(key == '4'){
        estado_actual = 3;
        rotacion_expresion = 0.0f;
        direccion_enojado = 1;
        grafo = grafos_expresion[3];
    }
    else if(key == 'o' || key == 'O'){
        currentProjection = 2;
    }
    else if(key == 'p' || key == 'P'){
        currentProjection = 1;
    }
    else if(key == 'f' || key == 'F'){
        currentProjection = 3;
    }
    else if(key == '+'){
        escala += 0.1f;
    }
    else if(key == '-'){
        escala -= 0.1f;
        if(escala < 0.1f)
            escala = 0.1f;
    }
    else if(key == 'x'){
        tras_x += 0.1f;
    }
    else if(key == 'X'){
        tras_x -= 0.1f;
    }
    else if(key == 'y'){
        tras_y += 0.1f;
    }
    else if(key == 'Y'){
        tras_y -= 0.1f;
    }
    else if(key == 'z'){
        tras_z += 0.1f;
    }
    else if(key == 'Z'){
        tras_z -= 0.1f;
    }
    else if(key == 'n' || key == 'N'){
        rot_x = 0.0f;
        rot_y = 0.0f;
        rot_z = 0.0f;

        tras_x = 0.0f;
        tras_y = 0.0f;
        tras_z = 0.0f;

        escala = 1.0f;
    }
    else if(key == 'Q' || key == 'q'){
        exit(0);
    }
    else if(key == 27){
        exit(0);
    }
    else if(key == '0'){
        mostrar_malla = !mostrar_malla;
    }
    else if(dialogo_fase == 1 && key == 13){
        dialogo_fase = 2;
    }
    else if(dialogo_fase == 2 && (key == 'a' || key == 'A')){
        dialogo_hijo = dialogo_nodo->izq;
        dialogo_fase = 3;
    }
    else if(dialogo_fase == 2 && (key == 'b' || key == 'B')){
        dialogo_hijo = dialogo_nodo->der;
        dialogo_fase = 3;
    }
    else if(dialogo_fase == 3 && key == 13){
        dialogo_paso_siguiente();
    }
    else if(dialogo_fase == 4 && key == 13){
        exit(0);
    }

    glutPostRedisplay();
}

// TEXTURAS

void crear_textura(GLuint *id, int r, int g, int b){
    GLubyte imagen[TEX_HEIGHT][TEX_WIDTH][3];

    for(int i = 0; i < TEX_HEIGHT; i++){
        for(int j = 0; j < TEX_WIDTH; j++){
            imagen[i][j][0] = (GLubyte)r;
            imagen[i][j][1] = (GLubyte)g;
            imagen[i][j][2] = (GLubyte)b;
        }
    }

    glGenTextures(1, id);
    glBindTexture(GL_TEXTURE_2D, *id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, imagen);
}

void cargar_texturas(void){
    crear_textura(&textura_piel, 252, 206, 182);
    crear_textura(&textura_ceja, 42, 25, 9);
    crear_textura(&textura_boca, 215, 135, 126);
    crear_textura(&textura_ojos_negro, 34, 25, 18);
    crear_textura(&textura_ojos_blanco, 232, 234, 246);
}

// aplica los parametros del material
void aplicar_material(int es_boca){
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);

    if(es_boca){
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular_boca);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess_boca);
    }
    else{
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
    }
}


// leer los triangulos del txt
void leer_triangulos(int **triangulos, int *total_triangulos){
    *total_triangulos = contar_aristas("triangulos_micara.txt");

    *triangulos = (int*)malloc(*total_triangulos * 3 * sizeof(int));

    FILE *archivo = fopen("triangulos_micara.txt", "r");

    if(archivo == NULL){
        printf("No se pudo abrir triangulos_micara.txt\n");
        exit(1);
    }

    for(int i = 0; i < *total_triangulos; i++){
        fscanf(archivo, "%d %d %d", &(*triangulos)[i * 3], &(*triangulos)[i * 3 + 1], &(*triangulos)[i * 3 + 2]);
    }

    fclose(archivo);
}

// rellenar la cara o las regiones
void rellenar_triangulos(GLuint textura, int *borde, int cantidad_borde){
    static int *triangulos = NULL;
    static int total_triangulos = 0;
    static float *normales = NULL;

    if(triangulos == NULL){
        leer_triangulos(&triangulos, &total_triangulos);
        normales = (float*)malloc(total_puntos * 3 * sizeof(float));
    }

    if(borde == NULL){
        for(int i = 0; i < total_puntos * 3; i++)
            normales[i] = 0.0f;

        for(int i = 0; i < total_triangulos; i++){
            int a = triangulos[i * 3];
            int b = triangulos[i * 3 + 1];
            int c = triangulos[i * 3 + 2];

            float ux = grafo[b].x - grafo[a].x;
            float uy = grafo[b].y - grafo[a].y;
            float uz = grafo[b].z - grafo[a].z;

            float vx = grafo[c].x - grafo[a].x;
            float vy = grafo[c].y - grafo[a].y;
            float vz = grafo[c].z - grafo[a].z;

            float nx = uy * vz - uz * vy;
            float ny = uz * vx - ux * vz;
            float nz = ux * vy - uy * vx;

            if(nz < 0){
                nx = -nx;
                ny = -ny;
                nz = -nz;
            }

            float longitud = sqrtf(nx * nx + ny * ny + nz * nz);

            if(longitud > 0.0f){
                nx /= longitud;
                ny /= longitud;
                nz /= longitud;
            }

            for(int k = 0; k < 3; k++){
                int p = triangulos[i * 3 + k];

                normales[p * 3] += nx;
                normales[p * 3 + 1] += ny;
                normales[p * 3 + 2] += nz;
            }
        }

        for(int i = 0; i < total_puntos; i++){
            float nx = normales[i * 3];
            float ny = normales[i * 3 + 1];
            float nz = normales[i * 3 + 2];

            float longitud = sqrtf(nx * nx + ny * ny + nz * nz);

            if(longitud > 0.0f){
                normales[i * 3] /= longitud;
                normales[i * 3 + 1] /= longitud;
                normales[i * 3 + 2] /= longitud;
            }
            else{
                normales[i * 3] = 0.0f;
                normales[i * 3 + 1] = 0.0f;
                normales[i * 3 + 2] = 1.0f;
            }
        }

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textura);
        glColor3f(1, 1, 1);

        aplicar_material(0);
    }

    glEnable(GL_POLYGON_OFFSET_FILL);

    if(borde == NULL)
        glPolygonOffset(5, 5);
    else if(textura == textura_ojos_negro)
        glPolygonOffset(1, 1);
    else
        glPolygonOffset(3, 3);

    if(borde == NULL){
        glBegin(GL_TRIANGLES);

        for(int i = 0; i < total_triangulos; i++){
            for(int k = 0; k < 3; k++){
                int p = triangulos[i * 3 + k];

                glNormal3f(normales[p * 3], normales[p * 3 + 1], normales[p * 3 + 2]);
                glTexCoord2f(grafo[p].h, grafo[p].v);
                glVertex3f(grafo[p].x, grafo[p].y, grafo[p].z);
            }
        }

        glEnd();
    }
    else{
        float area = 0;

        for(int k = 0; k < cantidad_borde; k++){
            int p = borde[k];
            int q = borde[(k + 1) % cantidad_borde];

            area += grafo[p].x * grafo[q].y - grafo[q].x * grafo[p].y;
        }

        float orientacion;

        if(area >= 0)
            orientacion = 1;
        else
            orientacion = -1;

        float pieza[64][8];
        float recorte[64][8];

        for(int i = 0; i < total_triangulos; i++){
            int cantidad_pieza = 3;

            for(int k = 0; k < 3; k++){
                int p = triangulos[i * 3 + k];

                pieza[k][0] = grafo[p].x;
                pieza[k][1] = grafo[p].y;
                pieza[k][2] = grafo[p].z;
                pieza[k][3] = grafo[p].h;
                pieza[k][4] = grafo[p].v;
                pieza[k][5] = normales[p * 3];
                pieza[k][6] = normales[p * 3 + 1];
                pieza[k][7] = normales[p * 3 + 2];
            }

            for(int k = 0; k < cantidad_borde && cantidad_pieza > 0; k++){
                int p = borde[k];
                int q = borde[(k + 1) % cantidad_borde];
                int cantidad_recorte = 0;

                for(int j = 0; j < cantidad_pieza; j++){
                    float *actual = pieza[j];
                    float *previo = pieza[(j + cantidad_pieza - 1) % cantidad_pieza];

                    float da = orientacion * ((grafo[q].x - grafo[p].x) * (actual[1] - grafo[p].y) - (grafo[q].y - grafo[p].y) * (actual[0] - grafo[p].x));
                    float dp = orientacion * ((grafo[q].x - grafo[p].x) * (previo[1] - grafo[p].y) - (grafo[q].y - grafo[p].y) * (previo[0] - grafo[p].x));

                    if((da >= 0) != (dp >= 0)){
                        float t = dp / (dp - da);

                        for(int c = 0; c < 8; c++)
                            recorte[cantidad_recorte][c] = previo[c] + t * (actual[c] - previo[c]);

                        cantidad_recorte++;
                    }

                    if(da >= 0){
                        for(int c = 0; c < 8; c++)
                            recorte[cantidad_recorte][c] = actual[c];

                        cantidad_recorte++;
                    }
                }

                for(int j = 0; j < cantidad_recorte; j++)
                    for(int c = 0; c < 8; c++)
                        pieza[j][c] = recorte[j][c];

                cantidad_pieza = cantidad_recorte;
            }

            if(cantidad_pieza >= 3){
                glBegin(GL_POLYGON);

                for(int j = 0; j < cantidad_pieza; j++){
                    glNormal3f(pieza[j][5], pieza[j][6], pieza[j][7]);
                    glTexCoord2f(pieza[j][3], pieza[j][4]);
                    glVertex3f(pieza[j][0], pieza[j][1], pieza[j][2]);
                }

                glEnd();
            }
        }
    }

    glDisable(GL_POLYGON_OFFSET_FILL);

    if(borde == NULL)
        glDisable(GL_TEXTURE_2D);

    glNormal3f(0, 0, 1);
}

void init(void){
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
}

// Configurar el tipo de camara
void setCamara(void){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    int width = glutGet(GLUT_WINDOW_WIDTH);
    int height = glutGet(GLUT_WINDOW_HEIGHT);
    float aspect = (float)width / (float)height;

    if(currentProjection == 1){
        gluPerspective(45.0f, aspect, 1.0f, 10.0f);
    }
    else if(currentProjection == 2){
        float aspecto = 368.0f / 421.0f;

        if((float)width / height > aspecto){
            float ancho = aspecto * height / width;
            glOrtho(-1.0f / ancho, 1.0f / ancho, -1.0, 1.0, 1.0, 20.0);
        }
        else{
            float alto = width / (aspecto * height);
            glOrtho(-1.0, 1.0, -1.0f / alto, 1.0f / alto, 1.0, 20.0);
        }
    }
    else if(currentProjection == 3){
        glFrustum(-0.4 * aspect, 0.4 * aspect, -0.4, 0.4, 1.5, 20.0f);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
}

// convex hull para la envoltura
void rellenar_region(const char *nombre, GLuint textura){
    if(nombre == NULL){
        rellenar_triangulos(textura, NULL, 0);
        return;
    }

    int *indices_puntos = (int*)malloc(total_puntos * sizeof(int));
    int *puntos_borde = (int*)malloc(total_puntos * sizeof(int));

    int cantidad_puntos = 0;
    int cantidad_borde = 0;

    for(int indice_punto = 0; indice_punto < total_puntos; indice_punto++){
        if(strcmp(grafo[indice_punto].nombre, nombre) == 0){
            indices_puntos[cantidad_puntos++] = indice_punto;
        }
    }

    if(cantidad_puntos >= 3){
        int punto_inicio = indices_puntos[0];

        for(int posicion = 1; posicion < cantidad_puntos; posicion++){
            if(grafo[indices_puntos[posicion]].x < grafo[punto_inicio].x){
                punto_inicio = indices_puntos[posicion];
            }
        }

        int punto_actual = punto_inicio;

        do{
            puntos_borde[cantidad_borde++] = punto_actual;
            int punto_siguiente = indices_puntos[0];

            if(punto_siguiente == punto_actual)
                punto_siguiente = indices_puntos[1];

            for(int posicion = 0; posicion < cantidad_puntos; posicion++){
                int punto_candidato = indices_puntos[posicion];

                if(punto_candidato == punto_actual)
                    continue;

                float producto_cruzado =
                    (grafo[punto_siguiente].x - grafo[punto_actual].x) * (grafo[punto_candidato].y - grafo[punto_actual].y) -
                    (grafo[punto_siguiente].y - grafo[punto_actual].y) * (grafo[punto_candidato].x - grafo[punto_actual].x);

                if(producto_cruzado < 0)
                    punto_siguiente = punto_candidato;
            }

            punto_actual = punto_siguiente;

        } while(punto_actual != punto_inicio && cantidad_borde < cantidad_puntos);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textura);
        glColor3f(1.0f, 1.0f, 1.0f);

        aplicar_material(strcmp(nombre, "Boca") == 0);

        rellenar_triangulos(textura, puntos_borde, cantidad_borde);
        glDisable(GL_TEXTURE_2D);
    }

    free(indices_puntos);
    free(puntos_borde);
}

// ARBOL BINARIO DE DIALOGOS
// crear el nodo aun no enlazado
Nodo* crear_nodo(int dato, const char *texto, int expresion, int final_num) {
    Nodo *nuevo = (Nodo*)malloc(sizeof(Nodo));

    nuevo->dato = dato;
    nuevo->texto = texto;
    nuevo->expresion = expresion;
    nuevo->final_num = final_num;
    nuevo->izq = NULL;
    nuevo->der = NULL;

    return nuevo;
}

// si el dato es menor va a la izquierda, si es mayor va a la derecha
Nodo* insertar(Nodo *raiz, int dato, const char *texto, int expresion, int final_num) {

    if(raiz == NULL){
        return crear_nodo(dato, texto, expresion, final_num);
    }

    if(dato < raiz->dato){
        raiz->izq = insertar(raiz->izq, dato, texto, expresion, final_num);
    }
    else if(dato > raiz->dato){
        raiz->der = insertar(raiz->der, dato, texto, expresion, final_num);
    }

    return raiz;
}

// busca la conversacion
Nodo* buscar(Nodo *raiz, int dato) {

    if(raiz == NULL || raiz->dato == dato){
        return raiz;
    }

    if(dato < raiz->dato){
        return buscar(raiz->izq, dato);
    }

    return buscar(raiz->der, dato);
}

// las conversaciones se insertan en preorden
void construir_arbol_dialogos(void){
    arbol_nodo = NULL;

    arbol_nodo = insertar(arbol_nodo, 150, "Asi que tu acabaste con mis zombies... Que puedes hacer contra mi?", 0, 0);

    // izq
    arbol_nodo = insertar(arbol_nodo, 140, "Defiendo mi jardin, y lo volvere a hacer.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 70, "Insolente! Te atreves a retarme?", 2, 0);

    arbol_nodo = insertar(arbol_nodo, 60, "Si, ven y pelea.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 30, "Entonces preparate para perder.", 2, 0);
    arbol_nodo = insertar(arbol_nodo, 20, "Empecemos ya!", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 10, "", 0, 1);
    arbol_nodo = insertar(arbol_nodo, 50, "Espera, piensalo.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 40, "", 0, 2);

    arbol_nodo = insertar(arbol_nodo, 130, "Dime que quieres de mi jardin.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 100, "Quiero sus plantas para mi ejercito.", 0, 0);
    arbol_nodo = insertar(arbol_nodo, 90, "Jamas te las dare.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 80, "", 0, 3);
    arbol_nodo = insertar(arbol_nodo, 120, "Quiza podamos negociar.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 110, "", 0, 4);

    // der
    arbol_nodo = insertar(arbol_nodo, 290, "Solo queria cuidar mis plantas, no busco pelea.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 220, "Jaja, me caes bien. Y si hacemos un trato?", 1, 0);

    arbol_nodo = insertar(arbol_nodo, 210, "Te escucho.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 180, "Compartimos el jardin y mis zombies te ayudan.", 1, 0);
    arbol_nodo = insertar(arbol_nodo, 170, "Trato hecho.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 160, "", 0, 5);
    arbol_nodo = insertar(arbol_nodo, 200, "Primero demuestra tu palabra.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 190, "", 0, 6);

    arbol_nodo = insertar(arbol_nodo, 280, "No confio en ti.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 250, "Nadie confia en mi... eso me duele.", 3, 0);
    arbol_nodo = insertar(arbol_nodo, 240, "Lo siento, quiza me equivoque.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 230, "", 0, 7);
    arbol_nodo = insertar(arbol_nodo, 270, "Es tu culpa por atacarme.", -1, 0);
    arbol_nodo = insertar(arbol_nodo, 260, "", 0, 8);
}

// cambia el color de los textos y figuras
void dialogo_color(int r, int g, int b){
    glColor3ub((GLubyte)r, (GLubyte)g, (GLubyte)b);
}

// funcion para escribir las conversaciones
void dibujar_texto_2d(float x, float y, const char *texto){
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0, 800, 0, 600);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
            glLoadIdentity();

            glRasterPos2f(x, y);

            for(const char *c = texto; *c != '\0'; c++){
                glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
            }

        glPopMatrix();

        glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_LIGHTING);
}

// texto corto de una linea
void dialogo_texto(const char *str, float x, float y, int r, int g, int b){
    glColor3ub((GLubyte)r, (GLubyte)g, (GLubyte)b);
    dibujar_texto_2d(x, y, str);
}


// caja morada para poner el texto
void caja_dialogo(float x, float y, float w, float h){
    int width = glutGet(GLUT_WINDOW_WIDTH);
    int height = glutGet(GLUT_WINDOW_HEIGHT);

    float aspecto = 368.0f / 421.0f;
    float izquierda, derecha, abajo, arriba;

    if((float)width / height > aspecto){
        float ancho = aspecto * height / width;

        izquierda = -1.0f / ancho;
        derecha = 1.0f / ancho;
        abajo = -1.0f;
        arriba = 1.0f;
    }
    else{
        float alto = width / (aspecto * height);

        izquierda = -1.0f;
        derecha = 1.0f;
        abajo = -1.0f / alto;
        arriba = 1.0f / alto;
    }

    float x1 = izquierda + (x / 800.0f) * (derecha - izquierda);
    float x2 = izquierda + ((x + w) / 800.0f) * (derecha - izquierda);

    float y1 = abajo + (y / 600.0f) * (arriba - abajo);
    float y2 = abajo + ((y + h) / 600.0f) * (arriba - abajo);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -5.0f);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    dialogo_color(66, 50, 78);

    glBegin(GL_QUADS);
        glVertex3f(x1, y1, 0.0f);
        glVertex3f(x2, y1, 0.0f);
        glVertex3f(x2, y2, 0.0f);
        glVertex3f(x1, y2, 0.0f);
    glEnd();

    glPopMatrix();
}


// entra al dialogo de la villana
void dialogo_entrar_nodo(Nodo *n){
    if(n == NULL){
        return;
    }

    dialogo_nodo = n;
    dialogo_expr = n->expresion;

    if(dialogo_expr >= 0 && dialogo_expr < 4){
        grafo = grafos_expresion[dialogo_expr];
        estado_actual = dialogo_expr;

        rotacion_expresion = 0.0f;
        direccion_enojado = 1;
    }

    dialogo_fase = 1;
}

// despues de mostrar la respuesta de la granjera
void dialogo_paso_siguiente(void){
    Nodo *siguiente = dialogo_hijo->izq;

    if(siguiente == NULL || siguiente->final_num != 0){
        dialogo_fase = 4;
    }
    else{
        dialogo_entrar_nodo(siguiente);
    }
}


// dibuja la caja principal del dialogo y muestra el texto de la villana o la respuesta del jugador segun la fase
void dialogo_dibujar_caja_principal(void){
    float posicion_x = 48.0f,  posicion_y = 24.0f,  ancho_caja = 704.0f, alto_caja = 156.0f, margen_texto = 20.0f;

    caja_dialogo(posicion_x, posicion_y, ancho_caja, alto_caja);

    if(dialogo_fase == 1){

        dialogo_texto("Villana", posicion_x + margen_texto, posicion_y + alto_caja - 36.0f, 120, 220, 255);
        dialogo_texto(dialogo_nodo->texto, posicion_x + margen_texto, posicion_y + alto_caja - 66.0f, 245, 245, 245);
    }

    else{

        dialogo_texto("Tu", posicion_x + margen_texto, posicion_y + alto_caja - 36.0f, 150, 255, 160);
        dialogo_texto(dialogo_hijo->texto, posicion_x + margen_texto, posicion_y + alto_caja - 66.0f, 245, 245, 245);
    }
}

// mostrar las dos respuestas que puede elegir el jugador en el del dialogo
void dialogo_dibujar_opciones(void){
    const char *textos[2] = {dialogo_nodo->izq->texto, dialogo_nodo->der->texto};

    dialogo_texto("Elige tu respuesta: a o b", 400.0f, 186.0f, 0, 0, 0);

    for(int i = 0; i < 2; i++){
        float posicion_x;
        float posicion_y = 24.0f;
        float ancho_caja = 352.0f;
        float alto_caja = 144.0f;
        char texto_opcion[300];
        char letra_opcion;

        if(i == 0){
            posicion_x = 32.0f;
            letra_opcion = 'A';
        }
        else{
            posicion_x = 416.0f;
            letra_opcion = 'B';
        }

        dialogo_color(66, 50, 78);
        caja_dialogo(posicion_x, posicion_y, ancho_caja, alto_caja);
        snprintf(texto_opcion, sizeof(texto_opcion), "%c. %s", letra_opcion, textos[i]);

        dialogo_texto(texto_opcion, posicion_x + 22.0f, posicion_y + alto_caja - 36.0f, 245, 245, 245);
    }
}

// continuara que aparece al final
void dialogo_dibujar_final(void){
    glColor4f(0.0f, 0.0f, 0.0f, 235.0f / 255.0f);
    caja_dialogo(0.0f, 0.0f, 800.0f, 600.0f);

    dialogo_texto("CONTINUARA...", 350.0f, 300.0f, 255, 230, 120);
}


// lee las coordenadas y colores de los voxeles de la muneca
int leer_muneca(void){
    FILE *archivo = fopen("muneca_coords.txt", "r");
    int x, y, z, r, g, b;
    total_voxeles = 0;

    while(fscanf(archivo, "%d %d %d %d %d %d", &x, &y, &z, &r, &g, &b) == 6){

        voxeles[total_voxeles].x = x;
        voxeles[total_voxeles].y = y;
        voxeles[total_voxeles].z = z;
        voxeles[total_voxeles].r = (unsigned char)r;
        voxeles[total_voxeles].g = (unsigned char)g;
        voxeles[total_voxeles].b = (unsigned char)b;

        total_voxeles++;
    }

    fclose(archivo);
    return 1;
}

// dibuja el cuerpo de la muñeca, cada voxel es un cubo de su color
void dibujar_muneca(void){
    if(total_voxeles == 0)
        return;

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();

    glScalef(MUN_ESCALA_ESCENA, MUN_ESCALA_ESCENA, MUN_ESCALA_ESCENA);
    glScalef(0.90f, 0.90f, 0.90f);//Reducir el tamaño de la muñeca
    glTranslatef(-MUN_CENTRO_X, -MUN_CENTRO_Y, -MUN_CENTRO_Z);

    for(int i = 0; i < total_voxeles; i++){
        glColor3ub(voxeles[i].r, voxeles[i].g, voxeles[i].b);

        glPushMatrix();
        glTranslatef(voxeles[i].x, voxeles[i].y, voxeles[i].z);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    glPopMatrix();
}

// coloca la cara encima de la cara de la muneca
void superponer_cara(void){
    if(total_voxeles == 0)
        return;

    float ojos_x1 = 136.0f / 368.0f; // normalizar las coordenadas
    float ojos_x2 = 263.0f / 368.0f;
    float ojos_y = ((154.0f + 172.0f) / 2.0f + (150.0f + 167.0f) / 2.0f) / 2.0f / 421.0f;

    float ojos_centro_x = (ojos_x1 + ojos_x2) - 1.0f;
    float ojos_centro_y = 1.0f - ojos_y * 2.0f;
    float ojos_ancho = (ojos_x2 - ojos_x1) * 2.0f;

    float s = MUN_ANCHO_OJOS / ojos_ancho;

    glScalef(MUN_ESCALA_ESCENA, MUN_ESCALA_ESCENA, MUN_ESCALA_ESCENA); // cambia el tamaño general de la cara
    glTranslatef(-MUN_CENTRO_X, -MUN_CENTRO_Y, -MUN_CENTRO_Z); // coloca el centro de referencia de la muñeca en el origen
    glTranslatef(MUN_OJOS_X, MUN_OJOS_Y, MUN_CARA_Z); // coloca la cara sobre el rostro de la muñeca
    glScalef(s, s, s); // ajusta el tamaño para igualar la distancia entre los ojos
    glTranslatef(-ojos_centro_x, -ojos_centro_y, 0.0f); // centra la cara entre los ojos
}

// funcion para dibujar en la ventana
void display(void){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    setCamara();

    glRotatef(rot_x, 1.0f, 0.0f, 0.0f);
    glRotatef(rot_y, 0.0f, 1.0f, 0.0f);
    glRotatef(rot_z, 0.0f, 0.0f, 1.0f);
    glRotatef(rotacion_expresion, 0.0f, 1.0f, 0.0f);
    glScalef(escala, escala, escala);
    glTranslatef(tras_x, tras_y, tras_z);

    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    actualizar_material();

    // dibujar la muneca
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    dibujar_muneca();

    // dibujar la cara sobre la muneca
    glEnable(GL_LIGHTING);

    // desactivar transparencia
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

    glPushMatrix();

    superponer_cara();

    rellenar_region(NULL, textura_piel);
    rellenar_region("Boca", textura_boca);
    rellenar_region("CejaIzq", textura_ceja);
    rellenar_region("CejaDer", textura_ceja);
    rellenar_region("OjoDer", textura_ojos_blanco);
    rellenar_region("OjoIzq", textura_ojos_blanco);
    rellenar_region("PupilaIzq", textura_ojos_negro);
    rellenar_region("PupilaDer", textura_ojos_negro);

    glPopMatrix();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // aristas y puntos sin iluminacion
    glDisable(GL_LIGHTING);

    if(mostrar_malla == 1){
        glLineWidth(1.0f);
        glColor3f(0.0f, 0.0f, 0.0f);

        glBegin(GL_LINES);

        for(int i = 0; i < total_puntos; i++){
            Vecino *actual = grafo[i].adyacente;

            while(actual != NULL){
                if(actual->destino > i){
                    int j = actual->destino;

                    glVertex3f(grafo[i].x, grafo[i].y, grafo[i].z);
                    glVertex3f(grafo[j].x, grafo[j].y, grafo[j].z);
                }

                actual = actual->sig;
            }
        }

        glEnd();

        glPointSize(2.0f);
        glColor3f(1.0f, 0.0f, 0.0f);

        glBegin(GL_POINTS);

        for(int i = 0; i < total_puntos; i++)
            glVertex3f(grafo[i].x, grafo[i].y, grafo[i].z);

        glEnd();
    }

    // dibujar los textos y las cajas
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    if(dialogo_fase == 1 || dialogo_fase == 3)
        dialogo_dibujar_caja_principal();
    else if(dialogo_fase == 2)
        dialogo_dibujar_opciones();
    else
        dialogo_dibujar_final();

    glDisable(GL_BLEND);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glutSwapBuffers();
}

void specialKeys(int tecla, int x, int y){
    switch(tecla){
        case GLUT_KEY_UP:
            rot_x -= 5.0f;
            break;
        case GLUT_KEY_DOWN:
            rot_x += 5.0f;
            break;
        case GLUT_KEY_LEFT:
            rot_y -= 5.0f;
            break;
        case GLUT_KEY_RIGHT:
            rot_y += 5.0f;
            break;
    }

    glutPostRedisplay();
}

void reshape(int width, int height){
    if(height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    glutPostRedisplay();
}

int main(int argc, char **argv){
    static int ids[12];

    leer_expresiones("puntos_expresiones.txt", ids);
    ids_pintar = ids;

    modi_caras(ids);

    imprimir_puntos(grafo);

    leer_aristas(grafos_expresion[0], "aristas_micara.txt");
    leer_aristas(grafos_expresion[1], "aristas_micara.txt");
    leer_aristas(grafos_expresion[2], "aristas_micara.txt");
    leer_aristas(grafos_expresion[3], "aristas_micara.txt");

    grafo = grafos_expresion[0];

    // cargar los voxeles antes de iniciar la ventana
    leer_muneca();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(368 * 1.5, 421 * 1.5);
    glutInitWindowPosition(300, 100);
    glutCreateWindow("GC_RostroFase1 Celina Hernandez");

    glutFullScreen();

    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);

    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    init();
    cargar_texturas();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard01);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, animar_expresion, 0);

    construir_arbol_dialogos();
    dialogo_entrar_nodo(buscar(arbol_nodo, 150));

    glutMainLoop();

    return 0;
}
