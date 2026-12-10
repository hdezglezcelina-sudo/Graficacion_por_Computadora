#ifndef GRANJERA_H
#define GRANJERA_H

#include "raylib.h"
#include <stdio.h>

#define COLUMNAS_GRANJERA 48
#define FILAS_GRANJERA 60
#define ESCALA_GRANJERA 4
#define TOTAL_COLORES_GRANJERA 19

static Texture2D texturaGranjera;
static bool granjeraCargada = false;
static char estadoGranjera[100] = "Granjera sin cargar";

static const Color coloresGranjera[TOTAL_COLORES_GRANJERA] = {
    {47,21,19,255}, {67,32,23,255}, {150,76,42,255}, {214,135,69,255},
    {234,166,77,255}, {250,203,115,255}, {186,103,59,255}, {91,43,33,255},
    {121,58,38,255}, {57,27,20,255}, {182,115,59,255}, {158,88,50,255},
    {128,65,36,255}, {251,203,153,255}, {38,49,88,255}, {27,20,34,255},
    {142,97,74,255}, {59,88,138,255}, {197,156,116,255}
};

// carga los puntos de la granjera y crea su textura
static void CargarGranjera(void) {
    FILE *archivo = fopen("../Animación_Inicial/Puntos_Granjera.txt", "r");

    if (archivo == NULL) {
        archivo = fopen("Puntos_Granjera.txt", "r");
    }

    Image imagen = GenImageColor(COLUMNAS_GRANJERA * ESCALA_GRANJERA, FILAS_GRANJERA * ESCALA_GRANJERA, BLANK);

    int x, y, color;
    int total = 0;

    while (fscanf(archivo, "%d %d %d", &x, &y, &color) == 3) {
        if (x >= 0 && x < COLUMNAS_GRANJERA && y >= 0 && y < FILAS_GRANJERA && color >= 0 && color < TOTAL_COLORES_GRANJERA) {
            ImageDrawRectangle(&imagen, x * ESCALA_GRANJERA, y * ESCALA_GRANJERA, ESCALA_GRANJERA, ESCALA_GRANJERA, coloresGranjera[color]);
            total++;
        }
    }

    fclose(archivo);

    texturaGranjera = LoadTextureFromImage(imagen);
    UnloadImage(imagen);

    SetTextureFilter(texturaGranjera, TEXTURE_FILTER_BILINEAR);
    granjeraCargada = true;
    snprintf(estadoGranjera, sizeof(estadoGranjera), "Granjera cargada: %d puntos", total);
}

// dibuja la granjera siguiendo la posicion del mouse
static void DibujarGranjera(void) {
    if (!granjeraCargada) {
        DrawText(estadoGranjera, 20, 20, 20, RED);
        return;
    }

    Vector2 mouse = GetMousePosition();
    float ancho = 90;
    float alto = 112;

    Rectangle origen = {0, 0, (float)texturaGranjera.width, (float)texturaGranjera.height};
    Rectangle destino = {mouse.x - ancho * 0.25f, mouse.y - alto * 0.75f, ancho, alto};

    DrawTexturePro(texturaGranjera, origen, destino, (Vector2){0, 0}, 0, WHITE);
}

// libera la textura de la granjera
static void LiberarGranjera(void) {
    if (granjeraCargada) {
        UnloadTexture(texturaGranjera);
        granjeraCargada = false;
    }
}

#endif