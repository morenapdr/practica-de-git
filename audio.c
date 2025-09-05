
#include "audio.h"
  #include <stdlib.h>
  #include <string.h>
  #include <stdio.h>
  #include <stdint.h>
  
  audio* leer_pista (const char * nombre_archivo, int * cantidad){
    FILE *f= fopen ("audio_list.raw", "rb");
    if(f==NULL){
    printf("no se puede abrir el archivo");
    return NULL;
}

uint32_t count; //cant de sonidos que tiene el arhivo
fread(&count, sizeof(uint32_t),1,f); //leo la canti del encabezado

audio* pistas= malloc (count * sizeof(audio)); //reservo memoria de un vector

//leo los 3 titulos de cada pista 
for (int i=0; i<count; i++){
    fread(&pistas[i].sample_rate, sizeof(uint32_t), 1, f);
    fread (&pistas[i]. sample_count, sizeof(uint32_t), 1, f);
    fread (&pistas[i].sound_name, sizeof (char), 64, f);
}
for (int i=0; i<count; i++){
    pistas[i].samples= malloc (pistas[i].sample_count*sizeof (float));
    fread(pistas[i].samples, sizeof (float), pistas[i].sample_count, f);
}
fclose(f);
*cantidad=count;
return pistas;
  }

  //muestro el titulo de las pistas 
  void mostrar_titulos (const audio* pistas, int cantidad){
  printf ("======== pistas ========\n");
  for (int i=0; i<cantidad; i++){
  printf ("%d: %s\n", i+1, pistas[i].sound_name);
  }
  printf ("======\n");
  }
  //escribo la pista par aguardar en soundRAW
  void guardar_pista (const audio*pista, const char * nombre_salida){
    FILE* f= fopen (nombre_salida,"wb");

    if (f==NULL){
        printf("no se puede abrir el archivo");
        return;
    }
    fwrite(pista -> samples, sizeof (float), pista -> sample_count, f);
    fclose(f);



  }

  void liberar_pistas(audio*pistas, int cantidad){
        for (int i=0; i<cantidad; i++){
            free(pistas[i].samples);
        }
        free(pistas);
    }

