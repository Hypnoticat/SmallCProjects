#include <stdio.h>
#include <math.h>

int hash_mult(char *key){
    int total = 0;
    for(int i = 0; i < 3; i++){
        total += (key[i] - 'a' + 1) * pow(32, i);
    }
    return total;
}

int hash_bitwise(char *key){
    int total = 0;
    for(int i = 0; i < 3; i++){
        total |= (int)((key[i] - 'a' + 1) * pow(32, i));
    }
    return total;
}

int hash_normalised(char *key, int arrSize){
    return(hash_bitwise(key) % arrSize);
}

int main(){
    printf("%i\n", hash_normalised("aaa", 10));
}