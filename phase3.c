#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include "phase3.h"

#define ROWS 12
#define COLUMNS 8
#define TOTAL_NODES (ROWS * COLUMNS)

/* These values must match the nodeType values used in Phase 2. */
#define EMPTY -1
#define ENEMY 0
#define MYSTERY 1
#define TREASURE 2
#define REST 3
#define MERCHANT 4

#define MOST_TREASURE 1
#define MOST_MYSTERY 2
#define SAFEST_ROUTE 3
#define MOST_DANGEROUS 4

typedef struct
{
    int path[ROWS];
    int length;
} PathState;

typedef struct
{
    int path[ROWS];
    int length;
    int treasureCount;
    int mysteryCount;
    int enemyCount;
    int found;
    int error;
} BestRoute;

/* Return the node type as text for the route display. */
const char *getTypeName(int type)
{
    switch (type)
    {
        case ENEMY: return "Enemy";
        case MYSTERY: return "Mystery";
        case TREASURE: return "Treasure";
        case REST: return "Rest";
        case MERCHANT: return "Merchant";
        default: return "Empty";
    }
}

/* Clear the result before starting a new search. */
void initializeBestRoute(BestRoute *best)
{
    best->length = 0;
    best->treasureCount = 0;
    best->mysteryCount = 0;
    best->enemyCount = 0;
    best->found = 0;
    best->error = 0;
}

/* Count the three node types used by the route objectives. */
void countNodes(int path[], int length, int nodeTypes[],
                int *treasures, int *mysteries, int *enemies)
{
    int i;

    *treasures = 0;
    *mysteries = 0;
    *enemies = 0;

    for (i = 0; i < length; i++)
    {
        if (nodeTypes[path[i]] == TREASURE)
            (*treasures)++;
        else if (nodeTypes[path[i]] == MYSTERY)
            (*mysteries)++;
        else if (nodeTypes[path[i]] == ENEMY)
            (*enemies)++;
    }
}

/* Check whether a completed route improves the current result. */
int isBetterRoute(int treasures, int mysteries, int enemies,
                  BestRoute *best, int objective)
{
    if (!best->found)
        return 1;

    if (objective == MOST_TREASURE)
        return treasures > best->treasureCount;

    if (objective == MOST_MYSTERY)
        return mysteries > best->mysteryCount;

    if (objective == SAFEST_ROUTE)
        return enemies < best->enemyCount;

    if (objective == MOST_DANGEROUS)
        return enemies > best->enemyCount;

    return 0;
}

/* Save a route only when it is better for the selected objective. */
void saveRoute(int path[], int length, int nodeTypes[],
               BestRoute *best, int objective)
{
    int treasures, mysteries, enemies;
    int i;

    countNodes(path, length, nodeTypes,
               &treasures, &mysteries, &enemies);

    if (isBetterRoute(treasures, mysteries, enemies, best, objective))
    {
        best->length = length;
        best->treasureCount = treasures;
        best->mysteryCount = mysteries;
        best->enemyCount = enemies;
        best->found = 1;

        for (i = 0; i < length; i++)
            best->path[i] = path[i];
    }
}

/* Add one partial route to the BFS queue, expanding it when needed. */
int enqueuePath(PathState **queue, int *rear, int *capacity,
                PathState *newPath)
{
    PathState *largerQueue;
    int newCapacity;

    if (*rear == *capacity)
    {
        if (*capacity > INT_MAX / 2)
            return 0;

        newCapacity = (*capacity) * 2;
        largerQueue = (PathState *)realloc(
            *queue, (size_t)newCapacity * sizeof(PathState));

        if (largerQueue == NULL)
            return 0;

        *queue = largerQueue;
        *capacity = newCapacity;
    }

    (*queue)[*rear] = *newPath;
    (*rear)++;

    return 1;
}

/*
   BFS explores partial routes in queue order.
   Every queued item stores the complete path taken so far.
   Since the map has 12 rows, a valid route has at most 12 nodes.
*/
void breadthFirstSearch(int adjacencyMatrix[TOTAL_NODES][TOTAL_NODES],
                        int nodeTypes[], int objective, BestRoute *best)
{
    PathState *queue;
    int front = 0, rear = 0;
    int capacity = 128;
    int start, next, i;
    int currentNode, currentRow;
    PathState newPath;
    PathState current;

    queue = (PathState *)malloc((size_t)capacity * sizeof(PathState));

    if (queue == NULL)
    {
        best->error = 1;
        return;
    }

    /* Begin from every active node in the first row. */
    for (start = 0; start < COLUMNS; start++)
    {
        if (nodeTypes[start] != EMPTY)
        {
            newPath.path[0] = start;
            newPath.length = 1;

            if (!enqueuePath(&queue, &rear, &capacity, &newPath))
            {
                free(queue);
                best->error = 1;
                return;
            }
        }
    }

    while (front < rear)
    {
        current = queue[front++];

        currentNode = current.path[current.length - 1];
        currentRow = currentNode / COLUMNS;

        /* A route is complete when it reaches the last row. */
        if (currentRow == ROWS - 1)
            saveRoute(current.path, current.length, nodeTypes, best, objective);
    
        else
        {
            /*
               Only inspect nodes in the next row.
               Phase 2 creates directed edges between consecutive rows.
            */
            for (next = (currentRow + 1) * COLUMNS;
                 next < (currentRow + 2) * COLUMNS; next++)
            {
                if (adjacencyMatrix[currentNode][next] == 1 &&
                    nodeTypes[next] != EMPTY &&
                    current.length < ROWS)
                {
                    newPath.length = current.length + 1;

                    for (i = 0; i < current.length; i++)
                        newPath.path[i] = current.path[i];

                    newPath.path[current.length] = next;

                    if (!enqueuePath(&queue, &rear, &capacity, &newPath))
                    {
                        free(queue);
                        best->error = 1;
                        return;
                    }
                }
            }
        }
    }

    free(queue);
}

/* DFS follows one route as far as possible before trying another route. */
void depthFirstVisit(int currentNode,
                     int adjacencyMatrix[TOTAL_NODES][TOTAL_NODES],
                     int nodeTypes[], int path[], int length,
                     int objective, BestRoute *best)
{
    int next;
    int currentRow = currentNode / COLUMNS;

    path[length - 1] = currentNode;

    if (currentRow == ROWS - 1)
        saveRoute(path, length, nodeTypes, best, objective);
    
    else if (length < ROWS)
    {
        /* Check only the next row because the map is layered by row. */
        for (next = (currentRow + 1) * COLUMNS;
             next < (currentRow + 2) * COLUMNS; next++)
        {
            if (adjacencyMatrix[currentNode][next] == 1 &&
                nodeTypes[next] != EMPTY)
                depthFirstVisit(next, adjacencyMatrix, nodeTypes, path, length + 1, objective, best);
        }
    }
}

/* Start DFS from each active node in the first row. */
void depthFirstSearch(int adjacencyMatrix[TOTAL_NODES][TOTAL_NODES],
                      int nodeTypes[], int objective, BestRoute *best)
{
    int start;
    int path[ROWS];

    for (start = 0; start < COLUMNS; start++)
    {
        if (nodeTypes[start] != EMPTY)
            depthFirstVisit(start, adjacencyMatrix, nodeTypes, path, 1, objective, best);
    }
}

/* Display the selected route, its node counts, and the measured time. */
void displayRoute(const char *algorithm, const char *objectiveName,
                  BestRoute best, double runtime, int nodeTypes[])
{
    int i, id;

    printf("\n%s - %s\n", algorithm, objectiveName);

    if (best.error)
    {
        printf("Search could not be completed because memory allocation failed.\n");
        printf("Average runtime: %.6f ms\n", runtime);
        return;
    }

    if (!best.found)
    {
        printf("No complete route was found.\n");
        printf("Average runtime: %.6f ms\n", runtime);
        return;
    }

    printf("Route: ");

    for (i = 0; i < best.length; i++)
    {
        id = best.path[i];

        printf("%d (R%d,C%d,%s)",
               id, (id / COLUMNS) + 1, (id % COLUMNS) + 1,
               getTypeName(nodeTypes[id]));

        if (i < best.length - 1)
            printf(" -> ");
    }

    printf("\nTreasure nodes: %d", best.treasureCount);
    printf("\nMystery nodes: %d", best.mysteryCount);
    printf("\nEnemy nodes: %d", best.enemyCount);
    printf("\nAverage runtime: %.6f ms\n", runtime);
}

/*
   Measure the average time for one search.
   Repeating very fast searches avoids reporting 0.000 ms just because
   the clock resolution is too low for a single run.
*/
double measureBFS(int adjacencyMatrix[TOTAL_NODES][TOTAL_NODES],
                  int nodeTypes[], int objective, BestRoute *result)
{
    clock_t startTime, endTime;
    int repetitions = 0;
    const int maximumRepetitions = 100000;
    const double minimumDurationSeconds = 0.10;

    startTime = clock();

    do
    {
        initializeBestRoute(result);
        breadthFirstSearch(adjacencyMatrix, nodeTypes, objective, result);
        repetitions++;
        endTime = clock();
    }
    while (!result->error && repetitions < maximumRepetitions &&
           (double)(endTime - startTime) / CLOCKS_PER_SEC < minimumDurationSeconds);

    return ((double)(endTime - startTime) / CLOCKS_PER_SEC * 1000.0)
           / repetitions;
}

/* Use the same measurement duration and repetition limit for DFS. */
double measureDFS(int adjacencyMatrix[TOTAL_NODES][TOTAL_NODES],
                  int nodeTypes[], int objective, BestRoute *result)
{
    clock_t startTime, endTime;
    int repetitions = 0;
    const int maximumRepetitions = 100000;
    const double minimumDurationSeconds = 0.10;

    startTime = clock();

    do
    {
        initializeBestRoute(result);
        depthFirstSearch(adjacencyMatrix, nodeTypes, objective, result);
        repetitions++;
        endTime = clock();
    }
    while (!result->error && repetitions < maximumRepetitions &&
           (double)(endTime - startTime) / CLOCKS_PER_SEC < minimumDurationSeconds);

    return ((double)(endTime - startTime) / CLOCKS_PER_SEC * 1000.0)
           / repetitions;
}

/* Run both algorithms for each of the four required objectives. */
void runTraversal(int adjacencyMatrix[TOTAL_NODES][TOTAL_NODES],
                  int nodeTypes[TOTAL_NODES])
{
    int objective;

    const char *objectiveNames[5] = {
        "",
        "Most Treasure Nodes",
        "Most Mystery Nodes",
        "Safest Route (Least Enemy Nodes)",
        "Most Dangerous Route (Most Enemy Nodes)"
    };

    printf("\n========== PHASE 3: TRAVERSAL RESULTS ==========\n");

    for (objective = MOST_TREASURE;
         objective <= MOST_DANGEROUS; objective++)
    {
        BestRoute bfsBest, dfsBest;
        double bfsTime, dfsTime;

        bfsTime = measureBFS(adjacencyMatrix, nodeTypes,
                             objective, &bfsBest);
        dfsTime = measureDFS(adjacencyMatrix, nodeTypes,
                             objective, &dfsBest);

        displayRoute("BFS", objectiveNames[objective],
                     bfsBest, bfsTime, nodeTypes);

        displayRoute("DFS", objectiveNames[objective],
                     dfsBest, dfsTime, nodeTypes);

        printf("Runtime comparison: BFS = %.6f ms | DFS = %.6f ms\n",
               bfsTime, dfsTime);
    }
}
