#include "raylib.h"
#include <math.h>

#define TOTAL 10

/* Normaliza el modelo para que quepa en un cubo de 2 unidades centrado en el origen */
static void normalizar(Model modelo, float *escala, Vector3 *posicion)
{
    BoundingBox limites = GetModelBoundingBox(modelo);

    Vector3 centro = {
        (limites.min.x + limites.max.x) / 2.0f,
        (limites.min.y + limites.max.y) / 2.0f,
        (limites.min.z + limites.max.z) / 2.0f
    };

    float ancho = limites.max.x - limites.min.x;
    float alto = limites.max.y - limites.min.y;
    float profundidad = limites.max.z - limites.min.z;
    float mayor = fmaxf(ancho, fmaxf(alto, profundidad));

    *escala = (mayor > 0.0f) ? 2.0f / mayor : 1.0f;
    *posicion = (Vector3){ -centro.x * (*escala), -centro.y * (*escala), -centro.z * (*escala) };
}

int main(void)
{
    const char *archivos[TOTAL] = {
        "carnivora_morada.glb",
        "hongo_hipno.glb",
        "batatamina_.glb",
        "lanzaG_azuul.glb",
        "mininocturnas.glb",
        "Lguizantes.glb",
        "Girasol.glb",
        "nuez.glb",
        "jalapeno.glb",
        "zombie.glb"          /* tecla 0 */
    };

    InitWindow(1000, 700, "Modelos 3D");

    int actual = 0;
    Model modelo = LoadModel(archivos[actual]);
    float escala;
    Vector3 posicion;
    normalizar(modelo, &escala, &posicion);

    Camera3D camara = {0};
    camara.target = (Vector3){0.0f, 0.0f, 0.0f};
    camara.up = (Vector3){0.0f, 1.0f, 0.0f};
    camara.fovy = 45.0f;
    camara.projection = CAMERA_PERSPECTIVE;

    float angulo = 45.0f;
    float distancia = 5.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsKeyDown(KEY_LEFT)) angulo -= 2.0f;
        if (IsKeyDown(KEY_RIGHT)) angulo += 2.0f;

        if (IsKeyDown(KEY_UP)) distancia -= 0.05f;
        if (IsKeyDown(KEY_DOWN)) distancia += 0.05f;

        if (distancia < 2.0f) distancia = 2.0f;
        if (distancia > 15.0f) distancia = 15.0f;

        /* teclas 1..9 -> modelos 0..8, tecla 0 -> zombie (modelo 9) */
        int nuevo = -1;
        for (int i = 0; i < 9; i++)
            if (IsKeyPressed(KEY_ONE + i)) nuevo = i;
        if (IsKeyPressed(KEY_ZERO)) nuevo = 9;

        if (nuevo >= 0)
        {
            actual = nuevo;
            UnloadModel(modelo);
            modelo = LoadModel(archivos[actual]);
            normalizar(modelo, &escala, &posicion);
        }

        camara.position.x = sinf(angulo * DEG2RAD) * distancia;
        camara.position.y = 2.0f;
        camara.position.z = cosf(angulo * DEG2RAD) * distancia;

        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode3D(camara);
        DrawModel(modelo, posicion, escala, WHITE);
        EndMode3D();

        DrawText(TextFormat("%d / %d", actual + 1, TOTAL), 20, 20, 30, WHITE);
        DrawText(archivos[actual], 20, 60, 20, WHITE);
        DrawText("1-9 y 0: cambiar modelo | Flechas: girar / acercar", 20, 660, 18, GRAY);

        EndDrawing();
    }

    UnloadModel(modelo);
    CloseWindow();

    return 0;
}