#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

// Constants
const int maxStringLen = 20;
const int maxPostLength = 1000;
const char * welcomeMessage = "-----------------Welcome to Y-----------------\n\n";

typedef struct Post{
    char* content;
    char* timeStamp;
    int likes;
} Post;

char* getCurrentTime(void) {
    static char buffer[32];

    // Get the current time
    time_t rawtime;
    struct tm *timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    
    // Format the time as a string
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    return buffer;
}

void createPost(char *userContent, int likes, char* curTime, Post **feedLoc, int *feedIndex){
    // Create post and allocate memory
    Post *curPost = malloc(sizeof(Post));

    // Allocate and set relevant values
    (*curPost).content = malloc(strlen(userContent) * sizeof(char));
    strcpy((*curPost).content, userContent);

    (*curPost).likes = likes;

    (*curPost).timeStamp = malloc(strlen(curTime) * sizeof(char));
    strcpy((*curPost).timeStamp, curTime);

    // Allocate extra memory in the feed for the new post
    *feedLoc = realloc(*feedLoc, ((*feedIndex) + 1) * sizeof(Post));
    (*feedLoc)[*feedIndex] = *curPost;
    (*feedIndex)++;
}

void displayPost(Post printPost){
    printf("%s\nLikes: %i\nPosted at: %s\n\n", printPost.content, printPost.likes, printPost.timeStamp);
}

void userCreatePost(Post **feed, int *feedIndex){
    char userContent[maxPostLength];

    printf("Please enter your post content:\n");
    fgets(userContent, 1000, stdin);
    
    // Removes the newline that fgets pick up(if no newline then nothing changes as strcspn returns the length of the string)
    userContent[strcspn(userContent, "\n")] = 0;

    createPost(userContent, 0, getCurrentTime(), feed, feedIndex);
}

void displayFeed(Post *feed, int feedIndex){
    // If feed is empty, exit
    if(feedIndex == 0){
        return;
    }

    printf("Enter to scroll, l to like, q to exit\n");
    int choice = -1;
    int i = 0;
    char userChoice[maxStringLen];

    while(choice != 0){
        if(i < feedIndex){
            displayPost(feed[i]);

            fgets(userChoice, maxStringLen, stdin);
            userChoice[strcspn(userChoice, "\n")] = 0;

            if(strcmp(userChoice, "q") == 0){
                choice = 0;
            }
            if(strcmp(userChoice, "l") == 0){
                feed[i].likes++;
                printf("Post liked :D\n");
            }
            i++;
        }
        else{
            printf("Reached the end of the feed\n");
            choice = 0;
        }
    }
}

void userActions(Post **feed, int *feedIndex){
    char userContent[maxStringLen];

    int choice = -1;
    while(choice != 0){
        printf("[1] New Post    [2] Feed    [0] Exit\n");

        // Get user's choice and convert to integer
        fgets(userContent, maxStringLen, stdin);
        if(sscanf(userContent, "%i", &choice) == 0){
            choice = -1;
        }
        printf("\n");

        switch (choice){
            case 0:{
                break;
            }
            case 1:{
                userCreatePost(feed, feedIndex);
                printf("\n");
                break;
            }
            case 2:{
                displayFeed(*feed, *feedIndex);
                break;
            }
            default:{
                choice = -1;
                break;
            }
        }
    }
}

int userLogin(char **usernames, char **passwords, int uLength){
    char username[maxStringLen];
    char password[maxStringLen];

    if(uLength <= 0){
        return -1;
    }

    while(1){
        printf("Please enter your username: ");
        fgets(username, maxStringLen, stdin);
        username[strcspn(username, "\n")] = 0;

        printf("Please enter your password: ");
        fgets(password, maxStringLen, stdin);
        password[strcspn(password, "\n")] = 0;

        int uIndex = 0;
        while(uIndex < uLength && strcmp(username, usernames[uIndex]) != 0){ // the length check MUST occur first to prevent seg fault
            uIndex++;
        }
        if(uIndex < uLength){
            if(strcmp(password, passwords[uIndex]) == 0){
                return uIndex;
            }
        }
        printf("Username or password incorrect\n");
    }
    
}

void createUser(char *username, char *password, char ***usernames, char ***passwords, int *length){
    *usernames = realloc(*usernames, ((*length) + 1) * sizeof(char*));
    *passwords = realloc(*passwords, ((*length) + 1) * sizeof(char*));

    *usernames[*length] = malloc(sizeof(char[maxStringLen]));
    strcpy((*usernames)[*length], username);

    *passwords[*length] = malloc(sizeof(char[maxStringLen]));
    strcpy((*passwords)[*length], password);
    (*length)++;
}

int main(void) {
    // Create a feed and allocate it one post worths of memory(unnecessary but safe?)
    Post *feed = malloc(sizeof(Post));
    int feedIndex = 0;

    // Create username and password arrays(VERY INSECURE BUT THIS IS NOT THE FOCUS OF THE EXERCISE)
    char **usernames = malloc(sizeof(char*));
    char **passwords = malloc(sizeof(char*));
    int uLength = 0;

    int currentUser = -1;

    // create an admin user
    createUser("admin", "admin", &usernames, &passwords, &uLength);

    // attempt to login
    currentUser = userLogin(usernames, passwords, uLength);

    // Display a welcoming message
    printf("%s", welcomeMessage);

    // Let the user make actions
    userActions(&feed, &feedIndex);

    // Free the memory that was held by the feed(unnecessary as program should be about to terminate)
    free(feed);

    return 0;
}

