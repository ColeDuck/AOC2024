#include "..\lib\aocHelper.h"

typedef struct {
    int x;
    int y;
    int direction;
    int movesForward;
    int directionsChanged;
    int score;
} Head;

Head * heads;
int headsLength = 0;

int searchMaze(char * maze, int ** checked, int * finalDir);
int getPaths(int * maze, int finalDir);

int startX = 0;
int startY = 0;
int endX = 0;
int endY = 0;

uint64_t run() {

    FILE * fptr = fopen(real, "r");

    char * maze = readGrid(fptr);
    int * checked = calloc(length, sizeof(int));

    printf("%d %d\n", width, height);

    //find start x
    for (int i = 0; i < length; i++) {
        char c = maze[i];
        if (c == 'S') {
            startX = toX(i);
            startY = toY(i);
        }
        if (c == 'E') {
            endX = toX(i);
            endY = toY(i);
        }
    }

    int finalDir;


    sum = searchMaze(maze, &checked, &finalDir);

    //now we're going to do the same thing but backwards I guess
    sum = getPaths(checked, finalDir);

    printf("meow\n");

    return sum;
}




int getPaths(int * maze, int finalDir) {

    free(heads);
    heads = NULL;

    Head firstHead = {endX, endY, (finalDir + 2) % 4, 0, 0, 0};
    int * checked = calloc(length, sizeof(int));

    headsLength = 1;
    heads = malloc(sizeof(Head));
    heads[0] = firstHead;

    int total = 0;

    while (1) {

        if (headsLength == 0) {

            printIntGrid(checked, width, height);
            return total;
        }

        Head currHead = heads[0];

        total++;
        //printf("currHead: %d %d\n", currHead.x, currHead.y);
        checked[toIndex(currHead.x, currHead.y)] += 1;
        
        //remove currHead
        for (int i = 1; i < headsLength; i++) {
            heads[i-1] = heads[i];
        }
        headsLength--;
        heads = realloc(heads, sizeof(Head) * headsLength);

        //spawn new heads to the neighbouring directions
        for (int i = 0; i < 4; i++) {

            //if facing backwards then don't spawn
            if ((i + 2) % 4 == currHead.direction) {continue;}

            //spawn new head
            int dx, dy;
            getDirection(i, &dx, &dy);
            Head newHead = {currHead.x + dx, currHead.y + dy, i, 0, 0, 0};

            //check if new head is a wall. if it is, then just ignore it
            if (maze[toIndex(newHead.x, newHead.y)] == INT32_MAX) {
                continue;
            }

            

            int currScore = maze[toIndex(currHead.x, currHead.y)];
            int newScore = maze[toIndex(newHead.x, newHead.y)];
            int currMove = currScore - ((currScore / 1000) * 1000);
            int newMove = newScore - ((newScore / 1000) * 1000);
            int currDir = currScore - currMove;
            int newDir = newScore - newMove;

            if (newMove != (currMove - 1)) {
                continue;
            }

            //printf("cs %d ns %d cm %d nm %d cd %d nd %d\n", currScore, newScore, currMove, newMove, currDir, newDir);
           
            if (i == currHead.direction) {
                //if we are facing forward then we can tolerate the direction being greater than one.
                if (!(newDir <= currDir + 1000)) {
                    continue;
                }
            } else {
                //it must be the same or one less
                if (!(newDir <= currDir)) {
                    continue;
                }
            }

            //printf("I'm trying to spawn %d %d, and checked is %d\n", newHead.x, newHead.y, checked[toIndex(newHead.x, newHead.y)]);

            //if we already were here then ignore
            if (checked[toIndex(newHead.x, newHead.y)] > 0) {
                continue;
            }

            checked[toIndex(newHead.x, newHead.y)] += 1;

            //we have a valid head, add it to the list and insert it in the proper location!!!
            headsLength++;
            heads = realloc(heads, sizeof(Head) * (headsLength));
            int whereToInsert = headsLength - 1;

            for (int j = 0; j < headsLength - 1; j++) {
                Head m = heads[j];
                if (newHead.score < m.score) {
                    whereToInsert = j;
                    break;
                }
            }

            //now shift everything over to make room
            for (int j = headsLength - 1; j > whereToInsert; j--) {
                heads[j] = heads[j-1];
            }

            heads[whereToInsert] = newHead;
        }
    }
}

int searchMaze(char * maze, int ** checked, int * finalDir) {

    

    //initialize to max in
    for (int i = 0; i < length; i++) {
        (*checked)[i] = INT32_MAX;
    }

    (*checked)[toIndex(startX, startY)] = 0;

    Head firstHead = {startX, startY, 1, 0, 0, 0};
    headsLength = 1;
    heads = malloc(sizeof(Head));
    heads[0] = firstHead;

    while (1) {

        

        Head currHead = heads[0];

        //exit the loop when finished with all the heads
        if (maze[toIndex(currHead.x, currHead.y)] == 'E') {
            printIntGrid(*checked, width, height);
            *finalDir = currHead.direction;
            return currHead.score;
        }
        

        //remove currHead
        for (int i = 1; i < headsLength; i++) {
            heads[i-1] = heads[i];
        }
        headsLength--;
        heads = realloc(heads, sizeof(Head) * headsLength);

        //spawn new heads to the neighbouring directions
        for (int i = 0; i < 4; i++) {

            int newAngle = 0;
            //if facing backwards then don't spawn
            if ((i + 2) % 4 == currHead.direction) {continue;}
            //if not facing the same direction, add 1 to the new heads directionsChanged field
            if (i != currHead.direction) {newAngle = 1;}

            //spawn new head
            int dx, dy;
            getDirection(i, &dx, &dy);
            Head newHead = {currHead.x + dx, currHead.y + dy, i, currHead.movesForward + 1, currHead.directionsChanged + newAngle,
                           (currHead.directionsChanged + newAngle) * 1000 + currHead.movesForward + 1};

            //check if new head is a wall. if it is, then just ignore it
            if (maze[toIndex(newHead.x, newHead.y)] == '#') {
                continue;
            }

            //check if we have a higher value than before, if we do, then don't spawn anything
            if (newHead.score >= (*checked)[toIndex(newHead.x, newHead.y)]) {
                continue;
            }

            (*checked)[toIndex(newHead.x, newHead.y)] = newHead.score;

            //we have a valid head, add it to the list and insert it in the proper location!!!
            headsLength++;
            heads = realloc(heads, sizeof(Head) * (headsLength));
            int whereToInsert = headsLength - 1;

            for (int j = 0; j < headsLength - 1; j++) {
                Head m = heads[j];
                if (newHead.score < m.score) {
                    whereToInsert = j;
                    break;
                }
            }

            //now shift everything over to make room
            for (int j = headsLength - 1; j > whereToInsert; j--) {
                heads[j] = heads[j-1];
            }

            heads[whereToInsert] = newHead;
        }
    }
}