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
    seradd.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sersoc, (struct sockaddr *)&seradd, slen) != -1){
        printf("\nSocket Binded!!");
    }

    char buffer[1024], *msgs[] = {"This","is","Go","Back","N","end"};
    int frameno = 0;

    struct timeval tmot;
    tmot.tv_sec = 2;
    tmot.tv_usec = 0;

    setsockopt(sersoc, SOL_SOCKET, SO_RCVTIMEO, &tmot, sizeof(tmot));

    int base = 0, nextseq = 0;

    while(nextseq < frames){
        while(nextseq < base + window && nextseq < frames){
            char frame[1024];
            sprintf(frame, "%d %s", nextseq, msgs[nextseq]);
            printf("\nSending Frame %d: %s", nextseq, msgs[nextseq]);
            sendto(sersoc, frame, sizeof(frame), 0, (struct sockaddr *)&seradd, slen);
            nextseq++;
            sleep(1);
        }

        int sent = nextseq - base;
        int current_base = base;

        for(int i = 0; i < sent; i++){
            memset(buffer, 0, sizeof(buffer));
            int n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &slen);

             if(n < 0){
                printf("\nTime out ... Resending from %d", current_base);
                nextseq = current_base;
                break;
            }

            int ack = atoi(buffer);
            printf("\nACK Recieved %d", ack);
            if(ack >= current_base){
                current_base = ack + 1;
            }

            base = current_base;

            printf("\nWindow Start Slided to Frame %d", current_base);
           
        }

    }
    close(sersoc);
}
