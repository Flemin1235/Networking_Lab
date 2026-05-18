
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<sys/time.h>

#define WINDOW_SIZE 3
#define TOTAL_FRAMES 15
#define TIMEOUT_SEC 3

int main(){
    int port = 8000, sersoc;
    struct sockaddr_in servadd;
    socklen_t slen = sizeof(servadd);

char *messages[] = {
    "Welcome",
    "To",
    "Computer",
    "Networks",
    "Selective",
    "Repeat",
    "And",
    "Go",
    "Back",
    "N",
    "Protocols",
    "Using",
    "UDP",
    "Sockets",
    "End"
};

    char buffer[1024];
    int base = 0;
    int nextseq = 0;

    
    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    
    servadd.sin_family = AF_INET;
    servadd.sin_port = htons(port);
    servadd.sin_addr.s_addr = inet_addr("127.0.0.1");


        
    if(connect(sersoc, (struct sockaddr *)&servadd, slen) != -1){
        printf("\nSocket Connected!!\n");
    }

    struct timeval timeout;
    timeout.tv_sec = TIMEOUT_SEC;
    timeout.tv_usec = 0;
    setsockopt(sersoc, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));


    while(base < TOTAL_FRAMES){

        while(nextseq < base + WINDOW_SIZE && nextseq < TOTAL_FRAMES){
            sprintf(buffer,"%d %s", nextseq, messages[nextseq]);
            printf("\nSending Frame %d: %s", nextseq, messages[nextseq]);
            sendto(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&servadd, slen);
            nextseq++;
        }

        int sent_frames = nextseq - base;
        int new_base = base, timeout_flag = 0;
        for(int i = 0; i < sent_frames; i++){
            memset(buffer, 0, sizeof(buffer));

            int res = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&servadd, &slen);
            
            if(res < 0){
                printf("\nTimeout!! Server not responding.");
                printf("\nRetransmitting from Frame %d...\n", base);
                timeout_flag = 1;
                break;
            }
            int ack = atoi(buffer);
            printf("\nRecieved ACK %d", ack);

 
            if(ack + 1 > new_base){
                new_base = ack + 1;
            }
        }

        if(timeout_flag){
            // Reset window and retransmit from base
            nextseq = base;
        }
        else if(new_base > base){
            printf("\nWindow Slid --> Base: %d", new_base);
            base = new_base;
        }
        else{
            printf("\nRetransimtting window from base %d", base);
            nextseq = base;
        }

        sleep(2);
    }

    printf("\nAll Frames Sent Successfully\n");
    close(sersoc);
    return 0;
}



