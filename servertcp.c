#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define TAM 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Forma: servertcp.c <PUERTO>\n");
        exit(1);
    }

    int puerto = atoi(argv[1]);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { 
        perror("socket"); 
        exit(1); 
    }

    struct sockaddr_in servidor;
    servidor.sin_family = AF_INET;
    servidor.sin_addr.s_addr = INADDR_ANY;
    servidor.sin_port = htons(puerto);

    if (bind(sock, (struct sockaddr *)&servidor, sizeof(servidor)) < 0) {
        perror("bind"); exit(1);
    }

    if (listen(sock, 5) < 0) {
        perror("listen"); exit(1);
    }

    printf("Servidor TCP escuchando en puerto %d\n", puerto);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) { 
            perror("accept"); continue; 
        }

        printf("Cliente conectado: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[TAM];
        int bytes;
        while ((bytes = read(client_sock, buffer, TAM)) > 0) {
            write(client_sock, buffer, bytes); 
        }
        printf("Cliente desconectado\n");
        close(client_sock);
    }

    close(sock);
    return 0;
}
