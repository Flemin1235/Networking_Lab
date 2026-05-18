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
    char buffer[1024];
    char *msgs[] = {"This","is","Go","Back","ARQ","END"};

    socklen_t slen = sizeof(seradd);

    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sersoc,(struct sockaddr *)&seradd, slen) != -1){
        printf("\nSocket Binded!!");
    }

    int frameno, base = 0, nextseq = 0;


    struct timeval timeout;

    timeout.tv_sec = TMTO;
    timeout.tv_usec = 0;
    setsockopt(sersoc, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));


    while(nextseq < FRAMES){

        while(nextseq < base + WINDOW && nextseq < FRAMES){
            sprintf(buffer, "%d %s", nextseq, msgs[nextseq]);
            printf("\nSending Frame %d: %s",nextseq, msgs[nextseq]);
            sendto(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, slen);
            nextseq++;
        }

        int sent = nextseq - base;
        int newbase = base;
        int outflag = 0;
        for(int i = 0; i < sent; i++){
            memset(buffer, 0, sizeof(buffer));
            int n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &slen);

            if(n < 0){
                outflag = 1;
                break;
            }

            int ack = atoi(buffer);
            printf("\nACK recieved %d", ack);

            if(ack + 1 > newbase){
                newbase = ack + 1;
            }

        }

        if(outflag == 1){
            printf("\nRetransimiting from %d", base);
            nextseq = base;
        }
        else if(newbase > base){
            printf("\nSlid Window --> base %d", newbase);
            base = newbase;
        }
        sleep(1);

    }

    close(sersoc);

}