#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>


int main(){
    int sersoc, cltsoc, port = 8000, n;
    struct sockaddr_in seradd, cltadd;
    socklen_t len = sizeof(cltadd);
    char sender[1024], reciever[1024], buffer[1024], msg[1024] = "\0";


    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = INADDR_ANY;

    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    if(bind(sersoc, (struct sockaddr *)&seradd, sizeof(seradd)) != -1){
        printf("\nSocket binded !!");
    }
    else{
        printf("\nSocket binding failed!!");
        return 0;
    }

    // Recieve SMTP REQUEST
    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &len);
    buffer[n] = '\0';
    printf("\nCLIENT : %s", buffer);

    strcpy(buffer, "220 SMTP SERVER Ready !!");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&cltadd, len);

    // Sent HELO back to CLIENT
    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &len);
    buffer[n] = '\0';
    printf("\nCLIENT : %s", buffer);

    strcpy(buffer, "HELO, This is SERVER");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&cltadd, len);

    // Accept MAIL FROM
    n = recvfrom(sersoc, sender, sizeof(sender), 0, (struct sockaddr *)&cltadd, &len);
    sender[n] = '\0';
    printf("\nCLIENT : SENDER MAIL -> %s ", sender);

    strcpy(buffer, "250 SENDER OK !!");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&cltadd, len);


    // Accept RCPT TO
    n = recvfrom(sersoc, reciever, sizeof(reciever), 0, (struct sockaddr *)&cltadd, &len);
    reciever[n] = '\0';
    printf("\nCLIENT : RECIEVER MAIL -> %s ", reciever);

    strcpy(buffer, "250 RECIEVER OK !!");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&cltadd, len);

    printf("\nMAIL FROM: < %s >", sender);
    printf("\nRCPT TO: < %s >",reciever);

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &len);
    buffer[n] = '\0';

    if(strcmp(buffer, "DATA") == 0){

        strcpy(buffer, "354 ENTER MESSAGE DATA(terminate with .): ");
        sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&cltadd, len);
        while(1){
            n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &len);
            buffer[n] = '\0';
            if(strcmp(buffer,".\n") == 0){
                printf("\nCLIENT MESSAGE DESCRIPTION: \n%s", msg);
                break;
            }
            strcat(msg, buffer);
        }
    }

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&cltadd, &len);
    buffer[n] = '\0';
    printf("\nCLIENT : %s\n", buffer);

    strcpy(buffer, "221 CONNECTION CLOSED !!");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&cltadd, len);


}