#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<string.h>
#include<unistd.h>

int isprime(int n){
    int c = 0;
    for(int i = 1; i <= n; i++){
        if  (n % i == 0){
            c += 1;
        }
    }
    return (c == 2);
}

int main(){

    int port = 8000, servsoc, cltsoc, n;
    struct sockaddr_in  servadd, cltadd;
    socklen_t len = sizeof(cltadd);

    servsoc = socket(AF_INET, SOCK_STREAM, 0);

    
    servadd.sin_family = AF_INET;
    servadd.sin_port = htons(port);
    servadd.sin_addr.s_addr = INADDR_ANY;

    if(bind(servsoc, (struct sockaddr *)&servadd, sizeof(servadd)) != -1){
        printf("\nSocket Binded!!");
        listen(servsoc, 5);
    }
    else{
        return 0;
    }

    cltsoc = accept(servsoc, (struct sockaddr *)&cltadd, &len);

    if(cltsoc != -1){
        printf("\nConnection established!!");
    }
    else{
        return 0;
    }

    while(1){
        read(cltsoc, &n, sizeof(n));

        if (n == 0){
            printf("\nConnection Terminated!!\n");
            break;
        } 

        if(!isprime(n)){
            write(cltsoc,"The number is not prime !!", sizeof("The number is not prime !!"));
        }
        else{
            write(cltsoc,"The number is prime !!", sizeof("The number is prime !!"));
        }
    }

    close(servsoc);
    close(cltsoc);

}