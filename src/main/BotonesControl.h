// Esta libreria la planeaba crear primero para usar funciones generales de los botones de pausado, reinciar, pero...
// al ser muy diferentes las acciones en juego, animacion, solola deje como declaracion de strcuts y acciones sobre botones
#ifndef BOTONES_CONTROL_H
#define BOTONES_CONTROL_H

// boton se esta seleccionado
typedef enum {
    BOTON_CONTROL_SALIR,
    BOTON_CONTROL_REPRODUCIR_PAUSAR,
    BOTON_CONTROL_REINICIAR
} TipoBotonControl;

// que debe hacer cuando se presiona un boton
typedef enum {
    ACCION_NINGUNA,
    ACCION_REPRODUCIR,
    ACCION_PAUSAR,
    ACCION_REINICIAR,
    ACCION_SALIR
} AccionBotonControl;

typedef struct {
    float x;
    float y;
    float width;
    float height;
} RectanguloBotonControl;



//prototipos
static RectanguloBotonControl BotonesControl_posicion(int indice, int anchoPantalla);
static int BotonesControl_colision(float mouseX, float mouseY, RectanguloBotonControl boton);
static AccionBotonControl BotonesControl_detectar(float mouseX, float mouseY, int clic, int anchoPantalla, int *pausado, int permitirReinicio);


// obtener posicion de cada boton
static RectanguloBotonControl BotonesControl_posicion(int indice, int anchoPantalla){
    float x = anchoPantalla - 62 - indice * 60;

    return (RectanguloBotonControl){x, 12, 50, 50};
}

// comprobar si el mouse esta dentro del boton
static int BotonesControl_colision(float mouseX, float mouseY, RectanguloBotonControl boton){

    if (mouseX >= boton.x && mouseX <= boton.x + boton.width && mouseY >= boton.y && mouseY <= boton.y + boton.height){
        return 1;
    }

    return 0;
}

// detectar accion de los botones
static AccionBotonControl BotonesControl_detectar(float mouseX, float mouseY, int clic, int anchoPantalla, int *pausado, int permitirReinicio){
    if (!clic) return ACCION_NINGUNA;

    if (BotonesControl_colision(mouseX, mouseY, BotonesControl_posicion(BOTON_CONTROL_SALIR, anchoPantalla))){
        return ACCION_SALIR;
    }

    if (BotonesControl_colision(mouseX, mouseY, BotonesControl_posicion(BOTON_CONTROL_REPRODUCIR_PAUSAR, anchoPantalla))){
        if (*pausado == 0){
            *pausado = 1;
            return ACCION_PAUSAR;
        }
        else{
            *pausado = 0;
            return ACCION_REPRODUCIR;
        }
    }

    if (permitirReinicio && BotonesControl_colision(mouseX, mouseY, BotonesControl_posicion(BOTON_CONTROL_REINICIAR, anchoPantalla))){
        return ACCION_REINICIAR;
    }

    return ACCION_NINGUNA;
}

#endif