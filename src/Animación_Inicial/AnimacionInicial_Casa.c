#include <SOIL/SOIL.h>
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "Variables.h"

// prototipos
static void Dib_Rectangulo(float x, float y, float ancho, float alto);
static float porcentaje_escena(float inicio, float fin);
static float calcular_transparencia(float inicio, float fin, int desaparece);
static int en_tiempo(float inicio, float fin);
static void compilar_combate(void);
static void lanzar_combate(void);

//  AUDIO
// inicia y configura el audio
static void iniciar_audio(void){
    if (ma_engine_init(NULL, &motor) != MA_SUCCESS){
        return;
    }
    if (ma_sound_init_from_file(&motor, "music.wav", MA_SOUND_FLAG_STREAM, NULL, NULL, &musica) != MA_SUCCESS){
        return;
    }

    audio_ok = 1;
    ma_sound_start(&musica);
}

// reproduce sonido cuando ocurre accion
static void sonido(const char *archivo){
    if (audio_ok){
        ma_engine_play_sound(&motor, archivo, NULL);
    }
}

// pasar a otro .c 
static void compilar_combate(void){
#ifdef _WIN32
    system("cd /d \"..\\Escenario_Plantas\" && gcc Jardin3D.c -o Jardin3D.exe -I\"C:/raylib/raylib/src\" -L\"C:/raylib/raylib/build/raylib\" -lraylib -lopengl32 -lgdi32 -lwinmm");
#else
    system("cd ../Escenario_Plantas && gcc Jardin3D.c -o Jardin3D -lraylib -lGL -lm -ldl -lpthread -lX11");
#endif
}

static void lanzar_combate(void){
    if (audio_ok){
        ma_sound_uninit(&musica);
        ma_engine_uninit(&motor);
    }

#ifdef _WIN32
    system("cd /d \"..\\Escenario_Plantas\" && Jardin3D.exe");
#else
    system("cd ../Escenario_Plantas && ./Jardin3D");
#endif

    exit(0);
}

// MUÑECOS

// agrega un punto a la lista del dibujo
static void agregar_punto_Dibujo(InfoDibujos *dibujo, int x, int y, int id_color){
    Punto punto;

    punto.x = x;
    punto.y = y;
    punto.id_color = id_color;

    dibujo->lista_puntos[dibujo->cantidad_puntos] = punto;
    dibujo->cantidad_puntos++;

    if (x < dibujo->coord_min_x){
        dibujo->coord_min_x = x;
    }
    if (x > dibujo->coord_max_x){
        dibujo->coord_max_x = x;
    }
    if (y < dibujo->coord_min_y){
        dibujo->coord_min_y = y;
    }
    if (y > dibujo->coord_max_y){
        dibujo->coord_max_y = y;
    }
}

// copia los puntos de un muñeco importado a InfoDibujos
static void copiar_puntos_dibujo(InfoDibujos *dibujo, const void *arr, size_t tam_punto, int cantidad, const GLubyte (*lista_colores)[3]){
    int indice;
    Punto punto;

    dibujo->lista_puntos = malloc(sizeof(Punto) * (cantidad + 1));
    dibujo->lista_colores = lista_colores;
    dibujo->cantidad_puntos = 0;

    dibujo->coord_min_x = 1000000;
    dibujo->coord_min_y = 1000000;
    dibujo->coord_max_x = -1;
    dibujo->coord_max_y = -1;

    if (dibujo->lista_puntos == NULL){
        return;
    }

    for (indice = 0; indice < cantidad; indice++){
        punto = *(const Punto *)((const char *)arr + (indice * tam_punto));
        agregar_punto_Dibujo(dibujo, punto.x, punto.y, punto.id_color);
    }
}


// CASA (ESCENA)
// Carga los puntos de la casa desde archivo
static int cargar_casa(void){
    FILE *archivo = fopen("Puntos_CasaAnimacion_Pixel.txt", "r");
    char linea[150];
    Punto punto;

    if (!archivo){
        return 0;
    } 

    while (fgets(linea, sizeof(linea), archivo) && total_casa < 40000){
        if (sscanf(linea, "%d %d %d", &punto.x, &punto.y, &punto.id_color) == 3) casa[total_casa++] = punto;
    }
    fclose(archivo);
    return 1;
}

// dibuja la casa utilizando sus puntos y colores
static void dibujar_casa(void){
    int indice;

    glBegin(GL_QUADS);
    for (indice = 0; indice < total_casa; indice++){
        glColor3ubv(colores_casa[casa[indice].id_color]);
        Dib_Rectangulo((float)casa[indice].x, (float)casa[indice].y, 1.0f, 1.0f);
    }
    glEnd();
}


// simular resplandor alrededor del sol o la luna
static void dibujar_resplandor(float x, float y, float rojo, float verde, float azul){
    int indice;
    float radio;
    GLUquadric *disco = gluNewQuadric();

    for (indice = 8; indice >= 1; indice--){
        radio = (0.09f + indice * 0.018f) * 128.0f;

        glColor4f(rojo, verde, azul, 0.035f);
        glPushMatrix();
        glTranslatef(x, y, 0.0f);
        gluDisk(disco, 0.0, radio, 60, 1);
        glPopMatrix();
    }

    gluDeleteQuadric(disco);
}

// dibuja un rectangulo y coloca la imagen como textura sobre él (sirve para sol, luna, logo, vs.png y patio.png)
static void dibujar_imagen(GLuint textura, float x, float y, float ancho, float alto, float alpha){
    float izquierda = x - ancho / 2;
    float derecha = x + ancho / 2;
    float abajo = y - alto / 2;
    float arriba = y + alto / 2;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura);
    glColor4f(1, 1, 1, alpha);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0);
    glVertex2f(izquierda, arriba);
    glTexCoord2f(1, 0);
    glVertex2f(derecha, arriba);
    glTexCoord2f(1, 1);
    glVertex2f(derecha, abajo);
    glTexCoord2f(0, 1);
    glVertex2f(izquierda, abajo);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

// Tapa toda la pantalla con un color (sirve para noche y truenos)
static void cubrir(float rojo, float verde, float azul, float alfa){
    glColor4f(rojo, verde, azul, alfa);
    glBegin(GL_QUADS);
    Dib_Rectangulo(0, 0, ESCENA_COLUM, ESCENA_FILAS);
    glEnd();
}

// dibuja cuadritos rojos que simulan sangre
static void dibujar_sangre(void){
    int indice;

    glBegin(GL_QUADS);
    for (indice = 0; indice < GOTAS_SANGRE; indice++){
        glColor3ub(180, 0, 0);
        Dib_Rectangulo(sangre_x[indice], sangre_y[indice], 1.0f, 1.0f);
    }
    glEnd();
}

// dibuja la lluvia
static void dibujar_lluvia(void){
    int indice;

    glColor4f(0.7f, 0.8f, 1.0f, 0.55f);
    glBegin(GL_LINES);
    for (indice = 0; indice < GOTAS; indice++){
        glVertex2f(gota_x[indice], gota_y[indice]);
        glVertex2f(gota_x[indice] - 0.8f, gota_y[indice] + 3.5f);
    }
    glEnd();
}

// mueve las gotas de lluvia y actualiza sus coordenadas para la animación de lluvia
static void mover_lluvia(float delta){
    int indice;

    for (indice = 0; indice < GOTAS; indice++){
        gota_y[indice] += gota_v[indice] * delta;
        gota_x[indice] -= 25.0f * delta;

        if (gota_y[indice] > ESCENA_FILAS){
            gota_y[indice] = -4.0f;
            gota_x[indice] = (float)(rand() % (ESCENA_COLUM + 40)) - 5.0f;
        }
    }
}

// funcion para dibujar texto de dialogos
static void dibujar_dialogo(float x, float y, const char *texto){
    glDisable(GL_TEXTURE_2D);
    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0, 800, 0, 600);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
            glLoadIdentity();

            glColor3f(1, 1, 1);   // blanco, para que se vea sobre la noche
            glRasterPos2f(x, y);
            for (const char *c = texto; *c != '\0'; c++){
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
            }

        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

// transparencia, aparece poco a poco al inicio o desaparece
static float calcular_transparencia(float inicio, float fin, int desaparece){
    float alpha = (tiempo - inicio) / 0.3f;

    if (desaparece){
        float alpha_final = (fin - tiempo) / 0.3f;
        if (alpha_final < alpha) alpha = alpha_final;
    }

    if (alpha > 1.0f) alpha = 1.0f;
    if (alpha < 0.0f) alpha = 0.0f;

    return alpha;
}

static Pose caminar(float inicio, float fin, float x_inicial, float x_final, int desaparece){
    Pose pose ={0, x_inicial, 1.0f, 1.0f, 0, FASE_IDA};

    if (tiempo < inicio || (desaparece && tiempo >= fin)){
        return pose;
    }

    pose.visible = 1;
    // ida o vuelta
    if (x_final >= x_inicial){
        pose.direccion = 1.0f;
    }
    else{
        pose.direccion = -1.0f;
    }
    pose.x = x_inicial + (x_final - x_inicial) * porcentaje_escena(inicio, fin); // se mueve en x(izq der)
    // personaje todavia esta caminando?
    if (tiempo < fin){
        pose.caminando = 1;
    }
    else{
        pose.caminando = 0;
    }
    pose.alpha = calcular_transparencia(inicio, fin, desaparece);

    return pose;
}

// ida y vuelta de la granjera (traer plants, regar)
static Pose ida_y_vuelta(float inicio, float fin, float x_inicial, float x_destino){
    float t_llega = inicio + (fin - inicio) * 0.4f;
    float t_sale = inicio + (fin - inicio) * 0.6f;
    Pose pose ={0, x_inicial, 1.0f, 1.0f, 0, FASE_IDA};

    if (tiempo < inicio || tiempo >= fin) return pose;

    if (tiempo < t_sale){// ida
        pose = caminar(inicio, t_llega, x_inicial, x_destino, 0);
        pose.fase = (tiempo < t_llega) ? FASE_IDA : FASE_PARADA;
    } 
    else{// vuelta
        pose = caminar(t_sale, fin, x_destino, x_inicial, 0);
        pose.fase = FASE_VUELTA;
    }

    pose.alpha = calcular_transparencia(inicio, fin, 1);
    return pose;
}

// devuelve 1 si el tiempo actual esta entre inicio y fin
static int en_tiempo(float inicio, float fin){
    return (tiempo >= inicio && tiempo < fin);
}

// Devuelve que tanto avanzo una escena, tipo: 0.25 va 25% de esa escena
static float porcentaje_escena(float inicio, float fin){
    if (tiempo <= inicio){
        return 0.0f;
    }
    if (tiempo >= fin){
        return 1.0f;
    }
    return (tiempo - inicio) / (fin - inicio);
}


//  DIBUJO DE PERSONAJES Y OBJETOS

// Define los cuatro vertices de un rectangulo
static void Dib_Rectangulo(float x, float y, float ancho, float alto){
    glVertex2f(x, y);
    glVertex2f(x + ancho, y);
    glVertex2f(x + ancho, y + alto);
    glVertex2f(x, y + alto);
}

// dibuja un dibujo de puntos con altura, volteo, rotacion, transparencia y fraccion visible
static void dibujar_InfoDibujos(const InfoDibujos *dibujo, float x, float y, float alto, float invertir, float rot, float alpha, float visibilidad){

    float ancho_total = dibujo->coord_max_x - dibujo->coord_min_x + 1;
    float alto_total = dibujo->coord_max_y - dibujo->coord_min_y + 1;
    float escala = alto / alto_total;

    // calcula el centro horizontal de la imagen
    float suma_x = dibujo->coord_min_x + dibujo->coord_max_x + 1;
    float centro_x = suma_x / 2.0f;

    float altura_visible = visibilidad * alto_total; // para cuando van apareciendo del suelo
    float corte = dibujo->coord_min_y + altura_visible;
    GLubyte transparencia = (GLubyte)(alpha * 255.0f);
    int indice;

    glPushMatrix();
    glTranslatef(x, y + (1.0f - visibilidad) * alto, 0.0f);
    glRotatef(rot, 0.0f, 0.0f, 1.0f);
    glScalef(invertir * escala, escala, 1.0f);
    glTranslatef(-centro_x, -(float)(dibujo->coord_max_y + 1), 0.0f);

    glBegin(GL_QUADS);
    for (indice = 0; indice < dibujo->cantidad_puntos; indice++){
        const Punto *punto = &dibujo->lista_puntos[indice];
        if (punto->y >= corte) continue;

        glColor4ub( dibujo->lista_colores[punto->id_color][0], dibujo->lista_colores[punto->id_color][1], dibujo->lista_colores[punto->id_color][2],transparencia );
        Dib_Rectangulo((float)punto->x, (float)punto->y, 1.0f, 1.0f);
    }

    glEnd();
    glPopMatrix();
}

static void dibujar_granjera(Pose pose, int llorando){
    float rebote = 0.0f, rotacion = 0.0f;
    
    if (pose.visible == 0) {
        return;
    }
    if (pose.caminando){
        rebote = fabsf(sinf(tiempo * 14.0f)) * 0.9f;
        rotacion = 5.0f * sinf(tiempo * 14.0f);
    }

    float direccion = pose.direccion;
    if (llorando == 1) {
        direccion = 1.0f;
    }
    dibujar_InfoDibujos(&Dib_granjera, pose.x, PIES_Y - rebote, altura_granjera, direccion, rotacion, pose.alpha, 1.0f);
    
    // lagrimas de la granjera
    if (llorando){
        float escala = altura_granjera / (Dib_granjera.coord_max_y - Dib_granjera.coord_min_y + 1);
        float centro_x = (Dib_granjera.coord_min_x + Dib_granjera.coord_max_x + 1) / 2.0f;
        float ojos[2] ={22.0f, 27.0f};
        int ojo, gota;

        glBegin(GL_QUADS);
        for (ojo = 0; ojo < 2; ojo++){
            float ojo_x = pose.x + (ojos[ojo] - centro_x) * escala;
            float ojo_y = PIES_Y - (Dib_granjera.coord_max_y + 1 - 28.0f) * escala;

            for (gota = 0; gota < 3; gota++){
                float progreso = tiempo * 1.3f + gota / 3.0f + ojo * 0.2f;
                progreso = progreso - (int)progreso;

                glColor4f(0.45f, 0.75f, 1.0f, 1.0f);
                Dib_Rectangulo(ojo_x, ojo_y + 0.5f + progreso * 5.0f, 0.8f, 1.1f);
            }
        }
        glEnd();
    }
}

// Chorro de agua de la granjera hacia la planta
static void dibujar_riego(float x_granjera){
    float origen_x = x_granjera + 3.0f;  // pos horizontal donde sale el agua
    float origen_y = PIES_Y - altura_granjera * 0.62f;     // altura donde sale el agua
    float destino_x = PLANTA_X;   // pos horizontal de la planta
    float destino_y = PIES_Y - altura_planta * 0.72f;      // altura donde llega el agua
    int indice;

    // dibuja una linea que conecta la granjera con la planta
    glColor4f(0.35f, 0.72f, 1.0f, 0.85f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(origen_x, origen_y);
    glVertex2f(destino_x, destino_y);
    glEnd();

    glBegin(GL_QUADS);
    for (indice = 0; indice < 5; indice++){
        float progreso = (tiempo * 5.0f + indice * 0.20f);
        progreso = progreso - (int)progreso;

        glColor4f(0.40f, 0.78f, 1.0f, 0.95f);
        Dib_Rectangulo(origen_x + (destino_x - origen_x) * progreso, origen_y + (destino_y - origen_y) * progreso + sinf(progreso * PI) * 2.0f, 1.0f, 2.0f);
    }
    glEnd();
}

// dibuja la planta con un pequeño rebote cuando está caminando
static void dibujar_planta(float x, float y, float alpha, int caminando, float alto){
    float rebote = 0.0f;

    if (caminando){
        rebote = sinf(tiempo * 14.0f);
        if (rebote < 0.0f) rebote = -rebote;
        rebote = rebote * 1.2f;
    }
    dibujar_InfoDibujos(&Dib_planta, x, y - rebote, alto, 1.0f, 0.0f, alpha, 1.0f);
}

// planta parada afuera de la casa (ya sin movimiento, queda quieta)
static void dibujar_planta_exterior(void){
    dibujar_InfoDibujos(&Dib_planta, PLANTA_X, PIES_Y, altura_planta, 1.0f, 0.0f, 1.0f, 1.0f);
}

// plantas que la granjera carga al regresar de recogerlas
static void dibujar_plantas_cargadas(Pose pose){
    dibujar_planta(pose.x - 5.0f, PIES_Y - 1.0f, 1.0f, 1, altura_planta * 1.22f);
    dibujar_planta(pose.x + 5.0f, PIES_Y - 1.0f, 1.0f, 1, altura_planta * 0.68f);
}

// plantas nuevas que aparecen al final
static void dibujar_plantas_nuevas(void){
    dibujar_planta(110.0f, PIES_Y, 1.0f, 0, altura_planta * 1.22f);
    dibujar_planta(132.0f, PIES_Y, 1.0f, 0, altura_planta * 0.68f);
    dibujar_planta(178.0f, PIES_Y, 1.0f, 0, altura_planta * 1.30f);
    dibujar_planta(200.0f, PIES_Y, 1.0f, 0, altura_planta * 0.62f);
}

// planta muerta (acostada en el suelo)
static void dibujar_planta_muerta(void){
    float ancho = Dib_planta.coord_max_x - Dib_planta.coord_min_x + 1;
    float alto = Dib_planta.coord_max_y - Dib_planta.coord_min_y + 1;
    float escala = altura_planta / alto;
    ancho = ancho * escala;
    float y = PIES_Y - ancho * 0.5f;

    dibujar_InfoDibujos(&Dib_planta, MUERTA_X, y, altura_planta, 1.0f, -90.0f, 1.0f, 1.0f);
}

// La granjera sale a recoger plantas
static void dibujar_viaje(float inicio, float fin){
    Pose pose = ida_y_vuelta(inicio, fin, PUERTA_X, X_FUERA);

    dibujar_granjera(pose, 0);

    // al regresar viene cargando 2 plantas
    if (pose.visible && pose.fase == FASE_VUELTA){
        dibujar_plantas_cargadas(pose);
    } 
}

// aparece ejercito de plantas v zombies
static void dibujar_ejercitos(void) {
    int i, fila, col;
    float salida_zom = porcentaje_escena(ZOMBIES_EJ_INICIO, ZOMBIES_EJ_FIN);

    // zombies, los viejos siempre visibles, los nuevos aparecen tras ZOMBIES_EJ_INICIO
    for (i = 0; i < N_ZOMBIES_EJERCITO; i++) {
        if (ej_zom_nuevo[i] && tiempo < ZOMBIES_EJ_INICIO) continue;

        float giro = 2.0f * sinf(tiempo * 3.0f + i);
        float alpha = ej_zom_nuevo[i] ? salida_zom : 1.0f;
        dibujar_InfoDibujos(&Dib_zombie, ej_zom_x[i], ej_zom_y[i], altura_zombie, 1.0f, giro, 1.0f, alpha);
    }

    // plantas, avanzando desde X_ENTRADA
    for (fila = 0; fila < 5; fila++) {
        for (col = 0; col < 5; col++) {
            float x_final = ESCENA_COLUM * (0.14f + col * 0.055f) + (fila % 2) * 2.0f;
            float fin = PLANTAS_INICIO + (x_final - X_ENTRADA) / VEL_EJERCITO;
            Pose p = caminar(PLANTAS_INICIO, fin, X_ENTRADA, x_final, 0);

            if (p.visible) {
                float y = PIES_Y - 4.0f + fila * 2.0f + (p.caminando ? 0.0f : sinf(tiempo * 3.0f + fila * 5 + col));
                dibujar_planta(p.x, y, p.alpha, p.caminando, altura_planta * 0.8f);
            }
        }
    }
    dibujar_granjera(caminar(GRANJERA_EJ_INICIO, GRANJERA_EJ_FIN, X_ENTRADA, GRANJERA_EJ_X, 0), 0);
}

// escena img VS 
static void dibujar_escena_vs(void){
    float pies = ESCENA_FILAS * 0.70f;
    float entrada = calcular_transparencia(VS_INICIO, VS_INICIO, 0); // aparece desde el negro
    float alpha = 1.0f - porcentaje_escena(VS_DESV_INICIO, VS_DESV_FIN); // transparencia

    // Fondo, patio.png toda la escena
    dibujar_imagen(textura_patio, ESCENA_COLUM * 0.5f, ESCENA_FILAS * 0.5f, ESCENA_COLUM, ESCENA_FILAS, 1.0f);

    //  img planta (izquierda) y zombie (derecha) vs (centro)
    dibujar_InfoDibujos(&Dib_planta, ESCENA_COLUM * 0.22f, pies, altura_planta * 7.0f, 1.0f, 0.0f, alpha, 1.0f);
    dibujar_InfoDibujos(&Dib_zombie, ESCENA_COLUM * 0.78f, pies, altura_zombie * 5.0f, -1.0f, 0.0f, alpha, 1.0f);
    dibujar_imagen(textura_vs, ESCENA_COLUM * 0.5f, ESCENA_FILAS * 0.5f, VS_TAM, VS_TAM, alpha);

    cubrir(0.0f, 0.0f, 0.0f, 1.0f - entrada);
}

//  DIBUJO DE TODA LA ESCENA

static void display(void){
    const float *manos = manos1;
    float angulo = 0.3f * PI, oscuridad_cielo = 0.0f, oscuro = 0.0f, frac_mano = 0.0f;
    int n_manos = 0, zombies = 0, dialogo = 0, llora = 0;
    Pose pose;
    int indice;
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // intro, mano con logo
    if (tiempo < INTRO_FIN){
        float p = porcentaje_escena(INTRO_LOGO_INICIO, INTRO_LOGO_FIN);
        float alto_logo;

        alto_logo = LOGO_ALTO * (1.0f + (INTRO_LOGO_ZOOM - 1.0f) * (1.0f - p)); // tam del logo, grande a chico
        dibujar_InfoDibujos(&Dib_mano, ESCENA_COLUM * 0.5f, INTRO_MANO_Y, INTRO_MANO_ALTO, 1.0f, 0.0f, 1.0f, porcentaje_escena(INTRO_MANO_INICIO, INTRO_MANO_INICIO + INTRO_MANO_CRECE));

        if (tiempo >= INTRO_LOGO_INICIO){
            dibujar_imagen(textura_logo, ESCENA_COLUM * 0.5f, LOGO_Y, alto_logo * LOGO_ASPECTO, alto_logo, calcular_transparencia(INTRO_LOGO_INICIO, INTRO_LOGO_INICIO, 0));
        }

        if (tiempo >= INTRO_FIN - INTRO_NEGRO){
            cubrir(0.0f, 0.0f, 0.0f, porcentaje_escena(INTRO_FIN - INTRO_NEGRO, INTRO_FIN));
        }
        glutSwapBuffers();
        return;
    }

    // calcular el ciclo de dia y noche
    if (en_tiempo(CICLO_INICIO, CICLO_FIN)){
        angulo = 0.3f * PI + 5.2f * PI * porcentaje_escena(CICLO_INICIO, CICLO_FIN);
    }
    else if (tiempo >= CICLO_FIN){
        angulo = 1.5f * PI;
    }

    angulo = fmodf(angulo, 2.0f * PI);

    // calcula la oscuridad del cielo segun la posicion del sol o la luna
    if (tiempo >= CICLO_INICIO){
        oscuridad_cielo = (angulo < PI) ? 0.65f * (1.0f - sinf(angulo)) : 0.65f;
    }

    // oscurece completamente la pantalla durante el primer trueno
    if (en_tiempo(TRUENO1_INICIO, TRUENO1_FIN)){
        oscuro = 1.0f;
    }
    // muestra una mano que aparece progresivamente
    else if (en_tiempo(MANO1_INICIO, MANO1_FIN)){
        oscuro = 0.9f;
        n_manos = 1;
        manos = manos1;
        frac_mano = porcentaje_escena(MANO1_INICIO, MANO1_INICIO + TIEMPO_MANO_CRECE);
    }
    // muestra cinco manos que aparecen progresivamente
    else if (en_tiempo(MANOS5_INICIO, MANOS5_FIN)){
        oscuro = 0.9f;
        n_manos = 5;
        manos = manos2;
        frac_mano = porcentaje_escena(MANOS5_INICIO, MANOS5_INICIO + TIEMPO_MANO_CRECE);
    }
    // genera parpadeos de oscuridad antes del segundo trueno
    else if (en_tiempo(PARPADEO_INICIO, PARPADEO_FIN)){
        if (fmodf(tiempo - PARPADEO_INICIO, 0.3f) >= 0.15f) oscuro = 0.9f;
    }
    // oscurece completamente la pantalla durante el segundo trueno
    else if (en_tiempo(TRUENO2_INICIO, TRUENO2_FIN)){
        oscuro = 1.0f;
    }

    zombies = en_tiempo(PARPADEO_INICIO, TRUENO2_INICIO);
    // sonidos de las escenas
    if (!sono_intro && tiempo >= INTRO_MANO_INICIO){
        sono_intro = 1;
        sonido("zombies.wav");
    }

    if (!sono_trueno1 && tiempo >= TRUENO1_INICIO){
        sono_trueno1 = 1;
        if (audio_ok) ma_sound_set_volume(&musica, 0.10f);
        sonido("trueno.wav");
    }

    if (!sono_zombies1 && tiempo >= MANO1_INICIO){
        sono_zombies1 = 1;
        sonido("zombies.wav");
    }

    if (!sono_zombies2 && tiempo >= MANOS5_INICIO){
        sono_zombies2 = 1;
        sonido("zombies.wav");
    }

    if (!sono_trueno3 && tiempo >= PARPADEO_INICIO){
        sono_trueno3 = 1;
        sonido("trueno.wav");
    }

    if (!sono_trueno2 && tiempo >= TRUENO2_INICIO){
        sono_trueno2 = 1;
        sonido("trueno.wav");
    }

    if (en_tiempo(RELAMP_INICIO, RELAMP_FIN)){
        int numero = (int)((tiempo - RELAMP_INICIO) / RELAMP_PERIODO) + 1;

        if (numero > RELAMP_N) numero = RELAMP_N;

        if (numero > sono_relampagos){
            sono_relampagos = numero;
            sonido("trueno.wav");
        }
    }

    if (!sono_zombies3 && tiempo >= MANOS_EJ_INICIO){
        sono_zombies3 = 1;
        sonido("zombies.wav");
    }

    if (!sono_trueno4 && tiempo >= ZOMBIES_EJ_INICIO){
        sono_trueno4 = 1;
        sonido("trueno.wav");
    }

    // dibujar casa
    dibujar_casa();

    // anima a la planta mientras camina desde la puerta hasta su lugar afuera
    if (en_tiempo(SIEMBRA_INICIO, SIEMBRA_FIN)){
        pose = ida_y_vuelta(SIEMBRA_INICIO, SIEMBRA_FIN, PUERTA_X, PLANTA_X);

        if (pose.fase == FASE_IDA) dibujar_planta(pose.x + 5.0f * pose.direccion, PIES_Y - 3.0f, pose.alpha, pose.caminando, altura_planta);
        else dibujar_planta_exterior();
    }
    // deja la planta quieta en su lugar mientras pasa el tiempo
    else if (en_tiempo(SIEMBRA_FIN, REVISA_INICIO)){
        dibujar_planta_exterior();
    }
    // anima a la planta cuando regresa desde afuera hasta la puerta
    else if (en_tiempo(REVISA_INICIO, REVISA_FIN)){
        pose = ida_y_vuelta(REVISA_INICIO, REVISA_FIN, PUERTA_X, PLANTA_X);

        if (pose.fase == FASE_VUELTA){
            dibujar_planta(pose.x + 5.0f * pose.direccion, PIES_Y - 3.0f, pose.alpha, pose.caminando, altura_planta);
        }
        else dibujar_planta_exterior();
    }
    // hace que la planta vuelva a salir de la puerta y camine hacia afuera
    else if (en_tiempo(PLANTA_SALE_INICIO, TRUENO2_FIN)){
        pose = caminar(PLANTA_SALE_INICIO, PLANTA_SALE_FIN, PUERTA_X, PLANTA_X, 0);

        if (pose.visible){
            dibujar_planta(pose.x, PIES_Y, pose.alpha, pose.caminando, altura_planta);
        }
    }
    // muestra la planta muerta y la sangre cuando termina el segundo trueno
    else if (tiempo >= TRUENO2_FIN){
        dibujar_planta_muerta();
        dibujar_sangre();
    }
    // plantas nuevas
    if (tiempo >= LLANTO_INICIO && tiempo < BATALLA_INICIO){
        dibujar_plantas_nuevas();
    }

    // dibuja los tres zombies con un pequeño movimiento mientras aparecen en pantalla
    if (zombies){
        for (indice = 0; indice < 3; indice++){
            dibujar_InfoDibujos(&Dib_zombie, zom_x[indice], PIES_Y + (indice == 1), altura_zombie, (indice == 0) ? -1.0f : 1.0f, 2.0f * sinf(tiempo * 3.0f + indice), 1.0f, 1.0f);
        }
    }

    // granjera entrando a la casa
    if (en_tiempo(ENTRA_INICIO, ENTRA_FIN)){
        dibujar_granjera(caminar(ENTRA_INICIO, ENTRA_FIN, X_ENTRADA, PUERTA_X, 1), 0);
    }

    // la granjera lleva la planta desde la puerta hasta el lugar donde la va a sembrar
    if (en_tiempo(SIEMBRA_INICIO, SIEMBRA_FIN)){
        dibujar_granjera(ida_y_vuelta(SIEMBRA_INICIO, SIEMBRA_FIN, PUERTA_X, PLANTA_X), 0);
    }

    // granjera recogiendo plantas
    if (en_tiempo(VIAJE1_INICIO, VIAJE1_FIN)) dibujar_viaje(VIAJE1_INICIO, VIAJE1_FIN);
    if (en_tiempo(VIAJE2_INICIO, VIAJE2_FIN)) dibujar_viaje(VIAJE2_INICIO, VIAJE2_FIN);

    // granjera regando la planta
    if (en_tiempo(CICLO_INICIO, CICLO_FIN)){
        float dentro_del_periodo = fmodf(tiempo - CICLO_INICIO, RIEGO_CADA);
        float inicio_riego = tiempo - dentro_del_periodo;

        if (dentro_del_periodo < RIEGO_DURACION){
            pose = ida_y_vuelta(inicio_riego, inicio_riego + RIEGO_DURACION, PUERTA_X, PLANTA_X - 8.0f);
            dibujar_granjera(pose, 0);

            if (pose.visible && pose.fase == FASE_PARADA) dibujar_riego(pose.x);
        }
    }

    // granjera va y recoge la planta despues del sonido del zombie
    if (en_tiempo(REVISA_INICIO, REVISA_FIN)){
        dibujar_granjera(ida_y_vuelta(REVISA_INICIO, REVISA_FIN, PUERTA_X, PLANTA_X), 0);
    }

    // granjera llorando junto a la planta muerta
    if (tiempo >= LLANTO_INICIO && tiempo < BATALLA_INICIO){
        pose = caminar(LLANTO_INICIO, LLANTO_LLEGA, PUERTA_X, PLANTA_X - 14.0f, 0);
        llora = (tiempo >= LLANTO_LLEGA);
        dialogo = (tiempo >= DIALOGO_INICIO);
        dibujar_granjera(pose, llora);
    }

    // ejercito de plantas y zombies
    if (tiempo >= BATALLA_INICIO){
        dibujar_ejercitos();
    }

    // oscurecer la escena antes de dibujar el sol o la luna
    cubrir(0.05f, 0.08f, 0.30f, oscuridad_cielo);

    // dibujar sol o luna y su resplandor
    float progreso = (angulo < PI) ? angulo / PI : (angulo - PI) / PI;
    float sol_x = (-1.1f + progreso * 2.2f + 1.0f) * 0.5f * ESCENA_COLUM;
    float sol_y = (1.0f - (0.20f + 0.60f * sinf(progreso * PI))) * 0.5f * ESCENA_FILAS;

    if (angulo < PI){
        dibujar_resplandor(sol_x, sol_y, 1.0f, 0.70f, 0.10f);
        dibujar_imagen(textura_sol, sol_x, sol_y, SOL_TAM, SOL_TAM, 1.0f);
    }
    else{
        dibujar_resplandor(sol_x, sol_y, 0.55f, 0.70f, 1.0f);
        dibujar_imagen(textura_luna, sol_x, sol_y, SOL_TAM, SOL_TAM, 1.0f);
    }

    // lluvia
    if (tiempo >= CICLO_FIN){
        dibujar_lluvia();
    }

    // pantalla negra
    cubrir(0.0f, 0.0f, 0.0f, oscuro);

    // primeras manos de zombie
    for (indice = 0; indice < n_manos; indice++){
        dibujar_InfoDibujos(&Dib_mano, manos[indice], PIES_Y + 1.0f, altura_mano, (indice % 2) ? -1.0f : 1.0f, 0.0f, 1.0f, frac_mano);
    }

    // dialogo
    if (dialogo){
        dibujar_dialogo(400.0f, 150.0f, "Me vengare por ti");
    }

    // relampagos
    if (en_tiempo(RELAMP_INICIO, BATALLA_INICIO)){
        if (fmodf(tiempo - RELAMP_INICIO, RELAMP_PERIODO) < 0.12f) cubrir(1.0f, 1.0f, 1.0f, 0.9f);
    }
    else if (en_tiempo(BATALLA_INICIO, RELAMP_FIN)){
        cubrir(1.0f, 1.0f, 1.0f, 1.0f - porcentaje_escena(BATALLA_INICIO, RELAMP_FIN));
    }

    // destello cuando aparece el ejercito
    if (en_tiempo(ZOMBIES_EJ_INICIO, ZOMBIES_EJ_INICIO + 0.12f)){
        cubrir(1.0f, 1.0f, 1.0f, 0.9f);
    }

    // pantalla negra antes del VS
    if (tiempo >= BATALLA_FIN - NEGRO_FADE){
        cubrir(0.0f, 0.0f, 0.0f, porcentaje_escena(BATALLA_FIN - NEGRO_FADE, BATALLA_FIN));
    }

    // aparicion de la casa al terminar la introduccion
    if (en_tiempo(INTRO_FIN, INTRO_FIN + 1.0f)){
        cubrir(0.0f, 0.0f, 0.0f, 1.0f - porcentaje_escena(INTRO_FIN, INTRO_FIN + 1.0f));
    }

    // escena VS
    if (tiempo >= VS_INICIO){
        glClear(GL_COLOR_BUFFER_BIT);
        glLoadIdentity();
        dibujar_escena_vs();
    }

    glutSwapBuffers();
}

// Cada 16 milisegundos avanza el tiempo, mueve la lluvia y redibuja
static void temporizador(int valor){
    float delta = 0.016f;
    tiempo = tiempo + delta;
    mover_lluvia(delta);

    // Al terminar el desvanecimiento (queda solo el patio) se lanza el combate
    if (!combate_lanzado && tiempo >= COMBATE_INICIO){
        combate_lanzado = 1;
        lanzar_combate();
    }

    glutPostRedisplay();
    glutTimerFunc(16, temporizador, 0);
}


static void reshape(int ancho, int alto){
    float aspecto = (float)ESCENA_COLUM / ESCENA_FILAS;
    int ancho_area, alto_area;

    if (ancho == 0) ancho = 1;
    if (alto == 0) alto = 1;

    ancho_ventana = ancho;

    glViewport(0, 0, ancho, alto);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if ((float)ancho / alto >= aspecto){
        ancho_area = (int)(alto * aspecto);
        alto_area = alto;
    } else{
        ancho_area = ancho;
        alto_area = (int)(ancho / aspecto);
    }
    glViewport((ancho - ancho_area) / 2, (alto - alto_area) / 2, ancho_area, alto_area);

    glOrtho(0, ESCENA_COLUM, ESCENA_FILAS, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// conf generales
static void Init(void){
    int indice;

    glClearColor(0, 0, 0, 1);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // carga las imagenes del sol, la luna, el VS, el patio y el logo de la intro
    textura_sol = SOIL_load_OGL_texture("sol_transparente.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
    textura_luna = SOIL_load_OGL_texture("luna_transparente.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
    textura_vs = SOIL_load_OGL_texture("vs.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
    textura_patio = SOIL_load_OGL_texture("patio.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);
    textura_logo = SOIL_load_OGL_texture("logo_pvz.png", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y | SOIL_FLAG_MIPMAPS);

    // Posiciones iniciales de las gotas de lluvia
    for (indice = 0; indice < GOTAS; indice++){
        gota_x[indice] = (float)(rand() % ESCENA_COLUM);
        gota_y[indice] = (float)(rand() % ESCENA_FILAS);
        gota_v[indice] = 140.0f + rand() % 80;
    }

    // Posiciones de la sangre
    for (indice = 0; indice < GOTAS_SANGRE; indice++){
        sangre_x[indice] = MUERTA_X - 10 + rand() % 20;
        sangre_y[indice] = PIES_Y - 8 + rand() % 10;
    }
}



int main(int argc, char **argv){
    if (!cargar_puntoDib_granjera() || !cargar_puntoDib_zombie() || !cargar_puntoDib_mano() || !cargar_casa()) return 1;

    cargar_puntoDib_planta();

    copiar_puntos_dibujo(&Dib_granjera, puntoDib_granjera, sizeof(puntoDib_granjera[0]), total_puntoDib_granjera, coloreDib_granjera);
    copiar_puntos_dibujo(&Dib_zombie, puntoDib_zombie, sizeof(puntoDib_zombie[0]), total_puntoDib_zombie, coloreDib_zombie);
    copiar_puntos_dibujo(&Dib_mano, puntoDib_mano, sizeof(puntoDib_mano[0]), total_puntoDib_mano, coloreDib_mano);
    copiar_puntos_dibujo(&Dib_planta, puntoDib_planta, sizeof(puntoDib_planta[0]), total_puntoDib_planta, coloreDib_planta);

    compilar_combate();   // compila la otra escena al inicio para que no se congele al final

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1600, 894);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Animacion - Casa Pixel Art");
    glutFullScreen();
    
    Init();
    iniciar_audio();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutTimerFunc(16, temporizador, 0);
    glutMainLoop();

    return 0;
}