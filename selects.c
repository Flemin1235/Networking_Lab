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
    socklen_t clen = sizeof(cltadd), slen = sizeof(seradd);

    char data[1024] = {0};
    char buffered[FRAMES][100];
    int recieved[FRAMES] = {0};
    int totaldelivered = 0, recv_base = 0;

    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr =  INADDR_ANY;

    bind(sersoc, (struct sockaddr *)&seradd, slen);


    while (totaldelivered < FRAMES){
        char frame[1024];
        memset(frame, 0, sizeof(frame));
        recvfrom(sersoc, frame, sizeof(frame), 0, (struct sockaddr *)&cltadd, &clen);

        int seq = -1;
        memset(data, 0, sizeof(data));
        sscanf(frame, "%d %s", &seq, data);
       

        int inside = (seq >= recv_base && seq < recv_base + WINDOW);


        if(!recieved[seq] && inside){
            sleep(1);

            recieved[seq] = 1;
            strncpy(buffered[seq], data, sizeof(buffered[seq]));

            char ack[100];
            printf("\n[Reciever] Frame Recieved %d: %s", seq, data);
            printf("\n[Reciever] Sending ACK %d", seq);
            sprintf(ack, "%s %d", "ACK", seq);
            sendto(sersoc, ack, sizeof(ack), 0, (struct sockaddr *)&cltadd, clen);

            // Send NACK for frame if seq < current seq and not yet sent ACK by Server


            for(int i = recv_base; i < seq; i++){
                if(!recieved[i]){
                    char nack[100];
                    printf("\n[Reciever] Sending NACK (Frame Previously Sent Not Recieved) %d", i);
                    sprintf(ack, "%s %d", "NACK", i);
                    sendto(sersoc, nack, sizeof(nack), 0, (struct sockaddr *)&cltadd, clen);
                }
            }

            while(recv_base < FRAMES && recieved[recv_base]){
                recv_base++;
                totaldelivered++;
            }
        }

    }

    close(sersoc);
}