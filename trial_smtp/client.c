#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<string.h>

int main(){
    int sersoc, cltsoc, port = 8000, n;
    struct sockaddr_in seradd, cltadd;
    socklen_t len = sizeof(seradd);
    char sender[1024], reciever[1024], buffer[1024], msg[1024];

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = inet_addr("10.0.0.188");

    sersoc = socket(AF_INET, SOCK_DGRAM, 0);
    
    // Sent SMTP Request
    strcpy(buffer, "SMTP REQUEST");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&seradd, len);

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &len);
    buffer[n] = '\0';
    printf("\nSERVER : %s", buffer);



    // Sent HELO message
    strcpy(buffer, "HELO, This is CLIENT");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&seradd, len);

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &len);
    buffer[n] = '\0';
    printf("\nSERVER : %s", buffer);



    // Add MAIL FROM
    printf("\nEnter SENDER mail: ");
    fgets(sender, 1024, stdin);

    sendto(sersoc, sender, strlen(sender), 0, (struct sockaddr *)&seradd, len);

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &len);
    buffer[n] = '\0';
    printf("\nSERVER : %s", buffer);



    // Add RCPT TO
    printf("\nEnter RECIPIENT mail: ");
    fgets(reciever, 1024, stdin);

    sendto(sersoc, reciever, strlen(reciever), 0, (struct sockaddr *)&seradd, len);

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &len);
    buffer[n] = '\0';
    printf("\nSERVER : %s", buffer);

    printf("\nMAIL FROM: < %s >", sender);
    printf("\nRCPT TO: < %s >",reciever);

    strcpy(buffer, "DATA");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&seradd, len);

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &len);
    buffer[n] = '\0';
    printf("\nSERVER : %s", buffer);
    printf("\nMESSAGE: \n");

    while(1){
        fgets(buffer, sizeof(buffer), stdin);
        sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&seradd, len);
        if(strcmp(buffer, ".\n") == 0){
            break;
        }
        
    }

    strcpy(buffer, "QUIT");
    sendto(sersoc, buffer, strlen(buffer), 0, (struct sockaddr *)&seradd, len);

    n = recvfrom(sersoc, buffer, sizeof(buffer), 0, (struct sockaddr *)&seradd, &len);
    buffer[n] = '\0';
    printf("\nSERVER : %s\n", buffer);
}