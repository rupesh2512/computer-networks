#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    int arr[10], second;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    printf("Enter 10 integers:\n");
    for (int i = 0; i < 10; i++) scanf("%d", &arr[i]);

    sendto(sockfd, arr, sizeof(arr), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));

    socklen_t len = sizeof(servaddr);
    recvfrom(sockfd, &second, sizeof(second), 0, (struct sockaddr *)&servaddr, &len);

    printf("Second largest number = %d\n", second);

    close(sockfd);
    return 0;
}

