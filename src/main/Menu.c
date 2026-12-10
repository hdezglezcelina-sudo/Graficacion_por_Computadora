
#include <SOIL/SOIL.h>
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>

#define ANCHO_PANTALLA 2560.0f
#define ALTO_PANTALLA 1440.0f
#define POSICION_X_BOTONES 1510.0f
#define POSICION_Y_ANIMACION 410.0f
#define POSICION_Y_JUEGO 720.0f
#define ANCHO_BOTONES 760.0f
#define ALTO_BOTONES 250.0f

#define MAX_ESTADOS 100

enum Estado { MENU, CINEMATICA, JUEGO };
enum Opcion { ANIMACION, JARDIN, TOTAL_OPCIONES };

typedef struct {// struct de estados
    enum Estado elementos[MAX_ESTADOS];
    int cima;
} Pila;

// strcuts para el historial de transformaciones 
typedef struct {
    enum Estado anterior;
    enum Estado nuevo;
} Transformaciones;

typedef struct {
    Transformaciones elementos[MAX_ESTADOS];
    int cima;
} PilaTransformaciones;

Pila pila_estados;
PilaTransformaciones pila_transformaciones;

GLuint fondo, botones[TOTAL_OPCIONES], botones_sel[TOTAL_OPCIONES];
int opcion = ANIMACION; // guarda cual de las opciones esta seleccionada (animacion=0, jardin=1)
int ejecutando = 0;


// prototipos de funciones
void pila_iniciar(Pila *pila);
void pila_push(Pila *pila, enum Estado estado);
void pila_pop(Pila *pila, enum Estado *estado);
enum Estado pila_cima(Pila *pila);
void pila_Transformaciones_push(PilaTransformaciones *pila, enum Estado anterior, enum Estado nuevo);
void cambiar_estado(enum Estado nuevo);
void volver_estado(void);
void cambiar_escena(void);
GLuint cargar_img(const char *archivo);
void mostrar_imagen(GLuint textura, float x, float y, float ancho, float alto);
void display(void);
void reshape(int ancho, int alto);
void keyboard01(unsigned char tecla, int x, int y);
void specialKeys(int tecla, int x, int y);
void Init(void);



void pila_iniciar(Pila *pila){
    pila->cima = 0;
}

void pila_push(Pila *pila, enum Estado estado){
    if (pila->cima >= MAX_ESTADOS) return;

    pila->elementos[pila->cima] = estado;
    pila->cima++;
}

void pila_pop(Pila *pila, enum Estado *estado){
    if (pila->cima <= 0) return;

    pila->cima--;
    *estado = pila->elementos[pila->cima];
}

enum Estado pila_cima(Pila *pila){
    return pila->elementos[pila->cima - 1];
}

void pila_Transformaciones_push(PilaTransformaciones *pila, enum Estado anterior, enum Estado nuevo){
    if (pila->cima >= MAX_ESTADOS) return;

    pila->elementos[pila->cima].anterior = anterior;
    pila->elementos[pila->cima].nuevo = nuevo;
    pila->cima++;
}

// guarda en las pilas el registro de cambio de escena
void cambiar_estado(enum Estado nuevo){
    enum Estado anterior = pila_cima(&pila_estados);

    pila_push(&pila_estados, nuevo);
    pila_Transformaciones_push(&pila_transformaciones, anterior, nuevo);
}

// quita el estado actual de la pila y regresa al estado anterior
void volver_estado(void){ 
    enum Estado sale, anterior;

    if (pila_estados.cima <= 1){
        return;
    }

    pila_pop(&pila_estados, &sale);
    anterior = pila_cima(&pila_estados);
    pila_Transformaciones_push(&pila_transformaciones, sale, anterior);
}

// redirigie al .c que se va a compilar
void cambiar_escena(void){

    if (ejecutando) return;
    ejecutando = 1;

    if (opcion == ANIMACION){
        cambiar_estado(CINEMATICA);
        system("cd /d ..\\Animaci\xF3n_Inicial && gcc AnimacionInicial_Casa.c -o AnimacionInicial_Casa.exe -lSOIL -lfreeglut -lopengl32 -lglu32 -lgdi32 && AnimacionInicial_Casa.exe");
    }
    else{
        cambiar_estado(JUEGO);
        system("cd /d ..\\Escenario_Plantas && gcc Jardin3D.c -o Jardin3D.exe -I\"C:/raylib/raylib/src\" -L\"C:/raylib/raylib/build/raylib\" -lraylib -lopengl32 -lgdi32 -lwinmm && Jardin3D.exe");
    }

    volver_estado();
    ejecutando = 0;
    glutPostRedisplay();
}


// carga img como textura 
GLuint cargar_img(const char *archivo){
    GLuint textura = SOIL_load_OGL_texture(archivo, SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y | SOIL_FLAG_MIPMAPS);

    if (!textura){
        printf("No se pudo cargar_img: %s\n", archivo);
    }
    return textura;
}

// crea un rectangulo y le pone img de textura
void mostrar_imagen(GLuint textura, float x, float y, float ancho, float alto){
    glBindTexture(GL_TEXTURE_2D, textura);

    glBegin(GL_QUADS);
        glTexCoord2f(0, 1); glVertex2f(x, y);
        glTexCoord2f(1, 1); glVertex2f(x + ancho, y);
        glTexCoord2f(1, 0); glVertex2f(x + ancho, y + alto);
        glTexCoord2f(0, 0); glVertex2f(x, y + alto);
    glEnd();
}




void display(void){
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glEnable(GL_TEXTURE_2D);
    mostrar_imagen(fondo, 0, 0, ANCHO_PANTALLA, ALTO_PANTALLA);

    for (int i = 0; i < TOTAL_OPCIONES; i++){
        float y_boton;

        if (i == ANIMACION){
            y_boton = POSICION_Y_ANIMACION;
        }
        else{
            y_boton = POSICION_Y_JUEGO;
        }
            
        if (i == opcion){ // mostrar visualmente que un boton que esta seleccionado (dos img por op una amarilla y una no)
            mostrar_imagen(botones_sel[i], POSICION_X_BOTONES, y_boton, ANCHO_BOTONES, ALTO_BOTONES);
        }
        else{
            mostrar_imagen(botones[i], POSICION_X_BOTONES, y_boton, ANCHO_BOTONES, ALTO_BOTONES);
        }
    }


    glDisable(GL_TEXTURE_2D);

    glutSwapBuffers();
}

void reshape(int ancho, int alto){
    glViewport(0, 0, ancho, alto);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, ANCHO_PANTALLA, ALTO_PANTALLA, 0, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void keyboard01(unsigned char tecla, int x, int y){

    if (tecla == 13){
        cambiar_escena();
    }

    if (tecla == 27 && !ejecutando){
        exit(0);
    }
}

void specialKeys(int tecla, int x, int y){

    if (ejecutando){
        return;
    }
    if (tecla == GLUT_KEY_UP){
        opcion = (opcion + TOTAL_OPCIONES - 1) % TOTAL_OPCIONES;
    }
    if (tecla == GLUT_KEY_DOWN){
        opcion = (opcion + 1) % TOTAL_OPCIONES;
    }
    glutPostRedisplay();
}


void Init(void){
    glClearColor(0, 0, 0, 1);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    fondo = cargar_img("../../assets/fondo_menu.png");

    botones[ANIMACION] = cargar_img("../../assets/btn_anim.png");
    botones_sel[ANIMACION] = cargar_img("../../assets/btn_anim_sel.png");
    botones[JARDIN] = cargar_img("../../assets/btn_juego.png");
    botones_sel[JARDIN] = cargar_img("../../assets/btn_juego_sel.png");
}

int main(int argc, char **argv){

    pila_iniciar(&pila_estados);
    pila_transformaciones.cima = 0;
    pila_push(&pila_estados, MENU);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_MULTISAMPLE);
    glutInitWindowSize(1600, 900);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Plants vs Zombies - Menu");

    glutFullScreen();
    glutSetCursor(GLUT_CURSOR_LEFT_ARROW);

    Init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard01);
    glutSpecialFunc(specialKeys);

    glutMainLoop();
    return 0;
}
