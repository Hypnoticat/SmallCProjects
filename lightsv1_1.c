
/***********************************************************************
 *                                                                     *
 * Light Automation File Format Processor                              *
 *                                                                     *
 * Team SCC111                                                         *
 *                                                                     *
 *                                                                     *
 ***********************************************************************/



#include <stdio.h>
#include <strings.h>
#include <string.h>

#define MAX_FIXTURES	10
#define MAX_STRING_LEN	80
#define	MAX_MAPPINGS	10
#define	MAX_CUES	10
#define	MAX_STEPS	20

// newly defined constants
#define NEW_LINE "\n"
#define META_HEADER "BEGIN_SHOW_DATA\n"
#define META_FOOTER "END_SHOW_DATA\n"
#define FIXTURE_HEADER "BEGIN_FIXTURE_MAPPING\n"
#define FIXTURE_FOOTER "END_FIXTURE_MAPPING\n"

/* this type is used to hold cue information */
typedef struct
{
  int id;
  int channel;
  int value;
} cueType;



/* Would send the actual DMX info to the lights */

int do_DMX(int address, int channel, int value)
{
  printf("\t\tSending DMX command. Device address = %d, channel = %d, value %d\n", address, channel, value);
  return 1;
}

void printStr(char * outputString){
  int i = 0;
  char letter = outputString[0];
  
  while(letter != '\0'){
    printf("%c", letter);
    i++;
    letter = outputString[i];
  }
  printf("%c", '\n');
}

int sizeStr(char * inputString){
  int i = 0;
  char letter = inputString[0];
  
  while(letter != '\0'){
    i++;
    letter = inputString[i];
  }
  return i;
}

//  reads file(pointer) until first instance of delimiter
//  outputs to char * (size < MAX_STRING_LEN) and closes with '\0'
int readUntil(FILE *fp, char *outVar, char * delimiter){
    int i = 0;
    int delimSize = sizeStr(delimiter);
    char readString[MAX_STRING_LEN] = "";
    char letter = 0;

    outVar[0] = '\0';

    while(strcmp(readString, delimiter) && letter != EOF && i < MAX_STRING_LEN){
        letter = getc(fp);
        
        outVar[i] = letter;
        outVar[i + 1] = '\0';

        readString[i % delimSize] = letter;
        readString[(i % delimSize) + 1] = '\0';

        i++;
    }

    outVar[i - delimSize] = '\0';

    // if EOF or over string limit then return 0(fail)
    if(letter == EOF || i == MAX_STRING_LEN){
        return 0;
    }

    // success
    return 1;
}

/*// move fp along to after target line 
int readUntilLine(FILE *fp, char *delimiterString){
  char line[MAX_STRING_LEN] = "";

  // read lines until the target line
  while(strcmp(line, delimiterString) != 0){
    // if the read fails then return 0(fail)
    if(readUntil(fp, line, NEW_LINE) == 0){
        return 0;
    }
  }

  // success
  return 1;
}*/

// display the show metadata and move fp to past "END_SHOW_DATA"
int process_show_metadata(FILE *fp, char *showName, char *showDate)
{
  char letter;
  char line[MAX_STRING_LEN] = "";

  if(!readUntil(fp, line, META_HEADER)){
    return 0;
  }

  // while writing showName and showDate check that the line read was valid
  if(readUntil(fp, showName, NEW_LINE)){
    if(!readUntil(fp, showDate, NEW_LINE)){
      return 0;
    }
  }
  else{
    return 0;
  }
  
  // if no footer return 0(fail)
  if(!readUntil(fp, line, META_FOOTER)){
    return 0;
  }

  // success
  return 1;
}

int process_fixture_mappings(FILE *fp, int fixtureMappings[])
{
  return 1;
}

int process_cues(FILE *fp, cueType cues[MAX_CUES][MAX_STEPS])
{
  return (1);
}

int process_steps(FILE *fp, cueType cues[10][20], int fixtureMappings[])
{
  return (1);
}

int main()
{

  /* Open Lighting Automation File */
  char *laffFileName = "laff.txt";
  FILE *lfp = fopen(laffFileName, "r");

  char playName[MAX_STRING_LEN], playDate[MAX_STRING_LEN];
  int fixtureTypeCount, cueCount, stepsProcessed;
  int fixtureMappings[MAX_FIXTURES];
  cueType cues[MAX_CUES][MAX_STEPS];

  /* Initialise all the feature mappings */ 
  for (int i = 0; i < MAX_MAPPINGS; i++)
    fixtureMappings[i] = -1;


  /* Initialise all the cues */ 
  for (int i = 0; i < MAX_CUES; i++)
    for (int j = 0; j < MAX_STEPS; j++)
      cues[i][j].id = cues[i][j].channel = cues[i][j].value = -1;

  /* If we can open the file, read in the show meta data, the fixture mappings and the cues */
  if (lfp && process_show_metadata(lfp, playName, playDate) &&
      process_fixture_mappings(lfp, fixtureMappings) &&
      (cueCount = process_cues(lfp, cues))) {

    /* Display the show meta data */
    printf("\n\nPlay name %s\n", playName);
    printf("Play date %s\n\n", playDate);

    /* Display the fixture mappings */
    printf("Fixture Mappings are:\n");
    for (int i = 0; i < 10; i++)
      if (fixtureMappings[i] != -1)
        printf("\tFixture %d is assigned to DMX address %d\n", i, fixtureMappings[i]);
    printf("\n");

    /* Display the cues */
    printf("Cues are (%d cues): \n", cueCount);
    for (int i = 0; i < 10; i++)
      if (cues[i][0].id != -1)
      {
        printf("\tCue %d:\n", i);
        for (int j = 0; j < 20; j++)
          if (cues[i][j].id != -1)
            printf("\t\tFIXTURE %d Channel %d Value %d\n", cues[i][j].id, cues[i][j].channel, cues[i][j].value);
        printf("\n");
      }

    /* Run the show */
    printf("\n\nPerformance underway:\n");
    stepsProcessed = process_steps(lfp, cues, fixtureMappings);
    printf("\n\nPerformance finished, processed %d DMX commands.\n", stepsProcessed);
  }
  else
    /* Either opening the file or one of the function calls returned an error */
    printf("Error.\n");

  return 0;
}