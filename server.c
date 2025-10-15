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
