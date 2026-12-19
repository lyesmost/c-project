#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node
{
    int data;
    struct Node* next;
} Node;

typedef struct
{
    Node* top;
}Stack;

//initstack()

void initStack(Stack *s){
    s->top = NULL;
}

bool isEmpty(Stack *s){
    if (s->top == NULL) return true;
    return false;
    
}

void push(Stack* s, int val){
    Node* newNode = malloc(sizeof(Node));

    if(newNode == NULL){
        printf("Error allocatine memory for new node");
        exit(0);
    }
    newNode->data = val;
    newNode->next = s->top;
    s->top = newNode;
}

int pop(Stack *s){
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


void printStack(Stack *s){
    Node* curr = s->top;
    printf("TOP ->");
    while (curr != NULL)
    {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }

    printf("NULL \n");
    

}

void hanoiTowers(Stack *A, Stack *B, Stack *C, int n){

    initStack(A);
    initStack(B);
    initStack(C);

    for (int i = n; i >= 1; i--)
    {
        push(A, i);
    }
    
}

void moveDisk(Stack *source, Stack *destination){
    int disk = pop(source);
    push(destination, disk);
    
}


int main(){

    Stack A, B, C;
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    hanoiTowers(&A, &B, &C, n);
    printStack(&A);
    printStack(&B);
    printStack(&C);
    
    
    return 0;
}
