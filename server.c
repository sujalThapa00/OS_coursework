/*
 * Task 4: Multi-threaded Socket Server
 * Compile: gcc -Wall server.c -o server -lpthread
 * Run: ./server
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <stdbool.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void* handle_client(void* client_socket_ptr) {
    int client_sock = *(int*)client_socket_ptr;
    free(client_socket_ptr);

    char buffer[BUFFER_SIZE] = {0};
    bool authenticated = false;

    char welcome_msg[] = "200 CONNECTED. Send: AUTH <user> <pass>\n";
    send(client_sock, welcome_msg, strlen(welcome_msg), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
        if (bytes_read <= 0) break;

        buffer[strcspn(buffer, "\r\n")] = 0; // Strip newlines

        // Protocol Commands
        if (strncmp(buffer, "AUTH ", 5) == 0) {
            if (strcmp(buffer + 5, "admin admin123") == 0) {
                authenticated = true;
                char res[] = "200 AUTH_SUCCESS\n";
                send(client_sock, res, strlen(res), 0);
            } else {
                char res[] = "401 AUTH_FAILED\n";
                send(client_sock, res, strlen(res), 0);
            }
        } else if (strncmp(buffer, "ECHO ", 5) == 0) {
            if (!authenticated) {
                char res[] = "403 NOT_AUTHENTICATED\n";
                send(client_sock, res, strlen(res), 0);
            } else {
                char reply[BUFFER_SIZE];
                snprintf(reply, sizeof(reply), "200 RECV: %s\n", buffer + 5);
                send(client_sock, reply, strlen(reply), 0);
            }
        } else if (strcmp(buffer, "QUIT") == 0) {
            char res[] = "200 BYE\n";
            send(client_sock, res, strlen(res), 0);
            break;
        } else {
            char res[] = "400 INVALID_COMMAND\n";
            send(client_sock, res, strlen(res), 0);
        }
    }

    close(client_sock);
    printf("[Server] Client disconnected.\n");
    return NULL;
}

int main() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("=== Server listening on port %d ===\n", PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addrlen = sizeof(client_addr);
        int* new_sock = malloc(sizeof(int));
        *new_sock = accept(server_fd, (struct sockaddr*)&client_addr, &addrlen);

        if (*new_sock < 0) {
            perror("Accept failed");
            free(new_sock);
            continue;
        }

        printf("[Server] New connection accepted.\n");
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void*)new_sock);
        pthread_detach(thread_id);
    }

    close(server_fd);
    return 0;
}
