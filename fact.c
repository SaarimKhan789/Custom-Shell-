#include <stdio.h>
#include <stdlib.h>


 long long factorial(int n) {
    
    if (n < 0) {
        printf("Error: Factorial of a negative number is not defined.\n");
        exit(1);
    }
     long long result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    
     char input[100];
   
    while (scanf("%s", input) != EOF) {
        //printf("You entered: %s\n", input);
        int num = atoi(input);
        printf("Factorial of %d is %lld\n", num, factorial(num));
    }
    
    return 0;
}
