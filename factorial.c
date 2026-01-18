#include <stdio.h>

// only works up to 12! because of integer size limits(overflow)
int factorial(int num){
    if(num == 1){return 1;}
    return(num * factorial(num - 1));
}

int main(){
    for(int i = 1; i < 13; i++){
        printf("%i\n", factorial(i));
    }
}