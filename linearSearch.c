#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int linearSearch(int *theArray, int n, int val){
    for (int i = 0; i < n; i++){
        if(theArray[i] == val){
            return i;
        }
    }
    return -1;
}

int main(){
    int size = 100;

    for(int j = 0; j < 24; j++){
        int *array = calloc(0, sizeof(int) * size);
        
        clock_t t;
        t = clock();
        linearSearch(array, size, 1);
        t = clock() - t;
        double time_taken = ((double)t)/CLOCKS_PER_SEC; // in seconds
        printf("Search took %f seconds to execute for worst case with %i elements \n", time_taken, size);
        
        if(j % 3 == 2){
            size *= 10;
        }
        free(array);
    }
    
    
    return 0;
}