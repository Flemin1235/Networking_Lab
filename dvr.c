#include<stdio.h>
#include<stdlib.h>

int n, costmat[10][10];

struct Router{
    int distance[10];
    int adjnodes[10];
} node[10];

void readCostMatrix(){
    printf("\nEnter the cost matrix: \n");

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%d", &costmat[i][j]);
            node[i].distance[j] = costmat[i][j];
            node[i].adjnodes[j] = j;
        }
    }
}
void displayTable(){

    for(int i=0; i < n; i++){
        printf("\nRouter: %d\n", i+1);

        for(int j=0; j < n; j++){
            printf("\nNode %d via Node %d Distance: %d", j + 1, node[i].adjnodes[j], node[i].distance[j]);
        }
    }
}


void calcRoutingTable(){
    for(int count = 0; count < n; count++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                for(int k = 0; k < n; k++){
                    if(costmat[i][k] + node[k].distance[j] < node[i].distance[j]){
                        node[i].distance[j] = costmat[i][k] + node[k].distance[j];
                        node[i].adjnodes[j] = k;
                    }
                }
            }
        }
    }
}


int main(){

    printf("\nEnter total routers: ");
    scanf("%d", &n);

    readCostMatrix();
    calcRoutingTable();
    displayTable();

}