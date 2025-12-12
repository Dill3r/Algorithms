#include <stdio.h>
#include <stdlib.h>

#define INF 1000000
#define MAXV 100

typedef struct Node {
    int v;
    int w;
    struct Node* next;
} Node;

Node* graph[MAXV]; 
int matrix[MAXV][MAXV];
int V, E;

void initGraph() {
    for(int i = 0; i < MAXV; i++){
        graph[i] = NULL;
        for(int j = 0; j < MAXV; j++)
            matrix[i][j] = INF;
    }
}

void addEdge(int u, int v, int w) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->v = v;
    n->w = w;
    n->next = graph[u];
    graph[u] = n;

    matrix[u][v] = w;
}

void printAdjMatrix() {
    printf("\nМатрица смежности:\n    ");
    for(int i=1;i<=V;i++) printf("%3d", i);
    printf("\n");

    for(int i=1;i<=V;i++){
        printf("%3d ", i);
        for(int j=1;j<=V;j++){
            if(matrix[i][j] == INF) printf("  -");
            else printf("%3d", matrix[i][j]);
        }
        printf("\n");
    }
}

void printPath(int prev[], int start, int finish) {
    if(finish == -1) return;
    if(finish != start) printPath(prev, start, prev[finish]);
    printf("%d ", finish);
}

void dijkstra(int start, int finish) {
    int dist[MAXV], visited[MAXV], prev[MAXV];

    for(int i=1;i<=V;i++){
        dist[i]=INF;
        visited[i]=0;
        prev[i]=-1;
    }
    dist[start]=0;

    for(int i=1;i<=V;i++){
        int u=-1;
        for(int j=1;j<=V;j++)
            if(!visited[j] && (u==-1 || dist[j] < dist[u])) u = j;

        if(dist[u] == INF) break;
        visited[u]=1;

        Node* cur = graph[u];
        while(cur){
            int v = cur->v;
            if(dist[u] + cur->w < dist[v]){
                dist[v] = dist[u] + cur->w;
                prev[v] = u;
            }
            cur = cur->next;
        }
    }

    printf("\n[Дейкстра] Кратчайшее расстояние: %d\n", dist[finish]);
    printf("Путь: ");
    printPath(prev, start, finish);
    printf("\n");
}

void bellmanFord(int start, int finish) {
    int dist[MAXV], prev[MAXV];

    for(int i=1;i<=V;i++){
        dist[i]=INF;
        prev[i]=-1;
    }
    dist[start]=0;

    for(int i=1;i<=V-1;i++){
        for(int u=1;u<=V;u++){
            Node* cur=graph[u];
            while(cur){
                int v=cur->v;
                if(dist[u]!=INF && dist[u]+cur->w < dist[v]){
                    dist[v]=dist[u]+cur->w;
                    prev[v]=u;
                }
                cur=cur->next;
            }
        }
    }

    printf("\n[Беллман–Форд] Кратчайшее расстояние: %d\n", dist[finish]);
    printf("Путь: ");
    printPath(prev, start, finish);
    printf("\n");
}

int main() {
    initGraph();

    FILE* f = fopen("graph.txt", "r");
    if(!f){
        printf("Ошибка: файл 'graph.txt' не найден!\n");
        return 1;
    }

    fscanf(f, "%d %d", &V, &E);

    for(int i=0; i<E; i++){
        int u, v, w;
        fscanf(f, "%d %d %d", &u, &v, &w);
        addEdge(u, v, w);
    }
    fclose(f);

    int start = 2, finish = 9;
    int choice;

    printAdjMatrix();

    printf("\nАлгоритмы поиска пути:\n");
    printf("1 — Дейкстра\n");
    printf("2 — Беллман–Форд\n");
    printf("Выбор: ");
    scanf("%d", &choice);

    if(choice == 1) 
        dijkstra(start, finish);
    else 
        bellmanFord(start, finish);

    return 0;
}

