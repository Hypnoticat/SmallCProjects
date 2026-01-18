#include <stdio.h>

int rows = 1;

int factorial(int i){
  int tot = 1;
  while(i > 1){
    tot *= i;
    i--;
  }
  return tot;
}

int main(){
  printf("Which row do you want: ");
  scanf("%i", &rows);
  for(int i = rows - 1; i < rows; i++){
    for(int pads = 0; pads < rows - i - 1; pads++){
      printf(" ");
    }
    long long line[i + 1];
    line[0] = 1;
    printf("1 ");
    for(int num = 1; num < i + 1; num++){
      line[num] = line[num - 1] * (i - (num - 1)) / num;
      //printf("%i ", factorial(i) / (factorial(num) * factorial(i - num)));
      printf("%lld ", line[num]);
    }

    printf("\n");
  }
}

