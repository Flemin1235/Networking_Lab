#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>


int main(){
    int port = 8000, sersoc, cltsoc;
    struct sockaddr_in seradd, cltadd;
    socklen_t clen = sizeof(cltadd), slen = sizeof(seradd);

    sersoc = socket(AF_INET, SOCK_STREAM, 0);

    
    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sersoc, (struct sockaddr *)&seradd, slen) != -1){
        printf("\nSocket Binded");
    }



    char sname[100], dname[100], con[4096];


    printf("\nEnter source file: ");
    scanf("%s", sname);
    send(sersoc, sname, sizeof(sname), 0);

    printf("\nEnter destination file: ");
    scanf("%s", dname);
    send(sersoc, dname, sizeof(dname), 0);

    recv(sersoc, con, sizeof(con), 0);
    printf("\nFile contents: \n%s", con);

    recv(sersoc, con, sizeof(con), 0);
    printf("\nServer: %s", con);

    close(sersoc);


}