#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);                 // Create TCP socket
    struct sockaddr_in serv;
    serv.sin_family = AF_INET;                               // IPv4
    serv.sin_port = htons(5003);                             // Port 5003
    serv.sin_addr.s_addr = INADDR_ANY;                       // Any local address

    bind(s, (struct sockaddr*)&serv, sizeof(serv));           // Bind socket
    listen(s, 1);                                             // Listen for client
    int c = accept(s, NULL, NULL);                            // Accept connection

    char f[100], b[1024];
    read(c, f, sizeof(f));                                    // Read filename
    FILE *fp = fopen(f, "r");                                 // Open file
    while (fgets(b, sizeof(b), fp))                           // Send file data
        write(c, b, strlen(b));
    fclose(fp);
    close(c);
    close(s);
}

#include <stdio.h>          // For printf(), puts()
#include <netinet/in.h>     // For sockaddr_in structure
#include <arpa/inet.h>      // For htons(), htonl(), INADDR_ANY
#include <unistd.h>         // For read(), write(), close()
#include <fcntl.h>          // For open()
#include <stdlib.h>         // For atoi()

int main(int c, char *v[]) {
    // Create a TCP socket
    int s = socket(AF_INET, SOCK_STREAM, 0), n, f;
    char b[4096];   // Buffer for reading and sending data

    // Setup server address (IP = any local interface, Port = v[1])
    struct sockaddr_in a = {AF_INET, htons(atoi(v[1])), INADDR_ANY};

    // Bind the socket to the specified port
    bind(s, (void *)&a, sizeof(a));

    // Listen for incoming connections (queue size = 1)
    listen(s, 1);

    // Accept a new connection from a client
    int ns = accept(s, 0, 0);

    // Read filename sent by client
    read(ns, b, 4096);

    // Open the requested file in read-only mode
    f = open(b, O_RDONLY);

    // Send file contents to client in chunks of 4096 bytes
    while ((n = read(f, b, 4096)) > 0)
        write(ns, b, n);

    // Print confirmation after transfer completes
    puts("Transfer Completed");

    // Close sockets and file
    close(f);
    close(ns);
    close(s);
}
