#include<stdio.h>
#include<stdlib.h>

#define INF 999

void printparent(int parent[], int j){
    if(parent[j] == -1){
        return ;
    }
    printparent(parent, parent[j]);
    printf(" --> %d", j);
    
}
int main(){

    int n, u, v, i, j, m, min, src;
    int costmat[10][10], distance[10], visited[10], parent[10];
    printf("\nEnter total nodes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++){
        visited[i] = 0;
        for(j = 0; j < n; j++){
            scanf("%d", &costmat[i][j]);
        }
    }

    printf("\nEnter source node: ");
    scanf("%d", &src);

    visited[src] = 1;
    distance[src] = 0;
    parent[src] = -1;
    for(i = 0; i < n; i++){
        distance[i] = costmat[src][i];
    }

    for(i = 1; i < n; i++){
        min = INF;
        for(j = 0; j < n; j++){
            if(!visited[j] && distance[j] < min){
                min = distance[j];
                u = j;
            }
        }

        visited[u] = 1;

        for(v = 0; v < n; v++){
            if(!visited[v] && distance[u] + costmat[u][v] < distance[v]){
                distance[v] = distance[u] + costmat[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\n Dijkstra Algorithm Result: ");

    for(i = 0; i < n; i++){
        printf("\nNode %d : %d", i + 1, distance[i]);

        printf("\nPath: %d", src);
        printparent(parent, i);
        printf("\n");
    }
    

}