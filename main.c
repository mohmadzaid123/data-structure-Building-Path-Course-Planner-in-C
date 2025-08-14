#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//mohammad zaid
//1221265
//sec:3
typedef struct nodeQueue* PtrToNodeQueue;
struct nodeQueue{
    char source[20];
    char destination[20];
    int cost;
    PtrToNodeQueue Next;
};

typedef PtrToNodeQueue Queue;

int IsEmptyQueue( Queue Q ){
    return Q->Next == NULL;
}

void Dequeue( Queue front ){
    PtrToNodeQueue firstCell;

    if(IsEmptyQueue(front) )
        printf( "Empty Queue");
    else{
        firstCell = front->Next;
        front->Next = front->Next->Next;
        free(firstCell);
    }
}

Queue front(Queue front){
    if(!IsEmptyQueue(front)) {
        Queue temp=front->Next;
        front->Next=front->Next->Next;
        return temp;
    }

    return NULL;
}

void MakeEmptyQueue(Queue Q ){
    if( Q == NULL )
        printf( "Out of space!" );
    else
        while(!IsEmptyQueue(Q))
            Dequeue(Q);
}

Queue CreateQueue(){
    Queue Q;
    Q = (Queue)malloc(sizeof( struct nodeQueue ) );
    if(Q == NULL )
        printf( "Out of space!" );
    Q->Next = NULL;
    MakeEmptyQueue(Q);
    return Q;
}

Queue Enqueue(char src[],char des[],int cost, Queue front){
    if(front == NULL){
        printf("empty queue");
        return front;
    }
    else{
        PtrToNodeQueue temp;
        temp = ( Queue )malloc( sizeof( struct nodeQueue ) );
        if( temp == NULL){
            printf( "Out of space!" );
            return front;
        }
        else{
            Queue rightPlace=front;
            while (rightPlace->Next != NULL && rightPlace->Next->cost < cost)
                rightPlace=rightPlace->Next;


            strcpy(temp->source , src);
            strcpy(temp->destination , des);
            temp->cost=cost;
            temp->Next = rightPlace->Next;
            rightPlace->Next=temp;
            return front;
        }

    }

}
void DisposeQueue( Queue Q ){
    MakeEmptyQueue(Q);
    free( Q );
}




//********************************GraphForBuilding*************************
typedef struct buildingNode *graph ;

struct buildingNode
{
    char nameOfSource[20];
    char nameOfDestination[20];
    int cost;
};

typedef struct buildingNode Building;

struct pathNode
{
    char name[20];
    int minCost;
    int Known;
    int path;
};

typedef struct pathNode Path;


char namesOfBuilding[8][30]={"Masri", "Aggad", "A.Shaheen", "Bamieh", "AL.Juraysi", "Alsadik", "KNH"
        , "Sh.Shaheen"};

//************************************

typedef struct courseNode *pCourse ;

struct courseNode
{
    char nameOfSource[20];
    char nameOfDestination[20];
    int inDegree;
    int outDegree;
    int visited;
};

typedef struct courseNode Courses;

char namesOfCourses[12][20]={"COMP133","COMP233","COMP2310","COMP2421","COMP333","COMP433",
                             "ENCS2340","ENCS2380","ENCS3130","ENCS3310","ENCS3340","ENCS4320"};













void printMenu();
void initialization1(Building B[8][8]);
void loadFile1(Building B[8][8]);
void insertToBuilding(Building B[8][8],char src[20],char des[20],int cost);
void findMinPath(Building B[8][8], int op);
int unKnown(Path P[8]);
int findIndex(char name[20], Building B[8][8]);
void loadFile2(Courses c[12][12]);
void initialization2(Courses c[12][12]);
void insertToCourses(Courses c[12][12],char info[][20]);
void sortTopological(Courses c[12][12],char listVisited[12][20]);
int thereIsUnvisited(Courses c[12][12]);
int noPreRequisite(Courses c[12]);
void load(Building B[8][8],Courses c[12][12]);
void printList(char listVisited[12][20]);
int main() {
int op;
    Building bzu [8][8];
    Courses CORs[12][12];
    char list[12][20];
    do {
        printMenu();
        scanf("%d", &op);
        getchar();
        switch (op) {
            case 1:
                load(bzu,CORs);
                break;

            case 2:
                findMinPath(bzu,0);
                break;
            case 3:
                findMinPath(bzu,1);
                break;
            case 4:
                sortTopological(CORs,list);
                break;

            case 5:
                printList(list);
                break;

            case 6:
                printf("\nexit....\n");
                break;

            default:
                printf("\nNot valid\n");

        }   
        
        
        

    }while (op!=6);



   





    return 0;
}
void printMenu(){


    printf("\n1. Load the two files.\n"
           "2. Calculate the shortest distance between two buildings.\n"
           "3. Print the shortest route between two buildings and the total distance.\n"
           "4. Sort the courses using the topological sort.\n"
           "5. Print the sorted courses.\n"
           "6. Exit the application.");

}
void initialization1(Building B[8][8]){
    for (int i = 0; i < 8; ++i) {

        for (int j = 0; j < 8; ++j) {
            if(i != j)
                B[i][j].cost=9999;
            else
                B[i][j].cost=0;


            strcpy(B[i][j].nameOfSource, namesOfBuilding[i]);
            strcpy(B[i][j].nameOfDestination, namesOfBuilding[j]);
        }

    }

}

void loadFile1(Building B[8][8]){
    //initialization1 of building
    initialization1(B);
    //open the file
    FILE *in;
    in= fopen("input_buildings.txt","r");
    char inform[2][20];
    int cost;
    char line[50];
    // the main loop for reading the whole file and load it
    // in each line we read the information and loud it in the right place
    // split the line and send the needed information
    while (fgets(line,50,in) != NULL) {
        // split the nameOfSource of source
        char *ptr = strtok(line, "#");
        strcpy(inform[0], ptr);


        // split the nameOfSource of Destination
        ptr = strtok(NULL, "#");
        strcpy(inform[1], ptr);
        // split the nameOfSource of cost
        ptr = strtok(NULL, "#");
        cost= atoi(ptr);

        insertToBuilding(B,inform[0],inform[1],cost);

    }
}

void insertToBuilding(Building B[8][8],char src[20],char des[20],int cost){

    for (int i = 0; i < 8; ++i) {

        for (int j = 0; j < 8; ++j) {

            if(strcmp(B[i][j].nameOfSource,src)==0 && strcmp(B[i][j].nameOfDestination,des)==0 ){
                B[i][j].cost=cost;
                B[j][i].cost=cost;
            }

        }

    }
}

void findMinPath(Building B[8][8], int op){
    Queue Q = CreateQueue();

    int choiceSrc;
    printf("please enter the source\n");
    for (int i = 0; i < 8; ++i) {
        printf("%d- %s\n",(i+1) ,B[i]);
    }
    scanf("%d",&choiceSrc);
    choiceSrc--;

    int choiceDes;
    printf("please enter the destination\n");
    for (int i = 0; i < 8; ++i) {
        printf("%d- %s\n",(i+1) ,B[i]);
    }
    scanf("%d",&choiceDes);
    choiceDes--;

    Path P[8];
    // initialization1
    for (int i =0, j=0; i < 8; ++i,j++) {
        strcpy(P[i].name, namesOfBuilding[i]);
        P[i].Known = 0;
        P[i].path = -1;
        if(i!=choiceSrc)
            P[i].minCost = 9999;
        else
            P[i].minCost = 0;
    }



    for (int i = 0; i < 8; ++i){
        if(B[choiceSrc][i].cost < P[i].minCost){
            P[i].minCost=B[choiceSrc][i].cost;
            P[i].path=choiceSrc;
            Q= Enqueue(B[choiceSrc][i].nameOfSource,B[choiceSrc][i].nameOfDestination,B[choiceSrc][i].cost,Q);
        }
    }

    P[choiceSrc].Known=1;

    while (!IsEmptyQueue(Q)){
        Queue currentNode = front(Q);
        int index= findIndex(currentNode->destination, B);
        P[index].Known=1;



        for (int i = 0; i < 8; ++i){
            if((B[index][i].cost+currentNode->cost) < P[i].minCost && P[i].Known== 0){
                P[i].minCost=B[index][i].cost+currentNode->cost;
                P[i].path=index;
                if(P[i].Known ==0)
                    Q= Enqueue(B[index][i].nameOfSource,B[index][i].nameOfDestination,P[i].minCost,Q);
            }


        }


        free(currentNode);
    }

    printf("\nmin is %d\n",P[choiceDes].minCost);



    int path[8];
    path[0]=choiceDes;

    if(op==1) {


        if (choiceDes == choiceSrc) {
            printf("%s", P[choiceSrc].name);
            printf("-->");
            printf("%s", P[choiceDes].name);
        } else if(P[choiceDes].path == -1 )
            printf("\nthere is no way\n");
        else {
            int i = 1;
            for (i = 1; i < 8; ++i) {
                path[i] = P[path[i - 1]].path;
                if (path[i] == choiceSrc)
                    break;
            }

            for (int j = i; j >= 0; --j) {
                printf("%s", P[path[j]].name);
                if (j != 0)
                    printf("-->");
            }
        }
    }
    printf("\n");
    DisposeQueue(Q);
}

int unKnown(Path P[8]){
    for (int i = 0; i < 8; ++i)
        if(P[i].Known == 0)
            return 1;

    return 0;
}

int findIndex(char name[20], Building B[8][8]){
    for (int i = 0; i < 8; ++i)
        if(strcmp(name, B[i][0].nameOfSource)==0)
            return i;

}

void loadFile2(Courses c[12][12]){
    //initialization1 of courses
    initialization2(c);
    //open the file
    FILE *in;
    in= fopen("input_courses.txt","r");
    char inform[3][20];
    for (int i = 0; i < 3; ++i)
        inform[i][0]=NULL;


    char line[50];
    // the main loop for reading the whole file and load it
    // in each line we read the information and loud it in the right place
    // split the line and send the needed information
    while (fgets(line,50,in) != NULL) {
        // split the name of source
        char *ptr = strtok(line, "#");
        strcpy(inform[0], ptr);


        // split the name of Destination1
        ptr = strtok(NULL, "#");
        if(ptr !=NULL) {
            strcpy(inform[1], ptr);


            // split the name Of Destination2
            ptr = strtok(NULL, "#");
            if (ptr != NULL) {
                strcpy(inform[2], ptr);
                inform[2][strlen(inform[2]) - 1] = '\0';
            } else
                inform[1][strlen(inform[1])-1]='\0';


        } else
            inform[0][strlen(inform[0])-1]='\0';


        insertToCourses(c,inform);

        for (int i = 0; i < 3; ++i)
            inform[i][0]=NULL;

    }

}

void initialization2(Courses c[12][12]){
    for (int i = 0; i < 12; ++i) {

        for (int j = 0; j < 12; ++j) {
            strcpy(c[i][j].nameOfSource,namesOfCourses[i]);
            strcpy(c[i][j].nameOfDestination,namesOfCourses[j]);
            c[i][j].inDegree=0;
            c[i][j].outDegree=0;
            c[i][j].visited=0;


        }


    }

}

void insertToCourses(Courses c[12][12],char info[][20]){

    if(info[1][0]==NULL)
        return;


    for (int i = 0; i < 12; ++i) {

        for (int j = 0; j < 12; ++j) {

            if(strcmp(c[i][j].nameOfSource,info[0])==0 && strcmp(c[i][j].nameOfDestination,info[1])==0 ){
                c[i][j].inDegree=1;
                c[j][i].outDegree=1;
            }

        }

    }

    if(info[2][0]!=NULL){
        for (int i = 0; i < 12; ++i) {

            for (int j = 0; j < 12; ++j) {

                if(strcmp(c[i][j].nameOfSource,info[0])==0 && strcmp(c[i][j].nameOfDestination,info[2])==0 ){
                    c[i][j].inDegree=1;
                    c[j][i].outDegree=1;
                }

            }

        }

    }

}

void sortTopological(Courses c[12][12],char listVisited[12][20]){


    int count=0;

    while (thereIsUnvisited(c)){
        for (int i = 0; i < 12; ++i){
            if(c[i][0].visited)
                continue;

            if(noPreRequisite(c[i])){
                c[i][0].visited=1;
                strcpy(listVisited[count],c[i][0].nameOfSource);
                count++;

                for (int j = 0; j < 12; ++j)
                    if(c[i][j].outDegree==1){
                        c[i][j].outDegree=0;
                         c[j][i].inDegree=0;
                    }

            }

        }

    }
    printf("\nSorted\n");

}


int thereIsUnvisited(Courses c[12][12]){
    for (int i = 0; i < 12; ++i)
        if(c[i][0].visited==0)
            return 1;


    return 0;
}

int noPreRequisite(Courses c[12]){

    for (int i = 0; i < 12; ++i)
            if(c[i].inDegree==1)
                return 0;
    return 1;
}

void load(Building B[8][8],Courses c[12][12]){
    loadFile1(B);
    loadFile2(c);
    printf("\nloaded\n");
}
void printList(char listVisited[12][20]){
    for (int i = 0; i < 12; ++i)
        printf("%s\n",listVisited[i]);

}