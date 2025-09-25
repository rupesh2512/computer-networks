#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <signal.h>
#include <sys/wait.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <server-ip> <port>\n", argv[0]);
        return 1;
    }
    char *server_ip = argv[1];
    int port = atoi(argv[2]);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) { perror("socket"); return 1; }

    struct sockaddr_in serv;
    memset(&serv, 0, sizeof(serv));
    serv.sin_family = AF_INET;
    serv.sin_port = htons(port);
    if (inet_pton(AF_INET, server_ip, &serv.sin_addr) <= 0) { perror("inet_pton"); return 1; }

    if (connect(sockfd, (struct sockaddr*)&serv, sizeof(serv)) < 0) { perror("connect"); return 1; }
    printf("Connected to server %s:%d\n", server_ip, port);

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); close(sockfd); return 1; }

    if (pid == 0) {
        char buf[BUFSIZE];
        while (1) {
            ssize_t n = read(sockfd, buf, BUFSIZE-1);
            if (n <= 0) break;
            buf[n] = 0;
            printf("Server: %s\n", buf);
            if (strcmp(buf, "exit") == 0) break;
        }
        close(sockfd);
        printf("Server closed connection.\n");
        exit(0);
    } else {
        char msg[BUFSIZE];
        while (1) {
            if (!fgets(msg, BUFSIZE, stdin)) break;
            size_t len = strlen(msg);
            if (len > 0 && msg[len-1] == '\n') msg[len-1] = 0;
            if (write(sockfd, msg, strlen(msg)) < 0) break;
            if (strcmp(msg, "exit") == 0) break;
        }
        close(sockfd);
        kill(pid, SIGTERM);
        wait(NULL);
        printf("Client exiting.\n");
    }
    return 0;
}

