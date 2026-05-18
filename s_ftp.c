#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<sys/time.h>
#include<arpa/inet.h>
#include<unistd.h>

#define WINDOW 2
#define TMTO 2
#define FRAMES 6

int main(){

    int port = 8000, sersoc, cltsoc;
    struct sockaddr_in seradd, cltadd;
    char buffer[1024], data[1024];
    socklen_t slen = sizeof(seradd), clen = sizeof(cltadd);

    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = INADDR_ANY;

    
    if(bind(sersoc,(struct sockaddr *)&seradd, slen) != -1){
        printf("\nSocket Binded!!");
    }



    int expected = 0, frameno;

    while(1){

        memset(buffer, 0, sizeof(buffer));
        recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &clen);
        sscanf(buffer,"%d %s", &frameno, data);

        if(expected == frameno){
            printf("\nRecieved Frame %d: %s", frameno, data);

            char ack[20];
            sprintf(ack,"%d", frameno);
            printf("\nSending ACK: %d",frameno);
            sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
            expected++;

            if(strcmp(data, "END") == 0){
                printf("\nTransmission Successfull !!");
                break;
            }
        }

        else{
            printf("\nDiscarding Frame %d", frameno);
            if(expected > 0){
                char ack[20];
                sprintf(ack,"%d", expected - 1);
                printf("\nSending NACK: %d",expected - 1);
                sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
            }
            else{
                char ack[20];
                sprintf(ack,"%d", -1);
                printf("\nSending NACK: %d", -1);
                sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
            }
        }
    }

    close(sersoc);

}