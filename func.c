#include <stdio.h>
void sayHello(int n) {
    if (n == 0) {
        return;
    }

    printf("Hello\n");

    sayHello(n - 1);
}

int main(){
    int number;
    printf("Enter your number: ");
    scanf("%d", &number);
    sayHello(number);
    return 0;
}