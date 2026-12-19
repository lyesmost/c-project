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

int peek(Stack *s){
    if (isEmpty(s))
    {
        return -1;
    }
    return s->top->data;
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
bool legalMove(Stack *source, Stack *destination){
    if (isEmpty(source))
    {
        return false;
    }
    if(isEmpty(destination)){
        return true;
    }
    if (peek(source) < peek(destination)){
        return true;
    }
    return false;
    
}


int main(){

    Stack A, B, C;
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    hanoiTowers(&A, &B, &C, n);
    moveDisk(&A, &B);

    moveDisk(&A, &B);
    printStack(&A);
    printStack(&B);
    printStack(&C);
    
    
    return 0;
}
