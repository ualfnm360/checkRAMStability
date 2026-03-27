#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>


// 1. Comprobación del Bus de Datos
bool test_bus_datos(volatile uint8_t *direccion_base) {
  // Patrones: Todos 0, Todos 1, y patrones de ajedrez (10101010 y 01010101)
  uint8_t patrones[4] = {0x00, 0xFF, 0xAA, 0x55};

  for (int i = 0; i < 4; i++) {
    *direccion_base = patrones[i]; // Escribimos en el bus

    // Si lo que leemos es distinto a lo que escribimos, el bus falla
    if (*direccion_base != patrones[i]) {
      printf("Error en el bus de datos con el patron: 0x%X\n", patrones[i]);
      return false;
    }
  }
  return true; // El bus de datos es estable
}

// 2. Comprobación del Bus de Direcciones
bool test_bus_direcciones(volatile uint8_t *direccion_base,
                          uint32_t tamano_bytes) {
  uint32_t desplazamiento = 1;
  uint8_t valor_control = 0x00;
  uint8_t valor_test = 0xFF;

  // Escribimos un valor de control en la dirección base (offset 0)
  *direccion_base = valor_control;

  // Escribimos el valor de test en todas las direcciones que son potencias de 2
  while (desplazamiento < tamano_bytes) {
    *(direccion_base + desplazamiento) = valor_test;
    desplazamiento = desplazamiento
                     << 1; // Desplazamiento de bits (multiplica x2)
  }

  // Comprobamos si escribir en esas direcciones ha modificado la dirección base
  // por error
  if (*direccion_base != valor_control) {
    printf("Error fatal: Cortocircuito en el bus de direcciones detectado.\n");
    return false;
  }

  return true; // El bus de direcciones es estable
}

int main() {
  // Nota teórica: En un SO real, 'direccion_base' apuntaría a un bloque
  // de memoria física bloqueado por el kernel o en un entorno bare-metal.
  // Para ver el resultado en consola, simularemos la RAM asignando un bloque
  // con malloc.

  printf("--- Test de Estabilidad de RAM propuesto ---\n");

  uint32_t tamano = 1024; // Simulamos un bloque de 1KB
  volatile uint8_t *puntero_a_memoria = (volatile uint8_t *)malloc(tamano);

  if (puntero_a_memoria == NULL) {
    printf("Error: No se pudo asignar memoria.\n");
    return 1;
  }

  // 1. Evaluando bus de datos
  printf("\n>> Evaluando bus de datos...\n");
  bool r_datos = test_bus_datos(puntero_a_memoria);
  if (r_datos) {
    printf("Resultado: ¡Bus de datos OK!\n");
  } else {
    printf("Resultado: ¡Fallo en el bus de datos!\n");
  }

  // 2. Evaluando bus de direcciones
  printf("\n>> Evaluando bus de direcciones...\n");
  bool r_direcciones = test_bus_direcciones(puntero_a_memoria, tamano);
  if (r_direcciones) {
    printf("Resultado: ¡Bus de direcciones OK!\n");
  } else {
    printf("Resultado: ¡Fallo en el bus de direcciones!\n");
  }

  // Liberar la memoria
  free((void *)puntero_a_memoria);

  return 0;
}