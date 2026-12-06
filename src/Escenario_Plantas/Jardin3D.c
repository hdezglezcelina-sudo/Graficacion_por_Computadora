
#include "raylib.h"
#include <math.h>

int main(void){
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1000, 700, "Jardin 3D");
    ToggleFullscreen();

    Model modelo = LoadModel("jardin3d.glb");
    BoundingBox limites = GetModelBoundingBox(modelo);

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

    float escala = 10.0f / mayor;

    Vector3 posicion = {0, 0, 0};

    Camera3D camara = {0};
    camara.target = (Vector3){0, 0, 0};
    camara.up = (Vector3){0, 1, 0};
    camara.fovy = 45;
    camara.projection = CAMERA_PERSPECTIVE;

    float angulo = 25;
    float inclinacion = 20;

    SetTargetFPS(60);
    while (!WindowShouldClose()){
        float dt = GetFrameTime();

        angulo += 25 * dt;

        camara.position = (Vector3){
            0.7f * cosf(inclinacion * DEG2RAD) * sinf(angulo * DEG2RAD),
            0.7f * sinf(inclinacion * DEG2RAD),
            0.7f * cosf(inclinacion * DEG2RAD) * cosf(angulo * DEG2RAD)
        };

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camara);
        DrawModel(modelo, posicion, escala, WHITE);
        EndMode3D();

        EndDrawing();
    }

    UnloadModel(modelo);
    CloseWindow();
    return 0;
}
