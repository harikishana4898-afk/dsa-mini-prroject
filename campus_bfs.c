/*
 * Program: Shortest Path Finding in a Campus Network Using BFS
 * Course: Data Structures & Applications (II Year B.E. - CSE)
 * Student: Harikishan A (USN: 1MV25CS072)
 * Institution: Sir M. Visvesvaraya Institute of Technology, Bengaluru
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 20
#define INF -1

/* Structure for an adjacency list node */
typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

/* Structure for the Campus Graph */
typedef struct Graph {
    int numVertices;
    char names[MAX_NODES][40];
    Node *adjLists[MAX_NODES];
} Graph;

/* Simple array-based Queue for BFS */
typedef struct Queue {
    int items[MAX_NODES];
    int front;
    int rear;
} Queue;

/* Queue operations */
void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(Queue *q) {
    return (q->front == -1 || q->front > q->rear);
}

void enqueue(Queue *q, int value) {
    if (q->rear == MAX_NODES - 1) {
        return;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->items[++(q->rear)] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        return -1;
    }
    int item = q->items[(q->front)++];
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return item;
}

/* Create a new adjacency list node */
Node *createNode(int v) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

/* Initialize the graph with campus building names */
void initGraph(Graph *g, int vertices) {
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        g->adjLists[i] = NULL;
    }
}

/* Add an undirected walkway (edge) between two buildings */
void addEdge(Graph *g, int src, int dest) {
    Node *newNode = createNode(dest);
    newNode->next = g->adjLists[src];
    g->adjLists[src] = newNode;

    newNode = createNode(src);
    newNode->next = g->adjLists[dest];
    g->adjLists[dest] = newNode;
}

/* Load the default Sir MVIT campus network */
void buildCampusNetwork(Graph *g) {
    const char *buildings[9] = {
        "Main Gate",
        "Admin Block",
        "CSE Block",
        "Mechanical Block",
        "Central Library",
        "Canteen",
        "Auditorium",
        "Sports Ground",
        "Hostel Block"
    };

    initGraph(g, 9);
    for (int i = 0; i < 9; i++) {
        strcpy(g->names[i], buildings[i]);
    }

    /* Undirected walkways connecting campus locations (13 edges) */
    addEdge(g, 0, 1); /* Main Gate <-> Admin Block */
    addEdge(g, 0, 5); /* Main Gate <-> Canteen */
    addEdge(g, 1, 2); /* Admin Block <-> CSE Block */
    addEdge(g, 1, 4); /* Admin Block <-> Central Library */
    addEdge(g, 2, 3); /* CSE Block <-> Mechanical Block */
    addEdge(g, 2, 4); /* CSE Block <-> Central Library */
    addEdge(g, 2, 6); /* CSE Block <-> Auditorium */
    addEdge(g, 3, 7); /* Mechanical Block <-> Sports Ground */
    addEdge(g, 4, 5); /* Central Library <-> Canteen */
    addEdge(g, 4, 6); /* Central Library <-> Auditorium */
    addEdge(g, 5, 7); /* Canteen <-> Sports Ground */
    addEdge(g, 6, 8); /* Auditorium <-> Hostel Block */
    addEdge(g, 7, 8); /* Sports Ground <-> Hostel Block */
}

/* Display all campus locations and their direct walkways */
void displayCampusMap(Graph *g) {
    printf("\n--- Campus Locations & Direct Walkways ---\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("[%d] %-17s -> ", i, g->names[i]);
        Node *temp = g->adjLists[i];
        while (temp != NULL) {
            printf("%s (%d)", g->names[temp->vertex], temp->vertex);
            if (temp->next != NULL) {
                printf(", ");
            }
            temp = temp->next;
        }
        printf("\n");
    }
}

/* Display numbered list of buildings */
void displayLocations(Graph *g) {
    printf("\nCampus Locations:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("  %d. %s\n", i, g->names[i]);
    }
}

/* Run BFS from startVertex to compute shortest distances and parents */
void runBFS(Graph *g, int startVertex, int dist[], int parent[]) {
    int visited[MAX_NODES] = {0};
    Queue q;
    initQueue(&q);

    for (int i = 0; i < g->numVertices; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    visited[startVertex] = 1;
    dist[startVertex] = 0;
    enqueue(&q, startVertex);

    while (!isEmpty(&q)) {
        int current = dequeue(&q);
        Node *temp = g->adjLists[current];

        while (temp != NULL) {
            int neighbor = temp->vertex;
            if (!visited[neighbor]) {
                visited[neighbor] = 1;
                dist[neighbor] = dist[current] + 1;
                parent[neighbor] = current;
                enqueue(&q, neighbor);
            }
            temp = temp->next;
        }
    }
}

/* Find and print the shortest path between src and dest */
void findShortestPath(Graph *g, int src, int dest) {
    if (src < 0 || src >= g->numVertices || dest < 0 || dest >= g->numVertices) {
        printf("Invalid building index! Please enter values between 0 and %d.\n",
               g->numVertices - 1);
        return;
    }

    int dist[MAX_NODES], parent[MAX_NODES];
    runBFS(g, src, dist, parent);

    if (dist[dest] == INF) {
        printf("\nNo path exists between %s and %s.\n", g->names[src], g->names[dest]);
        return;
    }

    /* Reconstruct path from dest back to src */
    int path[MAX_NODES];
    int pathLen = 0;
    int crawl = dest;
    while (crawl != -1) {
        path[pathLen++] = crawl;
        crawl = parent[crawl];
    }

    printf("\n--- Shortest Path Result (BFS) ---\n");
    printf("Source      : %s (%d)\n", g->names[src], src);
    printf("Destination : %s (%d)\n", g->names[dest], dest);
    printf("Total Hops  : %d\n", dist[dest]);
    printf("Route       : ");
    for (int i = pathLen - 1; i >= 0; i--) {
        printf("%s", g->names[path[i]]);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf("\n");
}

/* Display shortest hop count from a source building to every other building */
void displayAllDistances(Graph *g, int src) {
    if (src < 0 || src >= g->numVertices) {
        printf("Invalid building index!\n");
        return;
    }

    int dist[MAX_NODES], parent[MAX_NODES];
    runBFS(g, src, dist, parent);

    printf("\n--- Shortest Hop Distances from %s ---\n", g->names[src]);
    printf("%-5s %-20s %-10s %-20s\n", "ID", "Destination", "Hops", "Previous Node");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < g->numVertices; i++) {
        if (dist[i] == INF) {
            printf("%-5d %-20s %-10s %-20s\n", i, g->names[i], "Unreachable", "-");
        } else {
            const char *prevName = (parent[i] == -1) ? "Start" : g->names[parent[i]];
            printf("%-5d %-20s %-10d %-20s\n", i, g->names[i], dist[i], prevName);
        }
    }
}

/* Free dynamically allocated adjacency lists */
void freeGraph(Graph *g) {
    for (int i = 0; i < g->numVertices; i++) {
        Node *curr = g->adjLists[i];
        while (curr != NULL) {
            Node *next = curr->next;
            free(curr);
            curr = next;
        }
    }
}

int main(void) {
    Graph campus;
    buildCampusNetwork(&campus);

    int choice, src, dest;

    printf("==================================================\n");
    printf("   CAMPUS SHORTEST PATH FINDER USING BFS (C)\n");
    printf("==================================================\n");

    while (1) {
        printf("\nMenu:\n");
        printf("  1. Display Campus Map & Direct Walkways\n");
        printf("  2. Find Shortest Path Between Two Buildings\n");
        printf("  3. Show Shortest Distances from a Building\n");
        printf("  4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                displayCampusMap(&campus);
                break;
            case 2:
                displayLocations(&campus);
                printf("Enter Source ID (0-%d): ", campus.numVertices - 1);
                scanf("%d", &src);
                printf("Enter Destination ID (0-%d): ", campus.numVertices - 1);
                scanf("%d", &dest);
                findShortestPath(&campus, src, dest);
                break;
            case 3:
                displayLocations(&campus);
                printf("Enter Source ID (0-%d): ", campus.numVertices - 1);
                scanf("%d", &src);
                displayAllDistances(&campus, src);
                break;
            case 4:
                printf("Exiting Campus Shortest Path Finder. Goodbye!\n");
                freeGraph(&campus);
                return 0;
            default:
                printf("Invalid choice! Please select 1 to 4.\n");
        }
    }

    freeGraph(&campus);
    return 0;
}
