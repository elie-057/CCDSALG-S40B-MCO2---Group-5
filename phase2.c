#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 12
#define COLUMNS 8
#define SUM_NODES 96 //ROWS * COLUMNS

typedef enum
{
	EMPTY = -1,
	ENEMY = 0,
	MERCHANT = 4,
	MYSTERY = 1,
	REST = 3,
	TREASURE = 2
} nodeType;

typedef struct
{
	int column, id, outgo[COLUMNS], outgoCtr, row;
	nodeType nt;
} node;

typedef struct
{
	int isNode[ROWS][COLUMNS];
	node N[ROWS][COLUMNS];
} map;

typedef struct adjacencyListNode
{
	int destinationID;
	struct adjacencyListNode* next;
} aln;

typedef struct
{
	aln* head;
} adjList;

int columnDistance(int colA, int colB)
{
	if (colA > colB)
		return colA - colB;	
		
	return colB - colA;	
}

int randomNumber(int low, int high)
{
	return low + rand() % (high - low + 1);
}

nodeType obtainArbitraryNodeType()
{
	int pick = randomNumber(1, 100);
	
	if (pick < 40)
		return ENEMY;
		
	else if (pick < 65)
		return MYSTERY;
		
	else if (pick < 80)
		return TREASURE;
		
	else if (pick < 95)
		return REST;
		
	else
		return MERCHANT;
}

const char* obtainNodeTypeName(nodeType nt)
{
	switch (nt)
	{
		case ENEMY: return "Enemy";
		case MERCHANT: return "Merchant";
		case MYSTERY: return "Mystery";
		case REST: return "Rest";
		case TREASURE: return "Treasure";
		default: return "Empty";
	}
}

void initiateMap(map* m)
{
	int r, c, ctrID = 0;
	
	for (r = 0; r < ROWS; r++)
	{
		for (c = 0; c < COLUMNS; c++)
		{
			m->isNode[r][c] = 0;
			m->N[r][c].id = ctrID++;
            m->N[r][c].row = r;
            m->N[r][c].column = c;
            m->N[r][c].nt = EMPTY;
            m->N[r][c].outgoCtr = 0;
		}
	}
}

int validNodeType(map* m, int row, int col, nodeType nt)
{
	int c;
	
	if (nt == TREASURE || nt == MERCHANT || nt == REST)
	{
		if (row > 0)
		{
			for (c = 0; c < COLUMNS; c++)
			{
				if (columnDistance(col, c) <= 2 &&
					m->isNode[row - 1][c] &&
					m->N[row - 1][c].nt == nt)
					return 0;
			}
		}
		
		if (nt == REST && row == ROWS - 2)
		{
			for (c = 0; c < COLUMNS; c++)
            {
                if (columnDistance(col, c) <= 2 &&
                	m->isNode[ROWS - 1][c])
                    return 0;
            }
		}
	}
	
	return 1;
}

void createMap(map* m)
{
	nodeType nt;
	int c, i, r, ctr, attempts, next, placed, found, allowed, tried, valid;
	
	for (r = 0; r < ROWS; r++) 
	{
		while (1)
		{
			if (r == ROWS - 1 || r == 0)
				ctr = randomNumber(3, 5);
				
			else
				ctr = randomNumber(1, COLUMNS);
				
			attempts = 0;
			allowed = 0;
			
			while (attempts < 200)
			{
				placed = 0;
				
				for (c = 0; c < COLUMNS; c++)
                {
                    m->isNode[r][c] = 0;
                    m->N[r][c].nt = EMPTY;
                    m->N[r][c].outgoCtr = 0;
                }
                
                while (placed < ctr)
                {
                	c = randomNumber(0, COLUMNS - 1);
                	
                	if (!m->isNode[r][c])
                	{
                		m->isNode[r][c] = 1;
                		placed++;
					}
				}
				
				allowed = 1;
				
				if (r > 0)
				{
					for (c = 0; c < COLUMNS; c++)
					{
						if (m->isNode[r - 1][c])
						{
							found = 0;
							
							for (next = 0; next < COLUMNS; next++)
							{
								if (columnDistance(c, next) <= 2 && m->isNode[r][next])
									found = 1;
							}
							
							if (!found)
							{
								allowed = 0;
								break;
							}
						}
					}
				}
				
				if (allowed)
					break;
					
				attempts++;
			}
			
			if (allowed)
				break;
		}
		
		for (i = 0; i < COLUMNS; i++)
        {
            if (m->isNode[r][i])
            {
                if (r == 0)
                    nt = ENEMY;
                    
                else if (r == ROWS - 1)
                    nt = REST;
                    
                else
                {
                    valid = 0;
                    nt = ENEMY;

                    for (tried = 0; tried < 100; tried++)
                    {
                        nt = obtainArbitraryNodeType();
                        if (validNodeType(m, r, i, nt))
                        {
                            valid = 1;
                            break;
                        }
                    }

                    if (!valid)
                        nt = ENEMY;
                }

                m->N[r][i].nt = nt;
            }
        }
	}
}

void makeSides(map* m) 
{
	int maximumRowEdges = COLUMNS * 2, r, c, rowSourceColumns[COLUMNS * 2],
	rowDestinationColumns[COLUMNS * 2], rowEdgeCtr, nextRow, targetCtr, 
	columnDifference, potentialTargets[COLUMNS], maximumEdges, makeEdges, i,
	j, k, chosenTargets[COLUMNS], chosenIndex, tries, crosses, l, destinationID;
	
    for (r = 0; r < ROWS - 1; r++) 
	{	
		rowEdgeCtr = 0;
	
        for (c = 0; c < COLUMNS; c++) 
		{
            if (m->isNode[r][c]) 
			{
                nextRow = r + 1;
                targetCtr = 0;

                for (i = 0; i < COLUMNS; i++) 
				{
                    if (m->isNode[nextRow][i]) 
					{
                        columnDifference = columnDistance(c, i);
                        
                        if (columnDifference <= 2)
                        {
                        	potentialTargets[targetCtr] = i;
                        	targetCtr++;
						}
                        	
                    }
                }

                if (targetCtr > 0) 
				{
                    if (targetCtr > 2) 
                        maximumEdges = 2;
                        
                    else 
                        maximumEdges = targetCtr;
                    
                    makeEdges = randomNumber(1, maximumEdges);
					
					for (j = 0; j < COLUMNS; j++)
						chosenTargets[j] = 0;
					
                    for (k = 0; k < makeEdges; k++) 
					{
                        chosenIndex = -1; 
						tries = 0; 
						crosses = 1;
						
						while (tries < 15 && (crosses || chosenTargets[chosenIndex] || chosenIndex == -1))
						{
							chosenIndex = potentialTargets[randomNumber(0, targetCtr - 1)];
							crosses = 0;
							
							for (l = 0; l < rowEdgeCtr; l++)
                            {
                                if ((rowSourceColumns[l] > c &&
                                     rowDestinationColumns[l] < chosenIndex) ||
                                    (rowSourceColumns[l] < c &&
                                     rowDestinationColumns[l] > chosenIndex))
                                    crosses = 1;
                            }

                            tries++;
						}

                        if (rowEdgeCtr < maximumRowEdges && chosenIndex != -1 && !crosses && m->N[r][c].outgoCtr < COLUMNS && !chosenTargets[chosenIndex]) 
						{
                            chosenTargets[chosenIndex] = 1;
                            rowSourceColumns[rowEdgeCtr] = c;
                            rowDestinationColumns[rowEdgeCtr] = chosenIndex;
                            rowEdgeCtr++;

                            destinationID = m->N[nextRow][chosenIndex].id;
                            m->N[r][c].outgo[m->N[r][c].outgoCtr] = destinationID;
                            m->N[r][c].outgoCtr++;
                        }
                	}
				}
         	}
		}
	}
}

void displayNodeTable(map* m) 
{
	node n;
	int r, c;
	
    printf("----- Node Position & Type Table -----\n");
    printf("%s | %s | %s | %s\n", "Node ID", "Row", "Col", "Type");

    for (r = 0; r < ROWS; r++) 
	{
        for (c = 0; c < COLUMNS; c++) 
		{
            if (m->isNode[r][c]) 
			{
                n = m->N[r][c];
                printf("ID: %02d | R: %02d  | C: %02d  | %s\n", n.id, n.row + 1, n.column + 1, obtainNodeTypeName(n.nt));
            }
        }
    }
    
    printf("\n");
}

void makeAdjacencyMatrix(map* m, int am[SUM_NODES][SUM_NODES]) 
{
	int i, j, r, c, k, sourceID, destinationID;
	node n;
	
    for (i = 0; i < SUM_NODES; i++) 
	{
        for (j = 0; j < SUM_NODES; j++) 
            am[i][j] = 0;
    }

    for (r = 0; r < ROWS; r++) 
	{
        for (c = 0; c < COLUMNS; c++) 
		{
            if (m->isNode[r][c]) 
			{
                n = m->N[r][c];
                sourceID = n.id;
                
                for (k = 0; k < n.outgoCtr; k++) 
				{
                    destinationID = n.outgo[k];
                    am[sourceID][destinationID] = 1;
                }
            }
        }
    }
}

void createAdjacencyList(map* m, adjList al[SUM_NODES]) 
{
	int i, r, c, sourceID, destinationID, j;
    node n;
    struct adjacencyListNode* newNode;
	
    for (i = 0; i < SUM_NODES; i++) 
        al[i].head = NULL;

    for (r = 0; r < ROWS; r++) 
	{
        for (c = 0; c < COLUMNS; c++) 
		{
            if (m->isNode[r][c]) 
			{
                n = m->N[r][c];
                sourceID = n.id;

                for (j = 0; j < n.outgoCtr; j++) 
				{
                    destinationID = n.outgo[j];

                    newNode = (struct adjacencyListNode*)malloc(sizeof(struct adjacencyListNode));
                    
					if (newNode != NULL)
                    {
                    	newNode->destinationID = destinationID;
                    	newNode->next = al[sourceID].head;
                    	al[sourceID].head = newNode;
					}
                }
            }
        }
    }
}

void showAdjacencyMatrix(map* m, int M[SUM_NODES][SUM_NODES]) 
{
	int activeNodes[SUM_NODES];
    int activeCtr = 0;
    int r, c, i, j, k;

    for (r = 0; r < ROWS; r++)
    {
        for (c = 0; c < COLUMNS; c++)
        {
            if (m->isNode[r][c])
            {
                activeNodes[activeCtr] = m->N[r][c].id;
                activeCtr++;
            }
        }
    }
	
    printf("----- Adjacency Matrix (Active Nodes) -----\n");
    printf("     ");

    for (i = 0; i < activeCtr; i++) 
		printf("%3d ", activeNodes[i]);
		
	printf("\n");

    for (j = 0; j < activeCtr; j++) 
	{
        printf("%3d ", activeNodes[j]);
        
        for (k = 0; k < activeCtr; k++) 
            printf("%3d ", M[activeNodes[j]][activeNodes[k]]);
            
        printf("\n");
    }
    
    printf("\n");
}

void showAdjacencyList(adjList al[SUM_NODES]) 
{
	int i;
	struct adjacencyListNode* temp;
	
    printf("----- Adjacency List -----\n");

    for (i = 0; i < SUM_NODES; i++) 
	{
        if (al[i].head != NULL) 
		{
            printf("Node %2d -> ", i);
            temp = al[i].head;
            
            while (temp != NULL) 
			{
                printf("[ID: %d] ", temp->destinationID);
                temp = temp->next;
            }
            
            printf("\n");
        }
    }
    
    printf("\n");
}

void discardAdjacencyList(adjList al[SUM_NODES]) 
{
	int i;
	struct adjacencyListNode* now;
	struct adjacencyListNode* nextNode;
	
    for (i = 0; i < SUM_NODES; i++) 
	{
        now = al[i].head;
        
        while (now != NULL) 
		{
            nextNode = now->next;
            free(now);
            now = nextNode;
        }
        
        al[i].head = NULL;
    }
}

int main()
{
	map m;
	int adjacencyMatrix[SUM_NODES][SUM_NODES];
	adjList adjacencyList[SUM_NODES];
	
	srand((unsigned int)time(NULL));
	
	printf("--------------------\n");
	printf("<<< Slay the Spire >>>\n");
	printf("--------------------\n\n");
	
	initiateMap(&m);
	createMap(&m);
	makeSides(&m);
	
	displayNodeTable(&m);
	
	makeAdjacencyMatrix(&m, adjacencyMatrix);
	showAdjacencyMatrix(&m, adjacencyMatrix);

	createAdjacencyList(&m, adjacencyList);
	showAdjacencyList(adjacencyList);
	discardAdjacencyList(adjacencyList);
	
	return 0;
}
