// En Raylib se maneja un poco difernte la forma de usar la camara
// para hacer click se necestita la logica de algo llamado "Rayo", este esta relacionado con la camara, 
// distancia, a donde mira la camara y a donde dimos click (estas funciones fueron investigadas y comprendidas para el funcionamiento del juego debido a la necsidad de usarlas)
#ifndef RAYO_CLICK_H
#define RAYO_CLICK_H

#include "raylib.h"
#include<math.h>

Vector3 normalizar_rayo(Vector3 v);
Vector3 cruz_rayo(Vector3 a, Vector3 b);
Ray crear_rayo_mouse(Vector2 mouse, Camera3D camara);
bool punto_suelo(Vector2 mouse, Camera3D camara, Vector3 *punto);

// funciones para calcular el rayo

// normalizar vectores
Vector3 normalizar_rayo(Vector3 v) {

    float longitud = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    float x = v.x / longitud;
    float y = v.y / longitud;
    float z = v.z / longitud;

    // guarda las nuevas componentes en un Vector3
    Vector3 resultado = {x, y, z};
    return resultado;
}

// producto cruz
Vector3 cruz_rayo(Vector3 Va, Vector3 Vb) {

    // nuevas componentes del vector perpendicular
    float x = Va.y * Vb.z - Va.z * Vb.y;
    float y = Va.z * Vb.x - Va.x * Vb.z;
    float z = Va.x * Vb.y - Va.y * Vb.x;

    Vector3 resultado = {x, y, z};
    return resultado;
}

// crear rayo del mouse
Ray crear_rayo_mouse(Vector2 mouse, Camera3D camara){
    Vector3 direccion = normalizar_rayo((Vector3){ // hacia donde esta mirando la camara
        camara.target.x - camara.position.x,
        camara.target.y - camara.position.y,
        camara.target.z - camara.position.z
    });

    // plano x y |__ (direcciones derecha y arriba de la camara)
    Vector3 derecha = normalizar_rayo(cruz_rayo(direccion, camara.up)); 
    Vector3 arriba = cruz_rayo(derecha, direccion);

    float aspecto = (float)GetScreenWidth() / GetScreenHeight();
    float escala = tanf(camara.fovy * DEG2RAD / 2);

    float x = (2 * mouse.x / GetScreenWidth() - 1) * aspecto * escala;
    float y = (1 - 2 * mouse.y / GetScreenHeight()) * escala;

    Ray rayo;
    rayo.position = camara.position;
    rayo.direction = normalizar_rayo((Vector3){
        direccion.x + derecha.x * x + arriba.x * y,
        direccion.y + derecha.y * x + arriba.y * y,
        direccion.z + derecha.z * x + arriba.z * y
    });

    return rayo;
}

// obtener punto del suelo donde se hizo click
bool punto_suelo(Vector2 mouse, Camera3D camara, Vector3 *punto){
    Ray rayo = crear_rayo_mouse(mouse, camara);
    float distancia = -rayo.position.y / rayo.direction.y;

    if (distancia <= 0) return false;

    *punto = (Vector3){
        rayo.position.x + rayo.direction.x * distancia,
        0,
        rayo.position.z + rayo.direction.z * distancia
    };

    return true;
}

#endif