//Modified code by : Akinola Oluwaseun (N01717356)
//Lab was comoleted on a Linux machine

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8080

typedef struct {
    int socket;
    int id;
} client_data;

void handle_client(int client_socket, int client_id) {
    char *message =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 13\r\n"
        "Connection: close\r\n"
        "\r\n"
        "Hello Client!";

    printf("[Server] Handling client %d...\n", client_id);

    printf("[Server] Processing request for 5 seconds...\n");
    sleep(5);

    send(client_socket, message, strlen(message), 0);

    printf("[Server] Response sent to client %d. Closing connection.\n", client_id);

    close(client_socket);
}

void* client_thread(void* arg) {
    client_data *data = (client_data*)arg;

    int socket = data->socket;
    int id = data->id;

    free(data);

    handle_client(socket, id);

    return NULL;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int client_count = 0;
    int opt = 1;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        close(server_socket);
        return 1;
    }

    printf("Server listening on port %d...\n", PORT);
    printf("NOTE: This server is now MULTI-THREADED using pthreads.\n\n");

    while (1) {

        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);

        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        client_count++;

        client_data *data = malloc(sizeof(client_data));
        data->socket = client_socket;
        data->id = client_count;

        pthread_t thread;

        /* REPLACED direct call with pthread_create */
        pthread_create(&thread, NULL, client_thread, data);

        /* Automatically clean up thread resources */
        pthread_detach(thread);
    }

    close(server_socket);
    return 0;
}