#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr;
    int number, result;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_fd, 1);

    printf("Server waiting...\n");

    client_fd = accept(server_fd, NULL, NULL);

    read(client_fd, &number, sizeof(number));

    printf("Received: %d\n", number);

    result = number * number;

    write(client_fd, &result, sizeof(result));

    printf("Sent square: %d\n", result);

    close(client_fd);
    close(server_fd);

    return 0;
}
