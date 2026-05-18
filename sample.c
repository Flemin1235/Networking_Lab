#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int port = 8000, sersoc;
    struct sockaddr_in servadd, cltadd;
    socklen_t clen = sizeof(cltadd);

    char buffer[1024], data[1024];
    int frameno;
    int expected = 0;

    // Create socket
    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    // Server details
    servadd.sin_family = AF_INET;
    servadd.sin_port = htons(port);
    servadd.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(sersoc, (struct sockaddr *)&servadd, sizeof(servadd)) != -1)
    {
        printf("\nSocket Binded!!\n");
    }

    while (1)
    {

        memset(buffer, 0, sizeof(buffer));
        recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &clen);
        sscanf(buffer, "%d %s", &frameno, data);
        printf("\nRecieved Frame %d: %s", frameno, data);

        char ack[20];

        if (expected == frameno)
        {
            sprintf(ack, "%d", frameno);
            sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
            printf("\nSending ACK %d", expected);
            expected++;

            if (strcmp(data, "End") == 0)
            {
                printf("\nTransmission Complete !!");
                break;
            }
        }

        else
        {
            printf("\nDiscarding Frame %d", frameno);
            if (expected > 0)
            {
                sprintf(ack, "%d", expected - 1);
                sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
                printf("\nSending NACK %d", expected);
            }
            else
            {
                sprintf(ack, "%d", -1);
                sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
                printf("\nSending NACK %d", -1);
            }
        }
    }

    close(sersoc);
    return 0;
}