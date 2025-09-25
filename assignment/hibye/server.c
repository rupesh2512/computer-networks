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
    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }
    int port = atoi(argv[1]);
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) { perror("socket"); return 1; }

    struct sockaddr_in serv, cli;
    memset(&serv, 0, sizeof(serv));
    serv.sin_family = AF_INET;
    serv.sin_addr.s_addr = INADDR_ANY;
    serv.sin_port = htons(port);

    if (bind(listenfd, (struct sockaddr*)&serv, sizeof(serv)) < 0) { perror("bind"); return 1; }
    if (listen(listenfd, 1) < 0) { perror("listen"); return 1; }

    socklen_t clilen = sizeof(cli);
    printf("Waiting for client on port %d...\n", port);
    int newsock = accept(listenfd, (struct sockaddr*)&cli, &clilen);
    if (newsock < 0) { perror("accept"); return 1; }
    printf("Client connected: %s:%d\n", inet_ntoa(cli.sin_addr), ntohs(cli.sin_port));

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); close(newsock); return 1; }

    if (pid == 0) {
        close(listenfd);
        char buf[BUFSIZE];
        while (1) {
            ssize_t n = read(newsock, buf, BUFSIZE-1);
            if (n <= 0) break;
            buf[n] = 0;
            printf("Client: %s\n", buf);
            if (strcmp(buf, "exit") == 0) break;
        }
        close(newsock);
        printf("Connection closed by client.\n");
        exit(0);
    } else {
        char msg[BUFSIZE];
        while (1) {
            if (!fgets(msg, BUFSIZE, stdin)) break;
            size_t len = strlen(msg);
            if (len > 0 && msg[len-1] == '\n') msg[len-1] = 0;
            if (write(newsock, msg, strlen(msg)) < 0) break;
            if (strcmp(msg, "exit") == 0) break;
        }
        close(newsock);
        kill(pid, SIGTERM);
        wait(NULL);
        close(listenfd);
        printf("Server shutting down.\n");
    }
    return 0;
}

