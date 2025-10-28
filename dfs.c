#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 1000
typedef int vertex;

/* Nodo de lista de adyacencia */
typedef struct node *link;
struct node {
    vertex w;
    link next;
};

/* Estructura del grafo */
typedef struct graph *Graph;
struct graph {
    int V;      // número de vértices
    int A;      // número de aristas
    link *adj;  // listas de adyacencia
};

/* Variables globales */
static int cnt;
static int indent;
int pre[MAXV];


link NEWnode(vertex w, link next) {
    link a = malloc(sizeof(*a));
    a->w = w;
    a->next = next;
    return a;
}

/* Inicializa un grafo con V vértices */
Graph GRAPHinit(int V) {
    Graph G = malloc(sizeof(*G));
    G->V = V;
    G->A = 0;
    G->adj = malloc(V * sizeof(link));
    for (vertex v = 0; v < V; ++v)
        G->adj[v] = NULL;
    return G;
}

/* Inserta una arista dirigida v->w (manteniendo orden) */
void GRAPHinsertArc(Graph G, vertex v, vertex w) {
    link new = NEWnode(w, NULL);
    if (G->adj[v] == NULL)
        G->adj[v] = new;
    else {
        link t = G->adj[v];
        while (t->next != NULL) t = t->next;
        t->next = new;
    }
    G->A++;
}

/* Inserta arista no dirigida (v-w y w-v) */
void GRAPHinsertEdge(Graph G, vertex v, vertex w) {
    GRAPHinsertArc(G, v, w);
    GRAPHinsertArc(G, w, v);
}

/* Imprime las listas de adyacencia */
void GRAPHshow(Graph G) {
    printf("Listas de adyacencia:\n");
    for (vertex v = 0; v < G->V; ++v) {
        printf("%d:", v);
        for (link a = G->adj[v]; a != NULL; a = a->next)
            printf(" %d", a->w);
        printf("\n");
    }
}


static void printIndent() {
    for (int i = 0; i < indent; i++)
        printf("  "); // sangría con dos espacios
}

static void dfsR(Graph G, vertex v) {
    printIndent();
    printf("%d dfsR(G,%d)\n", v, v);
    indent++;

    pre[v] = cnt++;
    for (link a = G->adj[v]; a != NULL; a = a->next) {
        vertex w = a->w;
        printIndent();
        printf("%d-%d", v, w);
        if (pre[w] == -1) {
            printf(" dfsR(G,%d)\n", w);
            dfsR(G, w);
        } else
            printf("\n");
    }

    indent--;
    printIndent();
    printf("%d\n", v);
}

void GRAPHdfs(Graph G) {
    cnt = 0;
    indent = 0;
    for (vertex v = 0; v < G->V; ++v)
        pre[v] = -1;
    for (vertex v = 0; v < G->V; ++v)
        if (pre[v] == -1)
            dfsR(G, v);
}


Graph GRAPHreadFromFile(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) { perror("No se pudo abrir el archivo"); exit(1); }

    int V;
    fscanf(f, "%d", &V);
    Graph G = GRAPHinit(V);

    int v, w;
    while (fscanf(f, "%d", &v) == 1) {
        char line[256];
        fgets(line, sizeof(line), f);
        char *token = strtok(line, " \t\n");
        while (token) {
            w = atoi(token);
            GRAPHinsertArc(G, v, w);
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(f);
    return G;
}


int main() {
    Graph G;
    /* EJercicio 1-2-3-4
    G = GRAPHinit(3);
    G = GRAPHinit(1);
    G = GRAPHinit(12);
    GRAPHinsertArc(G, 0, 1);
    GRAPHinsertArc(G, 0, 4);
    GRAPHinsertArc(G, 1, 2);
    GRAPHinsertArc(G, 1, 5);
    GRAPHinsertArc(G, 2, 3);
    GRAPHinsertArc(G, 3, 7);
    GRAPHinsertArc(G, 4, 8);
    GRAPHinsertArc(G, 5, 4);
    GRAPHinsertArc(G, 6, 5);
    GRAPHinsertArc(G, 6, 10);
    GRAPHinsertArc(G, 6, 2);
    GRAPHinsertArc(G, 7, 11);
    GRAPHinsertArc(G, 7, 6);
    GRAPHinsertArc(G, 8, 9);
    GRAPHinsertArc(G, 9, 5);
    GRAPHinsertArc(G, 9, 8);
    GRAPHinsertArc(G, 10, 9);
    GRAPHinsertArc(G, 11, 10);
    G = GRAPHinit(10);
    GRAPHinsertEdge(G, 3, 7);
    GRAPHinsertEdge(G, 1, 4);
    GRAPHinsertEdge(G, 7, 8);
    GRAPHinsertEdge(G, 0, 5);
    GRAPHinsertEdge(G, 5, 2);
    GRAPHinsertEdge(G, 3, 8);
    GRAPHinsertEdge(G, 2, 9);
    GRAPHinsertEdge(G, 0, 6);
    GRAPHinsertEdge(G, 4, 9);
    GRAPHinsertEdge(G, 2, 6);
    GRAPHinsertEdge(G, 6, 4);
    
    
    */
    G = GRAPHreadFromFile("grafo.txt");

    // Muestra las listas de adyacencia
    GRAPHshow(G);

    // Ejecuta DFS con rastreo
    printf("\nRastreo de GRAPHdfs(G):\n");
    GRAPHdfs(G);

    // Imprime el vector pre final
    printf("\nVector pre[] final:\n");
    for (int v = 0; v < G->V; v++)
        printf("pre[%d] = %d\n", v, pre[v]);

    return 0;
}
