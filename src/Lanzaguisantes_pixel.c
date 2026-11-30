// Programa que dibuja un lanzaguisantes en forma de pixel art
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>

#define COLUMNAS 64
#define FILAS 78
#define MAX_PUNTOS 4992
#define TOTAL_COLORES 17

// arreglo de colores del lanzaguisantes
const GLubyte colores[TOTAL_COLORES][3] = {
    {0, 0, 0},
    {208, 157, 219},
    {7, 41, 4},
    {50, 104, 21},
    {104, 185, 57},
    {49, 132, 82},
    {12, 52, 6},
    {19, 78, 12},
    {22, 39, 20},
    {50, 127, 11},
    {159, 109, 168},
    {198, 162, 205},
    {129, 80, 139},
    {111, 184, 72},
    {247, 252, 244},
    {29, 28, 29},
    {95, 80, 98}
};

// struct para guardar el punto (pixel)
typedef struct {
    int x, y;
    int id_color;
} Punto;

Punto puntos[MAX_PUNTOS];
int total_puntos = 0;

// Prototipos de funciones
int cargar_puntos(void);
void dibujar_punto(Punto *p);
void display(void);
void reshape(int width, int height);
void Init(void);


//funcion para cargar los datos del txt
int cargar_puntos(void) {
    FILE *archivo = fopen("Puntos_Lanzaguisantes.txt", "r");
    if (archivo == NULL) {
        printf("No se pudo abrir el archivo\n");
        return 0;
    }

    total_puntos = 0;
    int x, y, color;
    while (fscanf(archivo, "%d %d %d", &x, &y, &color) == 3) {

        Punto p;
        p.x = x - 1;
        p.y = y - 1;
        p.id_color = color;

        puntos[total_puntos] = p;
        total_puntos++;

        if (total_puntos >= MAX_PUNTOS) {
            break;
        }
    }

    fclose(archivo);
    printf("Puntos del lanzaguisantes cargados: %d\n", total_puntos);
    return 1;
}

//funcion para dibujar el punto en forma de cuadro (pixel)
void dibujar_punto(Punto *p) {
    // El espacio de OpenGL va de -1 a 1, por eso se divide entre las columnas y filas
    float ancho = 2.0f / COLUMNAS;
    float alto = 2.0f / FILAS;

    //normalizacion de coordenadas
    float x = (p->x + 0.5f) / COLUMNAS;
    float y = 1.0f - (p->y + 0.5f) / FILAS;

    // coordendas normalizadas a sistema OpenGl (-1 , 1)
    float centro_x = -1.0f + x * 2.0f;
    float centro_y = -1.0f + y * 2.0f;

    // hacer los 4 puntos para el cuadro del pixel
    float izquierda = centro_x - ancho / 2.0f;
    float derecha = centro_x + ancho / 2.0f;
    float abajo = centro_y - alto / 2.0f;
    float arriba = centro_y + alto / 2.0f;

    glColor3ub(colores[p->id_color][0], colores[p->id_color][1], colores[p->id_color][2]);

    //dibujar el pixel
    glBegin(GL_QUADS);
        glVertex2f(izquierda, abajo);
        glVertex2f(derecha, abajo);
        glVertex2f(derecha, arriba);
        glVertex2f(izquierda, arriba);
    glEnd();
}

// funcion de display 
void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    for (int i = 0; i < total_puntos; i++) {
        dibujar_punto(&puntos[i]);
    }

    glutSwapBuffers();
}

// funcion por si cambia de tam la pantalla 
void reshape(int width, int height) {
    if (width == 0) width = 1;
    if (height == 0) height = 1;

    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = (float)width / (float)height;

    if (width >= height) {
        glOrtho(-aspect, aspect, -1.0, 1.0, -1.0, 1.0);
    } else {
        glOrtho(-1.0, 1.0, -1.0 / aspect, 1.0 / aspect, -1.0, 1.0);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Init(void) {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
}

int main(int argc, char **argv) {
    if (!cargar_puntos()) {
        return 1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(640, 780);
    glutCreateWindow("Lanzaguisantes - Pixel Art");

    Init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}