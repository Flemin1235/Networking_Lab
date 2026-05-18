#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>

int main(){
    int port = 8000, sersoc, cltsoc, n;
    struct sockaddr_in servadd, cltadd;
    char msg[1024], sender[1024], reciever[1024], fullmsg[4096] = "";
    socklen_t clen = sizeof(cltadd), slen = sizeof(servadd);

    sersoc = socket(AF_INET, SOCK_DGRAM, 0);

    servadd.sin_family = AF_INET;
    servadd.sin_port = htons(port);
    servadd.sin_addr.s_addr = INADDR_ANY;

    bind(sersoc, (struct sockaddr *)&servadd, slen);

    /*Recieve Request*/
    n = recvfrom(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, &clen);
    msg[n] = '\n';
    printf("\nClient: %s", msg);
    strcpy(msg, "220 SMTP SERVER READY!!\n");
    sendto(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, clen);

    /*HELO*/
    n = recvfrom(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, &clen);
    msg[n] = '\n';
    printf("\nClient: %s", msg);
    strcpy(msg, "250 HELO THIS IS SERVER !!\n");
    sendto(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, clen);

    /*MAIL FROM*/
    n = recvfrom(sersoc, sender, sizeof(sender), 0, (struct sockaddr *)&cltadd, &clen);
    sender[n] = '\n';
    printf("\nClient: %s",sender);
    strcpy(msg, "250 SENDER OK !!\n");
    sendto(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, clen);

    /*RCPT TO*/
    n = recvfrom(sersoc, reciever, sizeof(reciever), 0, (struct sockaddr *)&cltadd, &clen);
    reciever[n] = '\n';
    printf("\nClient: %s",reciever);
    strcpy(msg, "250 RECEIVER OK !!\n");
    sendto(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, clen);

    /*DATA*/
    n = recvfrom(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, &clen);
    msg[n] = '\n';
    printf("\nClient: %s", msg);

    if(strcmp(msg, "DATA") == 0){
        
        strcpy(msg, "354 ENTER THE MESSAGE DESCRIPTION: \n");
        sendto(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, clen);

        while(1){
            n = recvfrom(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, &clen);
            msg[n] = '\n';
            if(strcmp(msg, ".\n") == 0){
                break;
            }
            strcat(fullmsg, msg);
        }
    }

    printf("\nMAILFROM:<%s>", sender);
    printf("\nRCPTFROM:<%s>", reciever);
    printf("\nDESCRIPTION: \n%s", fullmsg);


    n = recvfrom(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, &clen);
    msg[n] = '\n';
    printf("\nClient: %s", msg);

    if(strcmp(msg, "QUIT") == 0){
        strcpy(msg, "221 CONNECTION CLOSED !!\n");
        sendto(sersoc, msg, sizeof(msg), 0, (struct sockaddr *)&cltadd, clen);
    }
    

    close(sersoc);
    


}