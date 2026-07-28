/*
 * Task 4: Client Application
 * Compile: gcc -Wall client.c -o client
 * Run: ./client
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void send_and_receive(int sock, const char* msg) {
    char buffer[BUFFER_SIZE] = {0};
    printf("Client -> %s", msg);
    send(sock, msg, strlen(msg), 0);
    read(sock, buffer, BUFFER_SIZE - 1);
    printf("Server -> %s\n", buffer);
}

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return -1;
    }

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return -1;
    }

    // Read initial welcome string
    char buffer[BUFFER_SIZE] = {0};
    read(sock, buffer, BUFFER_SIZE - 1);
    printf("Server -> %s\n", buffer);

    // Automated exchange testing the protocol
    send_and_receive(sock, "AUTH admin admin123\n");
    send_and_receive(sock, "ECHO Hello World, IPC via Sockets!\n");
    send_and_receive(sock, "QUIT\n");

    close(sock);
    return 0;
}
