#include <stdio.h>
#include <stdlib.h>

#define MAXV 20

typedef struct node *link;
struct node {
    int w;
    link next;
};

typedef struct graph {
    int V;
    link *adj;
} *Graph;

int pre[MAXV];
int cnt = 0;


link NEW(int w, link next) {
    link x = malloc(sizeof *x);
    x->w = w;
    x->next = next;
    return x;
}

Graph GRAPHinit(int V) {
    Graph G = malloc(sizeof *G);
    G->V = V;
    G->adj = malloc(V * sizeof(link));
    for (int v = 0; v < V; v++)
        G->adj[v] = NULL;
    return G;
}

void GRAPHinsertE(Graph G, int v, int w) {
    G->adj[v] = NEW(w, G->adj[v]);
}

typedef struct {
    int data[MAXV];
    int top;
} Stack;

void push(Stack *S, int v) { S->data[++S->top] = v; }
int pop(Stack *S) { return S->data[S->top--]; }
int empty(Stack *S) { return S->top == -1; }

void dfsIterative(Graph G, int v) {
    Stack S;
    S.top = -1;
    pre[v] = cnt++;
    push(&S, v);
    while (!empty(&S)) {
        int x = S.data[S.top];
        link a;

        for (a = G->adj[x]; a != NULL; a = a->next) {
            int w = a->w;
            if (pre[w] == -1) {
                pre[w] = cnt++;
                push(&S, w);
                break; 
            }
        }
        if (a == NULL)
            pop(&S); 
    }
}


int main() {
    Graph G = GRAPHinit(6);

    GRAPHinsertE(G, 0, 4);
    GRAPHinsertE(G, 0, 1);
    GRAPHinsertE(G, 1, 5);
    GRAPHinsertE(G, 1, 2);
    GRAPHinsertE(G, 2, 3);
    GRAPHinsertE(G, 4, 5);

    for (int i = 0; i < G->V; i++)
        pre[i] = -1;

    for (int v = 0; v < G->V; v++)
        if (pre[v] == -1)
            dfsIterative(G, v);

    printf("Orden de visita (pre):\n");
    for (int i = 0; i < G->V; i++)
        printf("Vértice %d → pre = %d\n", i, pre[i]);

    return 0;
}
