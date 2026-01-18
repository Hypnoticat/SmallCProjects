#include <stdio.h>
#include <limits.h>
#include <string.h>

void init(int *arr, int length);
void print_scores(int *arr, int *arrIndex);
void print_array(int *arr, int *arrIndex);
void add_score(int *arr, int *arrIndex, int length, char **names);
void end_values();
int main();


void init(int *arr, int length){
    for (int i = 0; i < length; i++){
        arr[i] = 0;
    }
}


void print_scores(int *arr, int *arrIndex){
    printf("\n-----Highscores-----\n");
    print_array(arr, arrIndex);
    printf("--------------------\n");
}


void print_array(int *arr, int *arrIndex){
    // UPDATE SO PLAYER NAME IS ADDED AND STORED WITH THE ARRAY
    char name[] = "Player";

    for (int i = 0; i < *arrIndex; i++){
        printf("%s: %i\n", name, arr[i]);
    }
}

void add_score(int *arr, int *arrIndex, int length, char **names){
    // VALIDATE SCORE IS VALID

    int num;
    printf("Please enter your score: ");
    scanf("%i", &num);

    // length - 1 as arrays index from 0
    if (*arrIndex < length - 1 || num > arr[*arrIndex]){
        int index = *arrIndex;
        while (arr[index] < num && index >= 0){
            index--;
        }
        index++;
        // index now holds the position in the array that the num needs to go in
        for (int i = *arrIndex; i > index; i--){
            arr[i] = arr[i - 1];
        }
        arr[index] = num;

        char playerName[20];
        printf("Please enter your name: ");
        scanf("%s", playerName);
        strcpy(names[index], playerName);

        if (*arrIndex < length){
            *arrIndex =  *arrIndex + 1;
        }
        
    }
    else{
        printf("Sorry your score isn't large enough to make the list :(\n");
    }
}

void end_values(int *arr, int *arrIndex, int length){
    int min = INT_MAX;
    int max = -1;

    for(int i = 0; i < *arrIndex; i++){
        if(arr[i] < min){
            min = arr[i];
        }
        if(arr[i] > max){
            max = arr[i];
        }
    }

    printf("The highest score on the leaderboard is %i\n", max);
    printf("The lowest score on the leaderboard is %i\n", min);
}


int main(){
    int length = 10;
    int highscores[length];
    int arrIndex = 0;
    init(highscores, length);
    int action = 1;
    char *playerNames[10];

    while(action != 0){
        printf("0 = quit, 1 = add a score, 2 = display the highscores\n");
        scanf("%i", &action);
        switch (action){
            case 0:
                break;
            case 1:
                add_score(highscores, &arrIndex, length, playerNames);
                break;
            case 2:
                print_scores(highscores, &arrIndex);
                break;
            default:
                break;
        }
    }

    end_values(highscores, &arrIndex, length);

    return 0;
}