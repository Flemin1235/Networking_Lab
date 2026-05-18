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
    seradd.sin_addr.s_addr = inet_addr("127.0.0.1");



    char buffer[1024], *msgs[] = {"This","is","Go","Back","N","end"};
    int frameno = 0;

    struct timeval tmot;
    tmot.tv_sec = 2;
    tmot.tv_usec = 0;

    setsockopt(sersoc, SOL_SOCKET, SO_RCVTIMEO, &tmot, sizeof(tmot));
    
    for(int i = 0; i < 6; i++){
        char frame[1024];
        sprintf(frame,"%d %s", frameno, msgs[i]);
        printf("\nSending Frame %d: %s", frameno, msgs[i]);
        while(1){
            
            sendto(sersoc, frame, sizeof(frame), 0, (struct sockaddr *)&seradd, slen);

            memset(buffer, 0, sizeof(buffer));

            int n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &slen);
            
            int ack = atoi(buffer);

            
            if(n < 0){
                printf("\nTime out !! Resending Frame %d", frameno);
                printf("\nSending Frame %d",frameno);
                sleep(1);
                continue;
            }

            if(ack == frameno){
                printf("\nACK Recieved %d\n", ack);
                frameno = 1 - frameno;
                break;
            }


            
        }
        sleep(1);
    }
    close(sersoc);
}
