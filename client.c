#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    int number = 5;
    int result;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    write(sockfd, &number, sizeof(number));

    read(sockfd, &result, sizeof(result));

    printf("Sent: %d\n", number);
    printf("Received square: %d\n", result);

    close(sockfd);

    return 0;
}
