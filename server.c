#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <pthread.h>

#define SOCK_PATH "socket"

// Thread function to handle a client
void *handle_client(void *arg) {
    int so = *((int *)arg); // correct way to pass socket
    free(arg); // free the allocated memory for socket
    int done = 0;
    int Numbers[100];
    int N, i;
    ssize_t recv_bytes;
    char sendstr[50];

    printf("Client connected.\n");

    while (!done) {
        // Receive N
        recv_bytes = recv(so, &N, sizeof(int), 0);
        if (recv_bytes <= 0) {
            printf("Client disconnected.\n");
            break;
        }

        if (N == 0) {
            done = 1;
            break;
        }

        // Receive numbers
        recv_bytes = recv(so, Numbers, N * sizeof(int), 0);
        if (recv_bytes <= 0) {
            printf("Client disconnected.\n");
            break;
        }

        // Check Fibonacci-like sequence
        int valid = 1;
        for (i = 2; i < N; i++) {
            if (Numbers[i] != Numbers[i - 1] + Numbers[i - 2]) {
                valid = 0;
                break;
            }
        }

        if (valid) {
            strcpy(sendstr, "Sequence Ok");
        } else {
            strcpy(sendstr, "Check Failed");
        }

        // Send response back to client
        if (send(so, sendstr, strlen(sendstr), 0) == -1) {
            perror("send");
            break;
        }
    }

    close(so);
    pthread_exit(NULL);
}

int main(void) {
    int s, s2;
    struct sockaddr_un local, remote;
    socklen_t len;
    pthread_t tid;
    int client_count = 0;

    // Create UNIX socket
    if ((s = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    local.sun_family = AF_UNIX;
    strcpy(local.sun_path, SOCK_PATH);
    unlink(local.sun_path);
    len = sizeof(local);

    // Bind socket
    if (bind(s, (struct sockaddr *)&local, len) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen
    if (listen(s, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server listening...\n");

    while (1) {
        len = sizeof(remote);
        if ((s2 = accept(s, (struct sockaddr *)&remote, &len)) == -1) {
            perror("accept");
            continue;
        }

        // Allocate memory to safely pass socket descriptor to thread
        int *pclient = malloc(sizeof(int));
        *pclient = s2;

        // Create thread for client
        pthread_create(&tid, NULL, handle_client, pclient);
        pthread_detach(tid); // detach thread to free resources automatically
        client_count++;
        printf("Total clients connected: %d\n", client_count);
    }

    close(s);
    return 0;
}