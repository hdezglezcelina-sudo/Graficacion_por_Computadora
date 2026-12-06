// importar dibujos para la animacion

// granjera
#define main main_granjera
#define colores coloreDib_granjera
#define Punto Punto_granjera
#define puntos puntoDib_granjera
#define total_puntos total_puntoDib_granjera
#define cargar_puntos cargar_puntoDib_granjera
#define dibujar_punto dibujar_punto_granjera
#define display display_granjera
#define reshape reshape_granjera
#define Init Init_granjera
#include "GranjeraJugador_Pixel.c"
#undef main
#undef colores
#undef Punto
#undef puntos
#undef total_puntos
#undef cargar_puntos
#undef dibujar_punto
#undef display
#undef reshape
#undef Init
#undef COLUMNAS
#undef FILAS
#undef MAX_PUNTOS
#undef TOTAL_COLORES

// zombie
#define main main_zombie
#define colores coloreDib_zombie
#define Punto Punto_zombie
#define puntos puntoDib_zombie
#define total_puntos total_puntoDib_zombie
#define cargar_puntos cargar_puntoDib_zombie
#define dibujar_punto dibujar_punto_zombie
#define display display_zombie
#define reshape reshape_zombie
#define Init Init_zombie
#include "Zombie_Pixel.c"
#undef main
#undef colores
#undef Punto
#undef puntos
#undef total_puntos
#undef cargar_puntos
#undef dibujar_punto
#undef display
#undef reshape
#undef Init
#undef COLUMNAS
#undef FILAS
#undef MAX_PUNTOS
#undef TOTAL_COLORES

// mano de zombie
#define main main_mano
#define colores coloreDib_mano
#define Punto Punto_mano
#define puntos puntoDib_mano
#define total_puntos total_puntoDib_mano
#define cargar_puntos cargar_puntoDib_mano
#define dibujar_punto dibujar_punto_mano
#define display display_mano
#define reshape reshape_mano
#define Init Init_mano
#include "ManoZombie_Pixel.c"
#undef main
#undef colores
#undef Punto
#undef puntos
#undef total_puntos
#undef cargar_puntos
#undef dibujar_punto
#undef display
#undef reshape
#undef Init
#undef COLUMNAS
#undef FILAS
#undef MAX_PUNTOS
#undef TOTAL_COLORES

// lanzaguisantes
#define main main_planta
#define colores coloreDib_planta
#define Punto Punto_planta
#define puntos puntoDib_planta
#define total_puntos total_puntoDib_planta
#define cargar_puntos cargar_puntoDib_planta
#define dibujar_punto dibujar_punto_planta
#define display display_planta_imp
#define reshape reshape_planta_imp
#define Init Init_planta_imp
#include "Lanzaguisantes_pixel.c"
#undef main
#undef colores
#undef Punto
#undef puntos
#undef total_puntos
#undef cargar_puntos
#undef dibujar_punto
#undef display
#undef reshape
#undef Init
#undef ARCHIVO
#undef COLUMNAS
#undef FILAS
#undef MAX_PUNTOS
#undef TOTAL_COLORES

// variables globales
#define PI 3.14159265f

#define ESCENA_COLUM 256  // ancho de la escena en columnas
#define ESCENA_FILAS 143  // alto de la escena en filas

#define PUERTA_X 128.0f  // posicion horizontal de la puerta
#define PIES_Y 127.0f  // posicion vertical del suelo (pies de los personajes)
#define PLANTA_X (PUERTA_X + 30.0f)  // posicion horizontal de la planta
#define MUERTA_X (PLANTA_X + 8.0f)  // posicion horizontal de la planta muerta
#define X_FUERA -28.0f  // hasta donde sale la granjera a recoger plantas
#define X_ENTRADA (-12.0f)  // desde donde entran caminando (fuera de la pantalla, a la izquierda)

#define SOL_TAM 22.0f  // tamaño del sol y la luna
#define GOTAS 220  // cantidad de gotas de lluvia
#define GOTAS_SANGRE 80  // cantidad de gotas de sangre

#define INTRO_MANO_INICIO 1.0f  // empieza a salir la mano (pantalla negra antes de esto)
#define INTRO_MANO_CRECE 2.5f  // lo que tarda la mano en salir
#define INTRO_MANO_ALTO 62.0f  // altura de la mano
#define INTRO_MANO_Y 76.5f  // donde estan los "pies" de la mano

#define INTRO_LOGO_INICIO 4.5f  // aparece el logo (grande)
#define INTRO_LOGO_FIN 9.0f  // termina el zoom: el logo queda de su tamano final
#define INTRO_LOGO_ZOOM 14.0f  // cuantas veces mas grande empieza el logo
#define LOGO_ALTO 66.0f  // altura final del logo
#define LOGO_ASPECTO 1.61f  // ancho / alto de logo_pvz.png
#define LOGO_Y 95.5f  // centro vertical del logo (la mano sale por detras de su parte de arriba)

#define INTRO_NEGRO 1.0f  // el ultimo segundo de la intro se va a negro
#define INTRO_FIN 13.0f  // se ve el logo completo 3s y termina la intro

#define T0 INTRO_FIN

#define ENTRA_INICIO (T0 + 1.5f)
#define ENTRA_FIN (T0 + 5.5f)

#define SIEMBRA_INICIO (T0 + 6.5f)
#define SIEMBRA_FIN (T0 + 9.5f)

#define VIAJE1_INICIO (T0 + 10.5f)
#define VIAJE1_FIN (T0 + 22.5f)
#define VIAJE2_INICIO (T0 + 22.5f)
#define VIAJE2_FIN (T0 + 34.5f)

#define CICLO_INICIO (T0 + 35.5f)
#define CICLO_FIN (T0 + 45.1f)
#define RIEGO_CADA 2.4f  // cada cuantos segundos riega
#define RIEGO_DURACION 1.6f  // cuanto dura cada riego

#define TRUENO1_INICIO (T0 + 47.6f)
#define TRUENO1_FIN (T0 + 48.6f)

#define MANO1_INICIO (T0 + 50.1f)
#define MANO1_FIN (T0 + 52.1f)

#define REVISA_INICIO (T0 + 53.0f)
#define REVISA_FIN (T0 + 56.0f)

#define MANOS5_INICIO (T0 + 57.0f)
#define MANOS5_FIN (T0 + 59.0f)

#define PARPADEO_INICIO (T0 + 59.0f)
#define PARPADEO_FIN (T0 + 59.9f)

#define PLANTA_SALE_INICIO (T0 + 61.4f)
#define PLANTA_SALE_FIN (T0 + 62.8f)

#define TRUENO2_INICIO (T0 + 64.0f)
#define TRUENO2_FIN (T0 + 66.0f)

#define LLANTO_INICIO (T0 + 67.5f)  // sale de la casa y aparecen las plantas nuevas
#define LLANTO_LLEGA (T0 + 68.5f)  // llega junto a la planta muerta y empieza a llorar
#define DIALOGO_INICIO (T0 + 69.3f)  // aparece el dialogo

#define TIEMPO_MANO_CRECE 1.6f  // lo que tarda una mano en salir de la tierra

#define FASE_IDA 0
#define FASE_PARADA 1
#define FASE_VUELTA 2



#define RELAMP_INICIO (DIALOGO_INICIO + 3.0f)  // 3s despues del dialogo
#define RELAMP_N 3  // numero de relampagos
#define RELAMP_PERIODO 0.5f  // separacion entre relampagos
#define RELAMP_ULTIMO 2.0f  // duracion del ultimo relampago
#define BATALLA_INICIO (RELAMP_INICIO + (RELAMP_N - 1) * RELAMP_PERIODO)  // ultimo relampago
#define RELAMP_FIN (BATALLA_INICIO + RELAMP_ULTIMO)

#define N_PLANTAS_EJERCITO 25
#define N_ZOMBIES_EJERCITO 15
#define N_ZOMBIES_NUEVOS 12

#define MANOS_EJ_INICIO (RELAMP_FIN + 0.5f)
#define MANOS_EJ_PASO 0.2f  // separacion entre una mano y la siguiente
#define ZOMBIES_EJ_INICIO (MANOS_EJ_INICIO + (N_ZOMBIES_NUEVOS - 1) * MANOS_EJ_PASO + TIEMPO_MANO_CRECE + 0.5f)  // salen completos (con trueno)
#define ZOMBIES_EJ_DURACION 1.5f  // lo que tardan en salir completos
#define ZOMBIES_EJ_FIN (ZOMBIES_EJ_INICIO + ZOMBIES_EJ_DURACION)

#define ESPERA_PLANTAS 2.0f
#define PLANTAS_INICIO (ZOMBIES_EJ_FIN + ESPERA_PLANTAS)
#define PLANTAS_PASO_COL 0.8f  // separacion entre columnas
#define PLANTAS_PASO_FILA 0.1f  // separacion entre filas
#define VEL_EJERCITO 30.0f  // velocidad de las plantas
#define GRANJERA_EJ_X (ESCENA_COLUM * 0.07f)
#define GRANJERA_EJ_INICIO (PLANTAS_INICIO + 4 * PLANTAS_PASO_COL + 4 * PLANTAS_PASO_FILA + 1.5f)
#define GRANJERA_EJ_FIN (GRANJERA_EJ_INICIO + 2.0f)

#define BATALLA_VISTA 3.0f  // segundos que se ve todo despues de que llega la granjera
#define BATALLA_FIN (GRANJERA_EJ_FIN + BATALLA_VISTA)
#define NEGRO_FADE 0.5f  // el ultimo medio segundo se va a negro
#define NEGRO_PAUSA 1.0f  // segundos de pantalla negra total

#define VS_INICIO (BATALLA_FIN + NEGRO_PAUSA)
#define VS_DURACION 3.0f  // tiempo que se ve todo antes de desvanecer
#define VS_TAM 40.0f  // tamano de vs.png (ajustalo)

#define VS_DESV_INICIO (VS_INICIO + VS_DURACION)
#define VS_DESV_FIN (VS_DESV_INICIO + 1.0f)
#define COMBATE_INICIO (VS_DESV_FIN + 1.0f)  // 1s con solo el patio y se abre el .c


// almacena las coordenadas y el color de un punto
typedef struct {
  int x, y, id_color;
} Punto;

// informacion de los puntos y colores de cada dibujo
typedef struct {
  Punto *lista_puntos;
  int cantidad_puntos;
  int coord_min_x, coord_max_x;
  int coord_min_y, coord_max_y;
  const GLubyte (*lista_colores)[3];
} InfoDibujos;

// guarda el estado y la posicion de un personaje durante la animacion
typedef struct {
  int visible;  // 1 = se dibuja, 0 = no se dibuja
  float x;  // posicion horizontal
  float alpha;  // transparencia (0 = invisible, 1 = normal)
  float direccion;  // 1 = mira a la derecha, -1 = mira a la izquierda
  int caminando;  // 1 = esta caminando
  int fase;  // fase_ida, fase_parada o fase_vuelta
} Pose;

// SONIDOS
static ma_engine motor;
static ma_sound musica;
static int audio_ok = 0;

static int sono_intro = 0;  // zombies.wav cuando sale la mano de la intro
static int sono_trueno1 = 0;
static int sono_trueno2 = 0;
static int sono_trueno3 = 0;  // trueno cuando las manos pasan a zombies completos
static int sono_trueno4 = 0;  // trueno cuando los zombies del ejercito salen completos
static int sono_zombies1 = 0;
static int sono_zombies2 = 0;
static int sono_zombies3 = 0;  // manos del ejercito saliendo

int sono_relampagos = 0, combate_lanzado = 0;

static const GLubyte colores_casa[15][3] = {
  {120, 161, 192},
  {198, 201, 188},
  {98, 95, 141},
  {67, 53, 83},
  {122, 152, 146},
  {71, 56, 77},
  {130, 93, 101},
  {95, 107, 112},
  {105, 99, 114},
  {147, 148, 143},
  {103, 104, 145},
  {149, 148, 149},
  {129, 148, 150},
  {138, 162, 180},
  {155, 156, 149}
};

static InfoDibujos Dib_granjera, Dib_planta, Dib_zombie, Dib_mano;

static const float altura_granjera = 15.3f;
static const float altura_zombie = 17.1f;
static const float altura_planta = 12.6f;
static const float altura_mano = 9.0f;

static Punto casa[40000];
static int total_casa = 0;
static GLuint textura_sol, textura_luna;
GLuint textura_vs, textura_patio, textura_logo;

static float gota_x[GOTAS], gota_y[GOTAS], gota_v[GOTAS];
static float sangre_x[GOTAS_SANGRE], sangre_y[GOTAS_SANGRE];

static float tiempo = 0.0f;
static int ancho_ventana = 1600;

static const float manos1[] = {150.0f};
static const float manos2[] = {96.0f, 112.0f, 144.0f, 160.0f, 176.0f};
static const float zom_x[3] = {104.0f, 148.0f, 176.0f};

// posiciones en xy de el ejercito de zombies
static const float ej_zom_x[N_ZOMBIES_EJERCITO] = {118.0f, 138.0f, 184.0f, 202.0f, 220.0f, 238.0f, 104.0f, 176.0f, 202.0f, 226.0f, 148.0f, 116.0f, 156.0f, 190.0f, 218.0f};
static const float ej_zom_y[N_ZOMBIES_EJERCITO] = {PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y, PIES_Y};
// indica si cada zombie del ejercito es nuevo o no
static const int ej_zom_nuevo[N_ZOMBIES_EJERCITO] = {
  1, 1, 1, 1, 1, 1,
  0, 0, 1, 1, 0,
  1, 1, 1, 1
};
