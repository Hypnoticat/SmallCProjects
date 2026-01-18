#include <stdio.h>
#include <string.h>

typedef struct{
    char name[30];
    double latitude;
    double longitude;
}location;

int add_location(location newLocation, location *list, int *numLocations){
    list[*numLocations] = newLocation;
    (*numLocations)++;
}

void print_locations(location *list, int numLocations){
    char header[] = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    "<kml xmlns=\"http://www.opengis.net/kml/2.2\">\n";

    char template[] = "<Placemark>\n"
    "  <name>%s</name>\n"
    "  <Point>\n"
    "    <coordinates>%f,%f</coordinates>\n"
    "  </Point>\n"
    "</Placemark>\n";
    
    char footer[] = "</kml>\n";

    printf("%s", header);
    for (int i = 0; i < numLocations; i++){
        printf(template, list[i].name, list[i].longitude, list[i].latitude);
    }
    printf("%s", footer);
}

int main(){
    int numLocs = 0;
    location locList[10];

    char * names[] = {"Morecambe", "Heysham", "Knots Wood Hill", "Bailrigg", "Arna Wood Solar Farm"};
    double lats[] = {54.07, 54.05, 54.06, 54.02, 54.03};
    double longs[] = {-2.87, -2.89, -2.75, -2.79, -2.83};

    for (int i = 0; i < 5; i++){
        location newLoc;
        strcpy(newLoc.name, names[i]);
        newLoc.longitude = longs[i];
        newLoc.latitude = lats[i];
        add_location(newLoc, locList, &numLocs);    
    }

    print_locations(locList, numLocs);

    return 0;
}
