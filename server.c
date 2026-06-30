#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080

void *client_handler(void *socket_desc) {
    int client_sock = *(int *)socket_desc;
    char buffer[1024];

    recv(client_sock, buffer, sizeof(buffer), 0);
    printf("Client: %s\n", buffer);

    char reply[] = "Message received by server";
    send(client_sock, reply, strlen(reply) + 1, 0);

    close(client_sock);
    free(socket_desc);

    pthread_exit(NULL);
}

int main() {
    int server_fd, *client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    pthread_t thread_id;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);

    printf("Server is listening...\n");

    while (1) {
        addr_len = sizeof(client_addr);

        client_sock = malloc(sizeof(int));

        *client_sock = accept(server_fd,
                              (struct sockaddr *)&client_addr,
                              &addr_len);

        pthread_create(&thread_id, NULL, client_handler, (void *)client_sock);

        pthread_detach(thread_id);
    }

    close(server_fd);

    return 0;
}