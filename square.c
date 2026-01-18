#include <stdio.h>

int length = 7;

int main(){
  for(int i = 0; i < length; i++){
    for(int j = 0; j < length; j++){
      if(j == 0 || j == length - 1 || i == 0 || i == length - 1){
        printf("*");
      }
      else{
       printf(" ");
      }
    }
    printf("\n");
  }
}
