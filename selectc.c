#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<sys/time.h>
#include<arpa/inet.h>
#include<unistd.h>

#define WINDOW 4
#define FRAMES 15

int main(){
    int port = 8000, sersoc;
    struct sockaddr_in seradd, cltadd;
    socklen_t slen = sizeof(seradd);

    char buffer[1024] = {0};
    char *msgs[15] = {"This", "is", "a", "Selective", "Repeat",
        "ARQ", "protocol", "implementation", "using", "UDP",
        "socket", "programming", "in", "Linux", "end"};

    int frameno, base = 0;

    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr =  inet_addr("127.0.0.1");

    int acked[FRAMES] = {0}, sent[FRAMES] = {0};

    struct timeval tmout;
    tmout.tv_sec = 2;
    tmout.tv_usec = 0;

    setsockopt(sersoc, SOL_SOCKET, SO_RCVTIMEO, &tmout, sizeof(tmout));

    while(base < FRAMES){

        // Sending the frames in the window
        for(int seq = base; seq < base + WINDOW && seq < FRAMES; seq++){
            if(!acked[seq] && !sent[seq]){
                char frame[1024];
                printf("\n[Sender] Sending Frame %d: %s", seq, msgs[seq]);
                sprintf(frame, "%d %s", seq, msgs[seq]);
                sendto(sersoc, frame, sizeof(frame), 0, (struct sockaddr *)&seradd, slen);
                sent[seq] = 1;
                sleep(1);
            }
        }

        memset(buffer, 0, sizeof(buffer));
        int n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &slen);

        // Handle the case of timeouts
        if(n < 0){
            sleep(1);
            printf("\n[Sender] Time Out Occured Retransmitting UnACKed frames in window [%d,%d)", base, base + WINDOW);

            for(int seq = base; seq < base + WINDOW && seq < FRAMES; seq++){
                if(!acked[seq]){
                    char frame[1024];
                    printf("\n[Sender] Retransmitting Frame %d: %s", seq, msgs[seq]);
                    sprintf(frame, "%d %s", seq, msgs[seq]);
                    sendto(sersoc, frame, sizeof(frame), 0, (struct sockaddr *)&seradd, slen);
                    sent[seq] = 0;
                }
            }
            continue;
        }


        char type[10];
        int seq = -1;

        sscanf(buffer, "%s %d", type, &seq);

        // Handle Negative ACK from Server
        if(strcmp(type, "NACK") == 0 && seq >= 0 && seq < FRAMES){
            char frame[1024];
            printf("\n[Sender] Sending Frame %d: %s", seq, msgs[seq]);
            sprintf(frame, "%d %s", seq, msgs[seq]);
            sendto(sersoc, frame, sizeof(frame), 0, (struct sockaddr *)&seradd, slen);
            sent[seq] = 0;
        }

        // Handle Positive ACK from Server
        else if(strcmp(type, "ACK") == 0 && seq >= 0 && seq< FRAMES){
            acked[seq] = 1;
            printf("\n[Sender] ACK Recieved %d", seq);

            while(base < FRAMES && acked[base]){
                printf("\nWindow Slided to Frame %d", base + 1);
                base++;
            }
        }
    }

    close(sersoc);
}