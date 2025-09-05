#include "audio.h"
#include "audio_player.h"
#include <stdio.h>


int main()
{
int cantidad = 0;
audio *pistas = leer_pista("audio_list.raw", &cantidad);
if (pistas == NULL || cantidad == 0) {
    return 1;
}
mostrar_titulos(pistas, cantidad);

int seleccion;

do {
    printf("selecciona la pista a reproducir (1 a %d): ", cantidad);
    scanf("%d", &seleccion);
} while (seleccion < 1 || seleccion > cantidad);
audio pista_guardar = pistas[seleccion - 1];
guardar_pista(&pista_guardar, "sound.raw");
printf("pista guardada correctamente\n");
liberar_pistas(pistas, cantidad);
}