#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/socket.h>


int main(){

    int port = 8000, servsoc, n;
    char msg[128];

    struct sockaddr_in servadd, cltadd;
    socklen_t len = sizeof(servadd);

    servsoc = socket(AF_INET, SOCK_STREAM, 0);

    servadd.sin_family = AF_INET;
    servadd.sin_port = htons(port);
    servadd.sin_addr.s_addr = inet_addr("10.0.4.191");

    if(connect(servsoc, (struct sockaddr *)&servadd, len) != -1){
        printf("\nConnection established!");
    }
    else{
        return 0;
    }

    while(1){
        printf("\nEnter a number: ");
        scanf("%d", &n);

        write(servsoc, &n, sizeof(n));

        if (!n){
            printf("\nConnection Terminated!!\n");
            break;
        }


        read(servsoc, &msg, sizeof(msg));

        printf("\nServer: %s\n", msg);
    
    }

    close(servsoc);
}