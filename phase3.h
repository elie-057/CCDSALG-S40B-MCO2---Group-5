#ifndef PHASE3_H
#define PHASE3_H

#define PHASE3_ROWS 12
#define PHASE3_COLUMNS 8
#define PHASE3_TOTAL_NODES (PHASE3_ROWS * PHASE3_COLUMNS)

/* Runs BFS and DFS for the four required route objectives. */
void runTraversal(
    int adjacencyMatrix[PHASE3_TOTAL_NODES][PHASE3_TOTAL_NODES],
    int nodeTypes[PHASE3_TOTAL_NODES]);

#endif
