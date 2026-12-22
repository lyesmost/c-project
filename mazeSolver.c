#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 4

typedef struct Node
{
    int data;
    struct Node *next;
} Node;

typedef struct
{
    Node *top;
} Stack;

void initStack(Stack *s)
{
    s->top = NULL;
}

bool isEmpty(Stack *s)
{
    if (s->top == NULL)
        return true;
    return false;
}

void push(Stack *s, int val)
{
    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL)
    {
        printf("Error allocatine memory for new node");
        exit(0);
    }
    newNode->data = val;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s)
{
    if (isEmpty(s))
    {
        printf("Error, the stack is empty you can not POP");
        return -1;
    }

    Node *tmp = s->top;
    int val = s->top->data;
    s->top = s->top->next;
    free(tmp);

    return val;
}

int peek(Stack *s)
{
    if (isEmpty(s))
    {
        return -1;
    }
    return s->top->data;
}

void printStack(Stack *s)
{
    Node *curr = s->top;
    printf("TOP ->");
    while (curr != NULL)
    {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }

    printf("NULL \n");
}






int maze[N][N] = {
    {0, 0, 1, 0},
    {1, 0, 1, 0},
    {0, 0, 0, 0},
    {1, 1, 1, 0}};

int solve(int row, int col)
{
    if (row < 0 || row >= N || col < 0 || col >= N)
    {
        return 0; //verification de nbr de lignes et de colonnes
    }
    if (maze[row][col] != 0)
    {
        return 0;
    }
    maze[row][col] = 2;
    if (row == N - 1 && col == N - 1)
        return 1;

    if (solve(row - 1, col))
        return 1;
    if (solve(row + 1, col))
        return 1;
    if (solve(row, col - 1))
        return 1;
    if (solve(row, col + 1))
        return 1;
    maze[row][col] = 0;
    return 0;
}

void displayMaze(){
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (maze[i][j] == 1)
            {
                printf("# ");
            }
            else if (maze[i][j] == 2)
            {
                printf("* ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }
}
int main(){
    if (solve(0, 0))
    {
        printf("path found!\n");
        displayMaze();
    }
    else
    {
        printf("No path!\n");
    }

    return 0;
}