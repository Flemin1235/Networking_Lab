#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/time.h>
#include<arpa/inet.h>

int main(){
    int port = 8000, sersoc, cltsoc;
    struct sockaddr_in seradd, cltadd;
    socklen_t slen = sizeof(seradd), clen = sizeof(cltadd);

    sersoc = socket(AF_INET,SOCK_DGRAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = INADDR_ANY;



    char buffer[1024], data[1024];
    int frameno, expected = 0;

    while(1){
        memset(buffer, 0,sizeof(buffer));

        recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &clen);
        sscanf(buffer, "%d %s", &frameno, data);
        
        if(expected == frameno){
            printf("\nFrame Recieved %d: %s", frameno, data);
            char ack[20];
            sprintf(ack, "%d", frameno);
            printf("\nSending ACK %d", frameno);
            sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
            expected  = 1 - expected;

            if(strcmp(data, "end") == 0){
                printf("\nTransimission Completed !!\n");
                break;
            }
        }
        else{
            char ack[20];
            sprintf(ack, "%d", frameno);
            printf("\nDuplicate Frame Recieved ... Sending ACK %d", frameno);
            sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);
            sleep(1);
        }
    }
    

    close(sersoc);
}
