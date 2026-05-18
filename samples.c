#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>

FILE *s, *d;

int main(){
    int port = 8000, sersoc, cltsoc;
    struct sockaddr_in seradd, cltadd;
    socklen_t clen = sizeof(cltadd), slen = sizeof(seradd);

    sersoc = socket(AF_INET, SOCK_STREAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(bind(sersoc, (struct sockaddr *)&seradd, slen) != -1){
        printf("\nSocket Binded");
        listen(sersoc, 5);
    }

    cltsoc = accept(sersoc, (struct sockaddr *)&cltadd, &clen);

    char sname[100], dname[100], msg[1024], con[4096] = "";

    recv(cltsoc, sname, sizeof(sname), 0);
    recv(cltsoc, dname, sizeof(dname), 0);

    s = fopen(sname,"r");
    d = fopen(dname, "w");

    int n;
    while(fgets(msg, sizeof(msg), s) != NULL){
        fwrite(msg, sizeof(char), strlen(msg), d);
        strcat(con, msg);
    }

    send(cltsoc, con, sizeof(con), 0);
    
    send(cltsoc, "Transfer Complete", sizeof("Transfer Complete"), 0);


    fclose(s);
    fclose(d);
    close(sersoc);
    close(sersoc);

}