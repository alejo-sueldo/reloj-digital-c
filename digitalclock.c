#include <raylib.h>
#include <time.h>
#include <stdio.h>
#define SEGMENT_GROSOR 15
#define SEGMENT_LARGO 50
#define DIGITO_ESPACIO 80        // Distancia entre un dígito y el siguiente
#define SEPARADOR_DOS_PUNTOS 140 // El espacio grande en el medio para los ":"
// prototipos
void DibujarDigito(int numero, int x, int y, int grosor, int largo, Color color);

int main(void)
{

  const int screenWidth = 800;
  const int screenHeight = 450;
  InitWindow(screenWidth, screenHeight, "Reloj");

  // 60 fps
  SetTargetFPS(60);
  int inicioX = 150;
  int inicioY = 150;

  while (!WindowShouldClose())
  {
    time_t ahora;
    time(&ahora);
    struct tm *info = localtime(&ahora);

    // separar horas en decenas y unidad
    int hora_decena = info->tm_hour / 10;
    int hora_unidad = info->tm_hour % 10;

    // separar minutos en decenas y unidad
    int min_decena = info->tm_min / 10;
    int min_unidad = info->tm_min % 10;

    // separar segundos en decenas y unidad
    int sec_decena = info->tm_sec / 10;
    int sec_unidad = info->tm_sec % 10;
    BeginDrawing();
    ClearBackground(BLACK);
    // Horas
    DibujarDigito(hora_decena, inicioX, inicioY, SEGMENT_GROSOR, SEGMENT_LARGO, GREEN);
    DibujarDigito(hora_unidad, inicioX + DIGITO_ESPACIO, inicioY, SEGMENT_GROSOR, SEGMENT_LARGO, GREEN);

    // ":" (Entre Horas y Minutos)
    int centro1X = inicioX + DIGITO_ESPACIO + (SEPARADOR_DOS_PUNTOS / 2);
    DrawRectangle(centro1X, inicioY + (SEGMENT_LARGO / 2), SEGMENT_GROSOR, SEGMENT_GROSOR, GREEN);
    DrawRectangle(centro1X, inicioY + SEGMENT_LARGO + (SEGMENT_LARGO / 2), SEGMENT_GROSOR, SEGMENT_GROSOR, GREEN);

    // Minutos
    DibujarDigito(min_decena, inicioX + DIGITO_ESPACIO + SEPARADOR_DOS_PUNTOS, inicioY, SEGMENT_GROSOR, SEGMENT_LARGO, GREEN);
    DibujarDigito(min_unidad, inicioX + (DIGITO_ESPACIO * 2) + SEPARADOR_DOS_PUNTOS, inicioY, SEGMENT_GROSOR, SEGMENT_LARGO, GREEN);

    // ":" (Entre Minutos y Segundos)

    int centro2X = inicioX + (DIGITO_ESPACIO * 2) + SEPARADOR_DOS_PUNTOS + (SEPARADOR_DOS_PUNTOS / 2);
    DrawRectangle(centro2X, inicioY + (SEGMENT_LARGO / 2), SEGMENT_GROSOR, SEGMENT_GROSOR, GREEN);
    DrawRectangle(centro2X, inicioY + SEGMENT_LARGO + (SEGMENT_LARGO / 2), SEGMENT_GROSOR, SEGMENT_GROSOR, GREEN);

    // Segundos
    DibujarDigito(sec_decena, inicioX + (DIGITO_ESPACIO * 2) + (SEPARADOR_DOS_PUNTOS * 2), inicioY, SEGMENT_GROSOR, SEGMENT_LARGO, GREEN);
    DibujarDigito(sec_unidad, inicioX + (DIGITO_ESPACIO * 3) + (SEPARADOR_DOS_PUNTOS * 2), inicioY, SEGMENT_GROSOR, SEGMENT_LARGO, GREEN);

    EndDrawing();
  }
  CloseWindow();
  return 0;
}
// modulo para imprimir mediante el 7 segment
void DibujarDigito(int numero, int x, int y, int grosor, int largo, Color color)
{
  // chequear parametros correctos
  if (numero < 0 || numero > 9)
    return;

  // Orden: a, b, c, d, e, f, g
  static const int segmentos[10][7] = {
      {1, 1, 1, 1, 1, 1, 0}, // 0
      {0, 1, 1, 0, 0, 0, 0}, // 1
      {1, 1, 0, 1, 1, 0, 1}, // 2
      {1, 1, 1, 1, 0, 0, 1}, // 3
      {0, 1, 1, 0, 0, 1, 1}, // 4
      {1, 0, 1, 1, 0, 1, 1}, // 5
      {1, 0, 1, 1, 1, 1, 1}, // 6
      {1, 1, 1, 0, 0, 0, 0}, // 7
      {1, 1, 1, 1, 1, 1, 1}, // 8
      {1, 1, 1, 1, 0, 1, 1}  // 9
  };

  // a: Arriba (Horizontal)
  if (segmentos[numero][0])
    DrawRectangle(x, y, largo, grosor, color);

  // b: Arriba Derecha (Vertical)
  if (segmentos[numero][1])
    DrawRectangle(x + largo - grosor, y, grosor, largo, color);

  // c: Abajo Derecha (Vertical)
  if (segmentos[numero][2])
    DrawRectangle(x + largo - grosor, y + largo - grosor, grosor, largo, color);

  // d: Abajo (Horizontal)
  if (segmentos[numero][3])
    DrawRectangle(x, y + (largo * 2) - (grosor * 2), largo, grosor, color);

  // e: Abajo Izquierda (Vertical)
  if (segmentos[numero][4])
    DrawRectangle(x, y + largo - grosor, grosor, largo, color);

  // f: Arriba Izquierda (Vertical)
  if (segmentos[numero][5])
    DrawRectangle(x, y, grosor, largo, color);

  // g: Medio (Horizontal)
  if (segmentos[numero][6])
    DrawRectangle(x, y + largo - grosor, largo, grosor, color);
}