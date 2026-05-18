#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>

int main(){

    int port = 8000, cltsoc, sersoc;
    struct sockaddr_in cltadd, seradd;
    socklen_t len = sizeof(seradd);
    char msg[1000];

    sersoc = socket(AF_INET, SOCK_STREAM, 0);
    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = inet_addr("10.0.2.73");

    if(connect(sersoc, (struct sockaddr *)&seradd, len) != -1){
        printf("\nConnection established!! ");
    }
    else{
        printf("\nConnection failed!! ");
        return 0;
    }

    printf("\nEnter a msg:\n ");
    scanf("%[^\n]", msg);

    // sent to server
    send(sersoc, &msg, sizeof(msg), 0);

    // recieve from server
    recv(sersoc, &msg, sizeof(msg), 0);
    printf("\nServer msg:\n %s\n", msg);

    
    return 0;
}