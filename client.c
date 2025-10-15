#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);                  // Create socket
    struct sockaddr_in serv;
    serv.sin_family = AF_INET;
    serv.sin_port = htons(5003);
    serv.sin_addr.s_addr = inet_addr("127.0.0.1");            // Server IP

    connect(s, (struct sockaddr*)&serv, sizeof(serv));         // Connect to server
    write(s, "ex.txt", 6);                                    // Send filename

    char b[1024]; int n;
    while ((n = read(s, b, sizeof(b))) > 0)                    // Receive data
        write(1, b, n);                                        // Print to screen
    close(s);
}
