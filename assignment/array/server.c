#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int findSecondLargest(int arr[], int n) {
    int first = -1e9, second = -1e9;
    for (int i = 0; i < n; i++) {
        if (arr[i] > first) {
            second = first;
            first = arr[i];
        } else if (arr[i] > second && arr[i] < first) {
            second = arr[i];
        }
    }
    return second;
}

int main() {
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len = sizeof(cliaddr);
    int arr[10];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);

    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    recvfrom(sockfd, arr, sizeof(arr), 0, (struct sockaddr *)&cliaddr, &len);

    int second = findSecondLargest(arr, 10);

    sendto(sockfd, &second, sizeof(second), 0, (struct sockaddr *)&cliaddr, len);

    close(sockfd);
    return 0;
}

