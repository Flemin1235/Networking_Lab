#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/time.h>
#include<arpa/inet.h>

#define window 2
#define frames 6

int main(){
    int port = 8000, sersoc, cltsoc;
    struct sockaddr_in seradd, cltadd;
    socklen_t slen = sizeof(seradd), clen = sizeof(cltadd);

    sersoc = socket(AF_INET,SOCK_DGRAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = INADDR_ANY;

    if(bind(sersoc, (struct sockaddr *)&seradd, slen) != -1){
        printf("\nSocket Binded!!");
    }

    char buffer[1024];
    char data[1024];
    int expected = 0, frameno;
    while(1){
        memset(buffer,0, sizeof(buffer));
        recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &clen);
        sscanf(buffer,"%d %s",&frameno, data);

        if(frameno == expected){
            printf("\nFrame Recieved %d: %s", expected, data);
            char ack[20];
            sprintf(ack, "%d", expected);
            printf("\nSending ACK %d", expected);
            sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
            expected++;

            if(strcmp(data, "end") == 0){
                printf("\nTransmission Complete\n");
                break;
            }
        }
        else{
            if(expected > 0){
                char ack[20];
                sprintf(ack, "%d", expected - 1);
                printf("\nSending ACK %d", expected - 1);
                recvfrom(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, &clen);
            }
            else{
                char ack[20];
                sprintf(ack, "%d", -1);
                printf("\nSending ACK %d", -1);
                recvfrom(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, &clen);
            
            }
        }

    }
    close(sersoc);
}
