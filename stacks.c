#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

int quiet = 0;

int showDisplay = 0;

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

void hanoiTowers(Stack *A, Stack *B, Stack *C, int n)
{

    initStack(A);
    initStack(B);
    initStack(C);

    for (int i = n; i >= 1; i--)
    {
        push(A, i);
    }
}
bool legalMove(Stack *source, Stack *destination)
{
    if (isEmpty(source))
    {
        return false;
    }
    if (isEmpty(destination))
    {
        return true;
    }
    if (peek(source) < peek(destination))
    {
        return true;
    }
    return false;
}

void moveDisk(Stack *source, Stack *destination)
{
    if (legalMove(source, destination))
    {
        int disk = pop(source);
        push(destination, disk);
    }
    else
    {
        printf("Illegal move");
    }
}

void initializeTower(Stack *A, int n)
{
    for (int i = n; i < 1; i--)
    {
        push(A, i);
    }
}
int nDisks = 0;
Stack *realA, *realB, *realC;

void displayRods(Stack *A, Stack *B, Stack *C, int n);

void moveBetween(Stack *s1, Stack *s2, Stack *A, Stack *B, Stack *C, char rod1, char rod2)
{
    if (legalMove(s1, s2))
    {
        printf("Moved disk %d from rod %c to rod %c\n", peek(s1), rod1, rod2);
        moveDisk(s1, s2);
    }
    else if (legalMove(s2, s1))
    {
        printf("Moved disk %d from rod %c to rod %c\n", peek(s2), rod2, rod1);
        moveDisk(s2, s1);
    }

    if (showDisplay)
    {
        displayRods(realA, realB, realC, nDisks);
    }

    /*printf("\nState of the rods\n");
    printf("Rod A: ");
    printStack(A);
    printf("Rod B: ");
    printStack(B);
    printf("Rod C: ");
    printStack(C);*/
}

void hanoiRecursive(int n, Stack *A, Stack *B, Stack *C, char name1, char name2, char name3)
{
    if (n == 1)
    {
        moveBetween(A, C, A, B, C, name1, name3);
        return;
    }
    hanoiRecursive(n - 1, A, C, B, name1, name3, name2);
    moveBetween(A, C, A, B, C, name1, name3);
    hanoiRecursive(n - 1, B, A, C, name2, name1, name3);
}

void displayDisk(int disk)
{
    int width = disk * 2 + 1;
    for (int i = 0; i < width; i++)
    {
        printf("=");
    }
}

void hanoiIterative(int n, Stack *A, Stack *B, Stack *C, char name1, char name2, char name3)
{
    if (n % 2 == 0)
    {
        for (int i = 0; i < pow(2, n) - 1; i++)
        {
            if (i % 3 == 0)
            {
                moveBetween(A, B, A, B, C, name1, name2);
            }
            else if (i % 3 == 1)
            {
                moveBetween(A, C, A, B, C, name1, name3);
            }
            else
            {
                moveBetween(B, C, A, B, C, name2, name3);
            }
        }
    }
    else
    {
        for (int i = 0; i < pow(2, n) - 1; i++)
        {
            if (i % 3 == 0)
            {
                moveBetween(A, C, A, B, C, name1, name3);
            }
            else if (i % 3 == 1)
            {
                moveBetween(A, B, A, B, C, name1, name2);
            }
            else
            {
                moveBetween(B, C, A, B, C, name2, name3);
            }
        }
    }
}

void displayRods(Stack *A, Stack *B, Stack *C, int n)
{
    Stack *rods[3] = {A, B, C};

    for (int row = n; row >= 1; row--)
    {
        for (int i = 0; i < 3; i++)
        {
            int count = 0;
            for (Node *c = rods[i]->top; c != NULL; c = c->next)
            {
                count++;
            }
            int disk = 0;
            if (count >= row)
            {
                Node *current = rods[i]->top;
                for (int k = count; k > row; k--)
                    current = current->next;
                disk = current->data;
            }

            int space = n - disk;
            printf("%*s", space, "");
            if (disk == 0)
            {
                printf("|");
            }
            else
            {
                displayDisk(disk);
            }
            printf("%*s  ", space, "");
        }
        printf("\n");
    }
    for (int i = 0; i < 3; i++)
    {
        printf("%*s%c%*s  ", n, "", 'A' + i, n, "");
    }
    printf("\n\n");
}

double measure(int n, int recursive)
{
    Stack A, B, C;
    initStack(&A);
    initStack(&B);
    initStack(&C);

    clock_t start = clock();
    for (int r = 0; r < 10000; r++)
    {
        for (int i = 0; i >= 1; i--)
        {
            push(&A, i);
        }

        if (recursive)
        {
            hanoiRecursive(n, &A, &B, &C, 'A', 'B', 'C');
        }
        else
        {
            hanoiIterative(n, &A, &B, &C, 'A', 'B', 'C');
        }
        while (!isEmpty(&B))
            pop(&B);
        while (!isEmpty(&C))
            pop(&C);

        if ((double)(clock() - start) / CLOCKS_PER_SEC > 600)
        {
            printf("Execution time exceeded 10 minutes. Terminating process.\n");
            exit(0);
        }
    }
    return (double)(clock() - start) / CLOCKS_PER_SEC / 10000;
}

int main()
{

    Stack A, B, C;
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);
    printf("Enable display? (1 = yes, 0 = no): ");
    scanf("%d", &showDisplay);

    hanoiTowers(&A, &B, &C, n);
    realA = &A;
    realB = &B;
    realC = &C;
    nDisks = n;

    if (showDisplay)
    {
        displayRods(&A, &B, &C, n);
    }
    // displayRods(&A, &B, &C, n);
    hanoiRecursive(n, &A, &B, &C, 'A', 'B', 'C');

    printf("\n--- Iterative ---\n\n");

    hanoiTowers(&A, &B, &C, n);
    hanoiIterative(n, &A, &B, &C, 'A', 'B', 'C');
    // printStack(&A);
    // printStack(&B);
    // printStack(&C);
    quiet = 1;
    showDisplay = 0;
    printf("\nn    recursive (s)    iterative (s)\n");
    for (int n = 3; n <= 11; n++)
        printf("%-4d %.9f      %.9f\n", n, measure(n, 1), measure(n, 0));
    return 0;
}