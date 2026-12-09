
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TEX_WIDTH 64
#define TEX_HEIGHT 64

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

//rotación
float rot_x = 0.0f;
float rot_y = 0.0f;
float rot_z = 0.0f;
//traslacion
static float tras_x = 0.0f;
static float tras_y = 0.0f;
static float tras_z = 0.0f;
//escalar
static float escala = 1.0f;
//tipos de camara
int currentProjection = 2; // 1=Perspective, 2=Ortho, 3=Frustum

// luz
const GLfloat light_ambient[]  = {0.50f, 0.50f, 0.50f, 1.0f};
const GLfloat light_diffuse[]  = {0.60f, 0.60f, 0.60f, 1.0f};
const GLfloat light_specular[] = {0.50f, 0.50f, 0.50f, 1.0f};
const GLfloat light_position[] = {-3.0f, 3.0f, 5.0f, 1.0f};

// materiales
const GLfloat mat_ambient[]   = {1.0f, 1.0f, 1.0f, 1.0f};
const GLfloat mat_diffuse[]   = {1.0f, 1.0f, 1.0f, 1.0f};
const GLfloat mat_specular[]  = {0.15f, 0.15f, 0.15f, 1.0f};
const GLfloat mat_shininess[] = {15.0f};

// la boca
const GLfloat mat_specular_boca[]  = {0.45f, 0.45f, 0.45f, 1.0f};
const GLfloat mat_shininess_boca[] = {40.0f};

// prototipos de funciones
void crear_punto(int idx, int id, char *nombre, float x, float y);
int contar_puntos(const char *txt_puntos);
Punto* leer_puntos(const char *txt_puntos);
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

void display(void);
void init(void);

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

// obtener region (se hizo manual en paint)
// se tomo como referencia el lugar de pixeles en donde se encontraba dicha region facial y si un punto cae
// en esa region se le asigna su nombre de dicha region
char* obtener_region(int id, float x, float y){
    float ojo_izq_x1 = 136.0f/368.0f, ojo_izq_x2 = 179.0f/368.0f, ojo_izq_y1 = 154.0f/421.0f, ojo_izq_y2 = 172.0f/421.0f;
    float nariz_x1 = 184.0f/368.0f, nariz_x2 = 218.0f/368.0f, nariz_y1 = 158.0f/421.0f, nariz_y2 = 221.0f/421.0f;
    float ojo_der_x1 = 221.0f/368.0f, ojo_der_x2 = 263.0f/368.0f, ojo_der_y1 = 150.0f/421.0f, ojo_der_y2 = 167.0f/421.0f;
    int ceja_izq_ids[11] = {55, 86, 120, 123, 180, 162, 311, 221, 325, 76, 77};
    int ceja_der_ids[8] = {25, 288, 63, 89, 96, 103, 111, 48};
    int pupila_der[6] = {396, 46, 1, 397, 8, 379};
    int pupila_izq[8] = {368, 53, 372, 0, 382, 110, 376, 154};
    int boca_ids[46] = {59, 100, 102, 130, 164, 168, 174, 177, 179, 195,209, 212, 213, 214, 216, 217, 219, 232, 234, 238,
    243, 244, 249, 259, 264, 265, 271, 284, 289, 294,301, 307, 308, 313, 314, 318, 328, 329, 337, 342,344, 347, 357, 380, 386, 390};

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

    // contamos cuantas lineas=puntos tiene el txt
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

// sirve para generar las 4 caras, se modifican los 4 grafos iguales por las diferentes expresiones
void modi_caras(int *ids){
    grafos_expresion[0] = leer_puntos("puntos_micara.txt");
    grafos_expresion[1] = leer_puntos("puntos_micara.txt");
    grafos_expresion[2] = leer_puntos("puntos_micara.txt");
    grafos_expresion[3] = leer_puntos("puntos_micara.txt");

    feliz(grafos_expresion[1], ids);
    enojado(grafos_expresion[2], ids);
    triste(grafos_expresion[3], ids);
}

// cara feliz: comisuras de la boca hacia arriba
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

// cara enojada: cejas hacia abajo y boca un poco movida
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

// cara triste: comisuras hacia abajo y cejas hacia arriba
void triste(Punto *grafo, int *ids){
    mover_punto(grafo, ids[0],  0.015f, -0.05f);
    mover_punto(grafo, ids[1], -0.015f, -0.05f);
    mover_punto(grafo, ids[4],  0.015f, 0.05f);
    mover_punto(grafo, ids[5], -0.015f, 0.05f);
    mover_punto(grafo, ids[8], 0.0f, -0.015f);
    mover_punto(grafo, ids[11], 0.0f, -0.015f);
}

// funcion para alterar con el teclado los estados de la cara
void keyboard01(unsigned char key, int x, int y){
    if(key == '1'){
        estado_actual = 0;
        grafo = grafos_expresion[0];
    }
    else if(key == '2'){
        estado_actual = 1;
        grafo = grafos_expresion[1];
    }
    else if(key == '3'){
        estado_actual = 2;
        grafo = grafos_expresion[2];
    }
    else if(key == '4'){
        estado_actual = 3;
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
    else if(key == '0'){
        escala = 1.0f;
    }
    else if(key == 'x'){
        tras_x += 0.1f;  // X positivo
    }
    else if(key == 'X'){
        tras_x -= 0.1f;  // X negativo
    }
    else if(key == 'y'){
        tras_y += 0.1f;  // Y positivo
    }
    else if(key == 'Y'){
        tras_y -= 0.1f;  // Y negativo
    }
    else if(key == 'z'){
        tras_z += 0.1f;  // Z positivo
    }
    else if(key == 'Z'){
        tras_z -= 0.1f;  // Z negativo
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

    glutPostRedisplay();
}

// TEXTURAS

// crea una textura de un color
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

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEX_WIDTH, TEX_HEIGHT, 0,GL_RGB, GL_UNSIGNED_BYTE, imagen);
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

    for(int i = 0; i < *total_triangulos; i++){
        fscanf(archivo, "%d %d %d",&(*triangulos)[i * 3], &(*triangulos)[i * 3 + 1], &(*triangulos)[i * 3 + 2]);
    }

    fclose(archivo);
}


// rellenar la cara o las regiones
void rellenar_triangulos(GLuint textura, int *borde, int cantidad_borde){
    static int *triangulos = NULL;
    static int total_triangulos = 0;
    static float *normales = NULL;

    // cargar los triangulos una sola vez
    if(triangulos == NULL){
        leer_triangulos(&triangulos, &total_triangulos);
        normales = (float*)malloc(total_puntos * 3 * sizeof(float));
    }
    // calcular las normales de la cara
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

            nx /= longitud;
            ny /= longitud;
            nz /= longitud;

            for(int k = 0; k < 3; k++){
                int p = triangulos[i * 3 + k];

                normales[p * 3] += nx;
                normales[p * 3 + 1] += ny;
                normales[p * 3 + 2] += nz;
            }
        }

        // normalizar
        for(int i = 0; i < total_puntos; i++){

            float nx = normales[i * 3];
            float ny = normales[i * 3 + 1];
            float nz = normales[i * 3 + 2];

            float longitud = sqrtf(nx * nx + ny * ny + nz * nz);

            normales[i * 3] /= longitud;
            normales[i * 3 + 1] /= longitud;
            normales[i * 3 + 2] /= longitud;
        }

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textura);
        glColor3f(1, 1, 1);

        aplicar_material(0);
    }

    // evitar que las superficies se encimen
    glEnable(GL_POLYGON_OFFSET_FILL);

    if(borde == NULL)
        glPolygonOffset(5, 5);
    else if(textura == textura_ojos_negro)
        glPolygonOffset(1, 1);
    else
        glPolygonOffset(3, 3);

    // dibujar toda la cara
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

        if(area >= 0){
            orientacion = 1;
        }
        else{
            orientacion = -1;
        }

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
            glOrtho(-1.0f / ancho, 1.0f / ancho, -1.0, 1.0, 1.0, 20.0);        }
        else{
            float alto = width / (aspecto * height);
            glOrtho(-1.0, 1.0, -1.0f / alto, 1.0f / alto, 1.0, 20.0);        }
    }
    else if(currentProjection == 3){
        glFrustum(-0.4 * aspect, 0.4 * aspect, -0.4, 0.4, 1.5, 20.0f);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // posicion de la camara
    gluLookAt( 0.0f, 0.0f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
}

// convex hull para la envoltutra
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

        if(nombre == NULL || strcmp(grafo[indice_punto].nombre, nombre) == 0){

            indices_puntos[cantidad_puntos++] = indice_punto;
        }
    }

    if(cantidad_puntos >= 3){
        int punto_inicio = indices_puntos[0];  // se busca en el punto mas a la izquierda

        for(int posicion = 1; posicion < cantidad_puntos; posicion++){

            if(grafo[indices_puntos[posicion]].x < grafo[punto_inicio].x){

                punto_inicio = indices_puntos[posicion];
            }
        }

        int punto_actual = punto_inicio;

        do{
            puntos_borde[cantidad_borde++] = punto_actual;
            int punto_siguiente = indices_puntos[0];

            if(punto_siguiente == punto_actual){  // buscamos el siguiente

                punto_siguiente = indices_puntos[1];
            }

            for(int posicion = 0; posicion < cantidad_puntos; posicion++){

                int punto_candidato = indices_puntos[posicion];

                if(punto_candidato == punto_actual){
                    continue;
                }
                /*Si el resultado es positivo, C esta a la izquierda
                si es negativo, esta a la derecha y si es cero, los tres puntos estan en la misma linea.*/

                float producto_cruzado = // orientacion
                    (grafo[punto_siguiente].x - grafo[punto_actual].x) * (grafo[punto_candidato].y - grafo[punto_actual].y) -
                    (grafo[punto_siguiente].y - grafo[punto_actual].y) * (grafo[punto_candidato].x - grafo[punto_actual].x);

                // si el candidato queda a la derecha es mejor candidato
                if(producto_cruzado < 0){

                    punto_siguiente = punto_candidato;
                }
            }

            punto_actual = punto_siguiente;

        } while(punto_actual != punto_inicio && cantidad_borde < cantidad_puntos);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, textura);
        glColor3f(1.0f, 1.0f, 1.0f);

        aplicar_material(nombre != NULL && strcmp(nombre, "Boca") == 0);

        rellenar_triangulos(textura, puntos_borde, cantidad_borde);
        glDisable(GL_TEXTURE_2D);
    }

    free(indices_puntos);
    free(puntos_borde);
}

// funcion para dibujar en la ventana
void display(void){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    setCamara();

    //glTranslatef(0.0f, 0.0f, -3.0f);
    glRotatef(rot_x, 1.0f, 0.0f, 0.0f);
    glRotatef(rot_y, 0.0f, 1.0f, 0.0f);
    glRotatef(rot_z, 0.0f, 0.0f, 1.0f);

    glScalef(escala, escala, escala);
    glTranslatef(tras_x, tras_y, tras_z);

    // posicion de la luz
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    // texturas con iluminacion
    glEnable(GL_LIGHTING);

    rellenar_region(NULL, textura_piel);
    rellenar_region("Boca", textura_boca);
    rellenar_region("CejaIzq", textura_ceja);
    rellenar_region("CejaDer", textura_ceja);
    rellenar_region("OjoDer", textura_ojos_blanco);
    rellenar_region("OjoIzq", textura_ojos_blanco);
    rellenar_region("PupilaIzq", textura_ojos_negro);
    rellenar_region("PupilaDer", textura_ojos_negro);
    

    // aristas y puntos sin iluminacion
    glDisable(GL_LIGHTING);

    // aristas negras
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

    // puntos rojos
    glPointSize(2.0f);
    glColor3f(1.0f, 0.0f, 0.0f);

    glBegin(GL_POINTS);

    for(int i = 0; i < total_puntos; i++){
        glVertex3f(grafo[i].x, grafo[i].y, grafo[i].z);
    }

    glEnd();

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
    if(height == 0) height = 1;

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

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(368*1.5, 421*1.5);
    glutInitWindowPosition(300, 100);
    glutCreateWindow("GC_RostroFase1 Celina Hernandez");

    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);

    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    init();
    cargar_texturas();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard01);
    glutSpecialFunc(specialKeys);
    glutMainLoop();

    return 0;
}