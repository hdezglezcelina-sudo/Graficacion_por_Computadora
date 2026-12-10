
#ifndef GRANJERA_OG_H
#define GRANJERA_OG_H

#include <GL/glut.h>
#include <math.h>

// luz
static const GLfloat light_ambient[] = {0.50f, 0.50f, 0.50f, 1.0f};
static const GLfloat light_diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
static const GLfloat light_specular[] = {0.3f, 0.3f, 0.3f, 1.0f};
static const GLfloat light_position[] = {0.0f, 0.0f, 0.8f, 1.0f};
static const GLfloat light_direction[] = {0.0f, 0.0f, -1.0f};

// materiales
static const GLfloat mat_ambient[]   = {1.0f, 0.0f, 0.0f, 1.0f};
static const GLfloat mat_diffuse[]   = {1.0f, 0.0f, 0.0f, 1.0f};
static const GLfloat mat_specular[]  = {1.0f, 0.0f, 0.0f, 1.0f};
static const GLfloat mat_shininess[] = {50.0f};

// configura la iluminacion y los materiales de la granjera
static void inicializar_granjera_OG(void){
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);

    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);

    glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 45.0f);
    glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 5.0f);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
}

// dibuja un rectangulo para los pixeles y las lagrimas
static void Dib_Rectangulo_Granjera(float x, float y, float ancho, float alto){
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex2f(x, y);
    glVertex2f(x + ancho, y);
    glVertex2f(x + ancho, y + alto);
    glVertex2f(x, y + alto);
}

// dibuja la granjera con movimiento, volteo, rotacion, transparencia y lagrimas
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

    float alto_total = Dib_granjera.coord_max_y - Dib_granjera.coord_min_y + 1;
    float escala = altura_granjera / alto_total;
    float centro_x = (Dib_granjera.coord_min_x + Dib_granjera.coord_max_x + 1) / 2.0f;
    GLubyte transparencia = (GLubyte)(pose.alpha * 255.0f);
    int indice;

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT);

    // activar iluminacion
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, light_direction);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // materiales de la granjera
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);

    // permitir que los colores de cada pixel se utilicen como material
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glPushMatrix();
    glTranslatef(pose.x, PIES_Y - rebote, 0.0f);
    glRotatef(rotacion, 0.0f, 0.0f, 1.0f);
    glScalef(direccion * escala, escala, 1.0f);
    glTranslatef(-centro_x, -(float)(Dib_granjera.coord_max_y + 1), 0.0f);

    glBegin(GL_QUADS);
    for (indice = 0; indice < Dib_granjera.cantidad_puntos; indice++){
        const Punto *punto = &Dib_granjera.lista_puntos[indice];

        glColor4ub(
            Dib_granjera.lista_colores[punto->id_color][0],
            Dib_granjera.lista_colores[punto->id_color][1],
            Dib_granjera.lista_colores[punto->id_color][2],
            transparencia
        );

        Dib_Rectangulo_Granjera((float)punto->x, (float)punto->y, 1.0f, 1.0f);
    }
    glEnd();
    glPopMatrix();

    // lagrimas de la granjera
    if (llorando){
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
                Dib_Rectangulo_Granjera(ojo_x, ojo_y + 0.5f + progreso * 5.0f, 0.8f, 1.1f);
            }
        }
        glEnd();
    }

    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHTING);

    glPopAttrib();
}

#endif
