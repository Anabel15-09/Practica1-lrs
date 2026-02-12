#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define TAM 1024

int main(int argc, char *argv[]) {
    printf("UDP Client\n");
    if (argc != 3) {
        printf("Forma: client_udp <IP_SERVIDOR> <PUERTO>\n");
        exit(1);
    }
    char *ip_servidor = argv[1];
    int puerto = atoi(argv[2]);
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Error al crear socket");
        exit(1);
    }
    struct timeval tv;
    tv.tv_sec = 1;    // 1 segundo de espera
    tv.tv_usec = 0;  //microsegundos de espera
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)); // Establecer el timeout de recepción

    struct sockaddr_in servidor;
    servidor.sin_family = AF_INET;
    servidor.sin_port = htons(puerto);
    if (inet_pton(AF_INET, ip_servidor, &servidor.sin_addr) <= 0) {
        perror("Error al convertir dirección IP");
        exit(1);
    }
    int secuencia=0;
    while (1) {
        char mensaje[64];
        char buffer[TAM];
        for (int i = 0; i < sizeof(mensaje); i++) 
        {
            mensaje[i] = rand() % 256;
        }
        struct timeval start, end;
        socklen_t len = sizeof(servidor);

        gettimeofday(&start, NULL);

        sendto(sock, mensaje, sizeof(mensaje), 0, (struct sockaddr *)&servidor, len);

        int bytes = recvfrom(sock, buffer, TAM-1, 0, (struct sockaddr *)&servidor, &len); //Recibir la respuesta del servidor
        if (bytes < 0) { perror("Error al recibir"); continue; }

        gettimeofday(&end, NULL);
// Calcular el RTT en milisegundos

        double rtt = (end.tv_sec - start.tv_sec) * 1000.0;
        rtt += (end.tv_usec - start.tv_usec) / 1000.0;

        printf("Ping numero %d  RTT: %.2f ms\n", secuencia, rtt); //indicamos cual es la secuencia realizada ahi
        secuencia++;
        sleep(1); // Esperar 1 segundo antes de enviar el siguiente ping
    }
    close(sock);
    return 0;
}