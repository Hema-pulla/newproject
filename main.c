
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(10000);

    bind(server_fd, (struct sockaddr *)&address,
         sizeof(address));

    listen(server_fd, 10);

    printf("Happy New Year Server Started!\n");

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        read(client_fd, buffer, sizeof(buffer));

        char *response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n\r\n"
        "<html><head><title>Happy New Year</title>"
        "<style>"
        "body{background:#101030;color:gold;"
        "text-align:center;font-family:Arial;"
        "padding-top:100px;}"
        "h1{font-size:60px;}"
        "p{font-size:25px;color:white;}"
        "</style></head><body>"
        "<h1>🎉 HAPPY NEW YEAR 2027 🎉</h1>"
        "<p>Welcome 2027!</p>"
        "<p>May your dreams come true!</p>"
        "</body></html>";

        write(client_fd, response, strlen(response));
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
