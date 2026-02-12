#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define TAM 1024

int main(int argc, char *argv[]) {
    printf("UDP Server\n");
    if (argc != 2) {
        printf("Forma: server_udp <PUERTO>\n");    //misma forma que el de python
        exit(1);
    }
    int puerto = atoi(argv[1]);  // Convertir el argumento a entero
    int sock = socket(AF_INET, SOCK_DGRAM, 0); // Crear socket UDP, el tercer argumento es el protocolo (0 para elegir el adecuado automáticamente)
    if (sock < 0) {
        perror("Error al crear socket");
        exit(1);
    }
    struct sockaddr_in servidor;   // Estructura para la dirección del servidor, esta sale de la librería arpa/inet.h
    servidor.sin_family = AF_INET;   // Familia de direcciones IPv4
    servidor.sin_addr.s_addr = INADDR_ANY;   // Aceptar conexiones en cualquier interfaz de red
    servidor.sin_port = htons(puerto); //htons convierte el número de puerto a formato de red (big-endian)

    if (bind(sock, (struct sockaddr *)&servidor, sizeof(servidor)) < 0) { // Asociar el socket a la dirección y puerto especificados
        perror("Error al bindear socket");
        exit(1);
    }


    while (1) {
    char buffer[TAM];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);

    int bytes = recvfrom(sock, buffer, TAM, 0, (struct sockaddr *)&client_addr, &addr_len);
    if (bytes < 0) 
        {
        perror("Error al recibir datos");
        continue;
        }

    printf("Paquete recibido de %s:%d | tamaño: %d bytes\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port),bytes);
    sendto(sock, buffer, bytes, 0, (struct sockaddr *)&client_addr, addr_len);
}

        
    close(sock); // Cerrar el socket
    return 0;
}
