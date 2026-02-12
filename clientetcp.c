#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>

#define TAM 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Forma: client_tcp <IP_SERVIDOR> <PUERTO>\n");
        exit(1);
    }

    char *ip_servidor = argv[1];
    int puerto = atoi(argv[2]);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { 
        perror("socket"); exit(1);
    } 

    struct sockaddr_in servidor;
    servidor.sin_family = AF_INET;
    servidor.sin_port = htons(puerto);
    if (inet_pton(AF_INET, ip_servidor, &servidor.sin_addr) <= 0) {
        perror("inet_pton"); exit(1);
    }

    if (connect(sock, (struct sockaddr *)&servidor, sizeof(servidor)) < 0) {
        perror("connect"); exit(1);
    }

    srand(time(NULL));
    int secuencia = 0;

    while (1) {
        char mensaje[64];
        char buffer[TAM];

        for (int i = 0; i < sizeof(mensaje); i++)
            mensaje[i] = rand() % 256;

        struct timeval start, end;
        gettimeofday(&start, NULL);

        write(sock, mensaje, sizeof(mensaje));     
        int bytes = read(sock, buffer, TAM);        // Esperar la respuesta del servidor
        gettimeofday(&end, NULL);

        if (bytes < 0) {
            perror("read"); continue;
        }

        double rtt = (end.tv_sec - start.tv_sec) * 1000.0;
        rtt += (end.tv_usec - start.tv_usec) / 1000.0;

        printf("Ping %d | RTT: %.2f ms\n", secuencia, rtt);
        secuencia++;

        sleep(1);
    }

    close(sock);
    return 0;
}
