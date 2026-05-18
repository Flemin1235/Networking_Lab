#include<stdio.h>


int costmat[10][10];

struct Router{
    int dist[10];
    int adjn[10];
} node[10];

void readCostMatrix(int n){
    printf("\nEnter cost matrix: \n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            scanf("%d", &costmat[i][j]);
            node[i].dist[j] = costmat[i][j];
            node[i].adjn[j] = j;
        }
    }
}

void displayTable(int n){
    for(int i = 0; i < n; i++){
        printf("\nRouter %d:\n", i + 1);
        for(int j = 0; j < n; j++){
            printf("\nNode %d, via Node %d --> %d", j + 1, node[i].dist[j], node[i].adjn[j] + 1);
        }
    }
}

void calcRouterTable(int n){
    for(int count  = 0; count < n; count++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                for(int k = 0; k < n; k++){
                    if(costmat[i][k] + node[k].dist[j] < node[i].dist[j]){
                        node[i].dist[j] = costmat[i][k] + node[k].dist[j];
                        node[i].adjn[j] = k;
                    }
                }   
            }
        }
    }
}

int main(){
    int n;
    printf("\nEnter total nodes: ");
    scanf("%d", &n);

    readCostMatrix(n);
    calcRouterTable(n);
    displayTable(n);

}