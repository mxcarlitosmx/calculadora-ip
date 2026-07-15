// Proyecto: Calculadora IP - CIDR y VLSM 
// Desarrollado por: Jose Carlos Hernandez Perez
// Materia: Redes de computadoras

//Declaracion de librerias
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

//FUNCIONES

//Funcion para imprimir la mascara en binario 
void printBinario(uint32_t n) {
	int i = 0;
    for (i = 31; i >= 0; i--) {
        int k = n >> i;
        if (k & 1) printf("1");
        else printf("0");
        if (i % 8 == 0 && i != 0) printf(".");
    }
}

//Funcion para imprimir la mascara en decimal
void printIPFormat(uint32_t n) {
    uint8_t octeto1 = (n >> 24) & 0xFF;
    uint8_t octeto2 = (n >> 16) & 0xFF;
    uint8_t octeto3 = (n >> 8) & 0xFF;
    uint8_t octeto4 = n & 0xFF;
    printf("%d.%d.%d.%d", octeto1, octeto2, octeto3, octeto4);
}

// Funcion para el VLSM
void printIP(uint32_t n) {
    printIPFormat(n);
}

//CALCULADORA: CIDR

void calculadoraCIDR() {
    int a = 0;
    uint32_t mascara = 0xFFFFFFFF;
    uint32_t resultado, ip1, ip2, ip3, ip4, ip_binaria;
    uint32_t red, broadcast, host_min, host_max;
    
    printf("\n[ CALCULADORA CIDR ]\n");
    printf("Ingresa la direccion IP (Ejemplo: 192.168.100.66): ");
    scanf("%u.%u.%u.%u", &ip1, &ip2, &ip3, &ip4);
    
    ip_binaria = (ip1<<24) | (ip2<<16) | (ip3<<8) | ip4;
 
    printf("Ingresa el prefijo (0-32): ");
    scanf("%d", &a);
    if(a < 0 || a > 32){
        printf("ERROR - El subfijo debe de estar en el rango de 1 a 32\n");
        return;
    }
    int desplazamiento = 32 - a;
    if(a == 0) resultado = 0;
    else resultado = mascara << desplazamiento;
    
    //Direccion de RED
    red = ip_binaria & resultado;
    
    //Direccion de Broadcast
    broadcast = red | (~resultado);
    
    //Rango de Host
    host_min = red + 1;
    host_max = broadcast - 1;    
        
    //Imprimir en pantalla resultados
    printf("\n--- RESULTADOS DE SUBNETEO ---\n");
    printf("El resultado para la red: %u.%u.%u.%u/%d\n", ip1, ip2, ip3, ip4, a);    
    printf("Mascara:         "); printIPFormat(resultado);
    printf("\t "); printBinario(resultado); 
    printf("\n");
    printf("Direccion Red:   "); printIPFormat(red); printf("\n");
    printf("Host Minimo:     "); printIPFormat(host_min); printf("\n");
    printf("Host Maximo:     "); printIPFormat(host_max); printf("\n");
    printf("Broadcast:       "); printIPFormat(broadcast); printf("\n");
}


// CALCULADORA: VLSM

void calculadoraVLSM() {
    int prefijo = 0, subredes = 0, i = 0, j = 0, desbordamiento = 0;
    int *cantidad = NULL;
    uint32_t netmask = 0xFFFFFFFF;
    uint32_t direccion_ip, iP1, iP2, iP3, iP4;
    
    printf("\n[ CALCULADORA VLSM ]\n");
    printf("Ingresa la direccion IP (Ejemplo: 192.168.1.0): ");
    scanf("%u.%u.%u.%u", &iP1, &iP2, &iP3, &iP4);
    
    direccion_ip = (iP1<<24) | (iP2<<16) | (iP3<<8) | iP4;

    // Entrada del prefijo 
    printf("Ingresa el prefijo de red base (0-32): ");
    scanf("%d", &prefijo);
    if(prefijo < 0 || prefijo > 32){
        printf("ERROR - El subfijo debe de estar en el rango de 1 a 32\n");
        return;
    }
    
    // Calcular el límite del broadcast original para validar que VLSM no se pase
    uint32_t mascara_base = (prefijo == 0) ? 0 : (netmask << (32 - prefijo));
    uint32_t red_base = direccion_ip & mascara_base;
    uint32_t broadcast_base = red_base | (~mascara_base);

    printf("Ingresa la cantidad de subredes: ");
    scanf("%d", &subredes);
    
    //Declaracion para llenar nuestro arreglo
    cantidad = (int *)malloc(subredes * sizeof(int));
    
    //Llenar memoria del arreglo
    for(i = 0; i < subredes; i++){
        printf("Ingrese la cantidad de host para subred %d: ", i + 1);
        scanf("%d", &cantidad[i]);
    }
    
    //Algoritmo BURBUJA para ordenar nuestras subredes de mayor a menor
    for (i = 0; i < subredes - 1; i++) {
        for (j = 0; j < subredes - i - 1; j++) {
            if (cantidad[j] < cantidad[j + 1]) {
                int temp = cantidad[j];
                cantidad[j] = cantidad[j + 1];
                cantidad[j + 1] = temp;
            }
        }
    }
    
    printf("\n%-8s | %-15s | %-15s | %-15s | %-15s\n", "Hosts", "IP Red", "1er Host", "Ult. Host", "Broadcast");
    printf("------------------------------------------------------------------------------------------\n");
    
    uint32_t ip_actual = red_base; 
    for (i = 0; i < subredes; i++) {
    	//Calcular bits necesarios
        int bits_host = 0;
        while ((1 << bits_host) < (cantidad[i] + 2)) {
            bits_host++;
        }
        
        uint32_t mascara_subred = (bits_host == 32) ? 0 : (netmask << bits_host);
        uint32_t red = ip_actual;
        uint32_t broadcast = red | (~mascara_subred);

        // VALIDACIÓN: No pasarse del bloque original
        if (broadcast > broadcast_base || broadcast < red) {
            desbordamiento = 1;
            break;
        }

        uint32_t h_min = red + 1;
        uint32_t h_max = broadcast - 1;

		// Mostrar resultados
        printf("%-8d | ", cantidad[i]);
        printIP(red);       printf(" | ");
        printIP(h_min);     printf(" | ");
        printIP(h_max);     printf(" | ");
        printIP(broadcast); printf("\n");

        if (broadcast == 0xFFFFFFFF) break;
        ip_actual = broadcast + 1;
    }

    if (desbordamiento) {
        printf("\n[ERROR] Se ha excedido el limite del prefijo /%d original.\n", prefijo);
    }
    printf("------------------------------------------------------------------------------------------\n");
    free(cantidad);
}

//MENU PRINCIPAL

int main() {
    int opcion;

	//Para la seleccion del usuario
    do {
        printf("\n======================================\n");
        printf("   MENU PRINCIPAL - CALCULADORA IP\n");
        printf("======================================\n");
        printf("1. Calculadora CIDR \n");
        printf("2. Calculadora VLSM \n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                calculadoraCIDR();
                break;
            case 2:
                calculadoraVLSM();
                break;
            case 3:
                printf("Saliendo del programa...\n");
                break;
            default:
                printf("Opcion no valida, intente de nuevo.\n");
        }
    } while (opcion != 3);

    return 0;
}
