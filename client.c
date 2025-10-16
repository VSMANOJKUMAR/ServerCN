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
#include <stdio.h>          // For printf()
#include <netinet/in.h>     // For sockaddr_in structure
#include <arpa/inet.h>      // For inet_addr()
#include <unistd.h>         // For read(), write(), close()
#include <string.h>         // For strlen()
#include <stdlib.h>         // For atoi()

int main(int c, char *v[]) {
    // Create a TCP socket
    int s = socket(AF_INET, SOCK_STREAM, 0), n;
    char b[4096];  // Buffer to store data received from server

    // Setup server address structure
    struct sockaddr_in a = {AF_INET, htons(atoi(v[3]))};
    a.sin_addr.s_addr = inet_addr(v[1]);  // Convert IP address from string to binary

    // Connect to the server (IP = v[1], Port = v[3])
    connect(s, (void *)&a, sizeof(a));

    // Send the message (v[2]) to the server
    write(s, v[2], strlen(v[2]) + 1);

    // Continuously read response from the server and print it to stdout
    while ((n = read(s, b, 4096)) > 0)
        write(1, b, n);  // 1 = standard output (stdout)

    // Close the socket (optional but good practice)
    close(s);
}
