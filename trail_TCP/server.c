#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>

int main(){
    int sersoc, cltsoc, port = 8000;
    struct sockaddr_in seradd, cltadd;
    socklen_t len = sizeof(cltadd);
    char msg[1000];

    sersoc = socket(AF_INET, SOCK_STREAM, 0);

    seradd.sin_family = AF_INET;
    seradd.sin_port = htons(port);
    seradd.sin_addr.s_addr = INADDR_ANY;

    if(bind(sersoc, (struct sockaddr *)&seradd, sizeof(seradd)) != -1){
        printf("\nSocket Binded!!");
    }
    else{
        printf("\nBind Failed!!");
        return 0;
    }

    listen(sersoc, 5);

    cltsoc = accept(sersoc, (struct sockaddr *)&cltadd, &len);
    if(cltsoc != -1){
        printf("\nConnection OK!!");
    }


    // read paragraph from client

    read(cltsoc, &msg, sizeof(msg));
    
    int i = 0, n = strlen(msg);

    while (i < n){
        if( msg[i] == 'A' || msg[i] == 'E' || msg[i] == 'I' || msg[i] == 'O' || msg[i] == 'U' || msg[i] == 'a' || msg[i] == 'e' || msg[i] == 'i' || msg[i] == 'o' || msg[i] == 'u' ){
           for(int j = i; j < n - 1; j++){
            msg[j] = msg[j + 1];
           }
           msg[n - 1] = '\0';
        }
        else{
            i++;
        }
    }

    write(cltsoc, &msg, sizeof(msg));
    printf("\nTerminated!!");

    return 0;

}