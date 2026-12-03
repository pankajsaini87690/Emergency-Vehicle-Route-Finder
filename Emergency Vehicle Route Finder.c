
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10
#define NAME_SIZE 50

// Safe integer input
int getInteger(const char *message) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return -1;
        }

        value = strtol(input, &end, 10);

        if (end == input) {
            printf("Invalid input! Enter an integer.\n");
            continue;
        }

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r') {
            end++;
        }

        if (*end != '\0') {
            printf("Invalid input! Enter an integer.\n");
            continue;
        }

        return (int)value;
    }
}

// Graph structure
struct Graph {
    int vertices;
    int adj[MAX][MAX];
    char location[MAX][NAME_SIZE];
};

// Queue structure
struct Queue {
    int items[MAX];
    int front;
    int rear;
};

// Initialize Queue
void initQueue(struct Queue *q) {
    q->front = 0;
    q->rear = -1;
}

bool isEmpty(struct Queue *q) {
    return q->front > q->rear;
}

// Insert into Queue
void enqueue(struct Queue *q, int value) {
    if (q->rear < MAX - 1) {
        q->items[++q->rear] = value;
    }
}

// Remove from Queue
int dequeue(struct Queue *q) {
    if (isEmpty(q)) {
        return -1;
    }

    return q->items[q->front++];
}

// Initialize Graph
void initGraph(struct Graph *g, int vertices) {
    g->vertices = vertices;

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            g->adj[i][j] = 0;
        }
    }
}

// Add Road
void addRoad(struct Graph *g, int src, int dest) {
    g->adj[src][dest] = 1;
    g->adj[dest][src] = 1;
}

// BFS
void BFS(struct Graph *g, int start, int target) {
    bool visited[MAX] = {false};
    int parent[MAX];

    for (int i = 0; i < g->vertices; i++) {
        parent[i] = -1;
    }

    struct Queue q;
    initQueue(&q);

    visited[start] = true;
    enqueue(&q, start);

    bool found = false;

    while (!isEmpty(&q)) {
        int current = dequeue(&q);

        if (current == target) {
            found = true;
            break;
        }

        for (int i = 0; i < g->vertices; i++) {
            if (g->adj[current][i] == 1 &&
                !visited[i]) {

                visited[i] = true;
                parent[i] = current;
                enqueue(&q, i);
            }
        }
    }

    if (found) {
        int path[MAX];
        int count = 0;
        int current = target;

        while (current != -1) {
            path[count++] = current;
            current = parent[current];
        }

        printf("\nBFS - Shortest Route:\n");

        for (int i = count - 1; i >= 0; i--) {
            printf("%s", g->location[path[i]]);

            if (i > 0) {
                printf(" -> ");
            }
        }

        printf("\nTotal Stops: %d\n", count - 1);
    } else {
        printf("\nBFS: No route found!\n");
    }
}

// DFS Helper
bool DFSHelper(struct Graph *g, int current,
               int target, bool visited[],
               int path[], int *pathIndex) {

    visited[current] = true;
    path[(*pathIndex)++] = current;

    if (current == target) {
        return true;
    }

    for (int i = 0; i < g->vertices; i++) {
        if (g->adj[current][i] == 1 &&
            !visited[i]) {

            if (DFSHelper(g, i, target,
                          visited, path, pathIndex)) {
                return true;
            }
        }
    }

    (*pathIndex)--;
    return false;
}

// DFS
void DFS(struct Graph *g, int start, int target) {
    bool visited[MAX] = {false};
    int path[MAX];
    int pathIndex = 0;

    if (DFSHelper(g, start, target,
                  visited, path, &pathIndex)) {

        printf("\nDFS - Available Route:\n");

        for (int i = 0; i < pathIndex; i++) {
            printf("%s", g->location[path[i]]);

            if (i < pathIndex - 1) {
                printf(" -> ");
            }
        }

        printf("\n");
    } else {
        printf("\nDFS: No route found!\n");
    }
}

// Main
int main() {
    struct Graph city;

    int vertices, roads;
    int start, target;

    printf("====================================\n");
    printf(" EMERGENCY VEHICLE ROUTE FINDER\n");
    printf("====================================\n");

    // Number of locations
    while (1) {
        vertices = getInteger(
            "\nEnter number of locations (1-10): ");

        if (vertices >= 1 && vertices <= MAX) {
            break;
        }

        printf("Invalid number of locations!\n");
    }

    initGraph(&city, vertices);

    // Location names
    printf("\nEnter location names:\n");

    for (int i = 0; i < vertices; i++) {
        printf("Location %d: ", i);

        fgets(city.location[i], NAME_SIZE, stdin);

        city.location[i][strcspn(
            city.location[i], "\n")] = '\0';
    }

    // Display locations
    printf("\nAvailable Locations:\n");

    for (int i = 0; i < vertices; i++) {
        printf("%d - %s\n", i, city.location[i]);
    }

    // Number of roads
    while (1) {
        roads = getInteger("\nEnter number of roads: ");

        if (roads >= 0 &&
            roads <= vertices * (vertices - 1) / 2) {
            break;
        }

        printf("Invalid number of roads!\n");
    }

    // Road connections
    printf("\nEnter road connections using location numbers.\n");

    for (int i = 0; i < roads; i++) {
        int src, dest;

        while (1) {
            printf("Road %d\n", i + 1);

            src = getInteger("Source location number: ");
            dest = getInteger("Destination location number: ");

            if (src < 0 || dest < 0 ||
                src >= vertices || dest >= vertices ||
                src == dest) {

                printf("Invalid connection! Try again.\n");
                continue;
            }

            addRoad(&city, src, dest);
            break;
        }
    }

    // Starting location
    while (1) {
        start = getInteger(
            "\nEnter starting location number: ");

        if (start >= 0 && start < vertices) {
            break;
        }

        printf("Invalid location number!\n");
    }

    // Emergency destination
    while (1) {
        target = getInteger(
            "Enter emergency destination number: ");

        if (target >= 0 && target < vertices) {
            break;
        }

        printf("Invalid location number!\n");
    }

    printf("\n====================================\n");
    printf(" EMERGENCY ROUTE RESULTS\n");
    printf("====================================\n");

    BFS(&city, start, target);
    DFS(&city, start, target);

    return 0;
}
