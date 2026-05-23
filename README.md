# Reloj Digital

Reloj digital que muestra la hora, minutos y segundos actuales del sistema en tiempo real. toda la lógica visual está construida dibujando manualmente pantallas de 7 segmentos mediante rectángulos

* Los dígitos se dibujan rectángulo por rectángulo calculando dinámicamente sus coordenadas.
* Uso de operadores matemáticos (“/” y “%”) para descomponer las variables de tiempo del sistema en decenas y unidades individuales.
* El tamaño de los segmentos (`SEGMENT_GROSOR`, `SEGMENT_LARGO`) y la posición del reloj (`inicioX`, `inicio Y`) se controlan mediante variables globales y macros, permitiendo redimensionar el reloj 

la lógica del dibujo es una matriz bidimensional estática que actúa como mapa de bits para los números del 0 al 9, siguiendo el orden estándar de los displays de 7 segmentos 

Matriz de segmentos (Orden: a, b, c, d, e, f, g)

```c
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