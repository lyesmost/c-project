#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
typedef struct
{
    int *collection; 
    int capacity;
    int size;
} Stack;

Stack *createStack(int capacity);
void destroyStack(Stack *stack);
bool isFull(Stack *stack);
bool isEmpty(Stack *stack);
bool pop(Stack *stack, int *item);
bool push(Stack *stack, int item);
bool peek(Stack *stack, int *item);

int main(){

    return 0;
}

Stack *createStack(int capacity){
    if (capacity <= 0) return NULL;
    Stack *stack = malloc(sizeof(Stack));
    if(stack == NULL) return NULL;
    stack->collection = malloc(sizeof(int) * capacity);
    if(stack->collection == NULL){
        free(stack);
        return NULL;
    }
}