#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<time.h>

int main(){
    int n;
    int bucket_cap, bucket_size, rate, packets[10];

    printf("\nEnter number of packets: ");
    scanf("%d", &n);

    printf("\nEnter bucket size: ");
    scanf("%d", &bucket_size);

    printf("\nEnter output rate: ");
    scanf("%d", &rate);


    printf("\nGenerated Packets:\n");
    sleep(2);
    for(int i = 0; i < n; i++){
        packets[i] = (rand() % 6 + 1) * 10;
        printf("\nPacket %d: %d bytes", i + 1, packets[i]);
    }

    for(int i = 0; i < n; i++){
        printf("\nIncoming packet: %d bytes", packets[i]);
        if(bucket_cap + packets[i] > bucket_size){
            printf("\nPacket cause overflow !! Rejecting");
            continue;
        }
        else{
            bucket_cap += packets[i];
        }

        sleep(10);

        if(bucket_cap > 0){
            int sent;
            if(bucket_cap <= rate){
                sent = bucket_cap;
            }
            else{
                sent = rate;
            }

            printf("\n%d byte data sent !!", sent);
            bucket_cap -= sent;
            printf("\nData remaining in bucket: %d bytes\n", bucket_cap);
        }

        
    }
}
