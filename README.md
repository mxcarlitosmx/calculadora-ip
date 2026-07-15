# Calculadora de Subredes IPv4 (CIDR y VLSM)

Calculadora de terminal escrita en C que procesa direcciones IPv4 mediante operaciones a nivel de bits (Bitwise). Sirve para obtener los datos de red a partir de su prefijo (CIDR) y para dividir una red principal en múltiples subredes de tamaño variable (VLSM).

## Características Principales

El programa consta de dos módulos principales accesibles desde un menú interactivo:

### Módulo CIDR
Calcula los parámetros fundamentales de una red a partir de una IP y su prefijo (/0 a /32).
* Obtiene la Máscara de Subred en formato decimal y binario.
* Calcula la Dirección de Red y la Dirección de Broadcast.
* Define el rango exacto de Hosts utilizables (Mínimo y Máximo).

### Módulo VLSM
Subdivide una red principal para optimizar la asignación de IPs según la cantidad de hosts que requiere cada subred.
* **Prefijo definido por el usuario:** El cálculo parte estrictamente de un prefijo de red base ingresado por el usuario para determinar el bloque de direcciones original.
* **Ordenamiento automático:** Implementa el algoritmo *Bubble Sort* para ordenar dinámicamente las subredes (de mayor a menor necesidad de hosts) antes de asignar las direcciones.
* **Validación de desbordamiento:** Verifica que la suma de las subredes creadas no exceda el límite del bloque de la red original, lanzando una alerta si el prefijo base es insuficiente.

## Stack Tecnológico

* **Lenguaje:** C.
* **Estructuras de Datos:** Arreglos dinámicos (`malloc`, `free`) para manejar una cantidad variable de subredes definidas en tiempo de ejecución.
* **Lógica Interna:** Conversión de IPs a enteros de 32 bits (`uint32_t`) y uso de operadores Bitwise (`&`, `|`, `~`, `<<`, `>>`) para procesar las máscaras y calcular los rangos.
