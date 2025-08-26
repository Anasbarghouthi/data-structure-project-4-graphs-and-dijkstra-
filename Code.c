#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Anas Dawoud 1220523 sec 1
int one_d=0;

typedef struct dijkstra{
char building_name[20];
char building_come_from[20];
int distance;

}dijkstra_sheet;
dijkstra_sheet* my_sheet[30];
int sheet_size=0;

typedef struct heap {
    char building[20];
    int distance;
} Heap;

Heap *my_heap[100];
int size = 0;

///structs
//for topological sort
typedef struct list{
char word[20];
struct list * next;
}List;

// course graph struct
typedef struct graph{
char course_name [10];
struct graph * edge;
struct graph * next;
} C_Graph;

//for topological sort
typedef struct queue {
char word [36];
struct queue *next;
}Queue;

Queue *rear=NULL;

typedef struct b_graph{
struct b_graph * edge;
struct b_graph * next;
char building_name [20];
int distance;
}B_Graph;


typedef struct stack{
char word[20];
struct stack*next;
}Stack;

void push(Stack * s,char word[]){
    Stack * temp=(Stack*)malloc(sizeof(Stack));
    if (temp == NULL){
        printf("out of memory");
        return;
    }
    strcpy(temp->word,word);
    temp->next=s->next;
    s->next=temp;


}

void pop (Stack*s){
Stack * temp=s->next;
s->next=temp->next;
temp->next=NULL;
free(temp);
}

Stack *new_Stack(){
Stack *temp =(Stack*)malloc(sizeof(Stack));
temp->next=NULL;
return temp;
}

///7bshtcnat heap
//---------------------------------------------------------------
int parent(int i) {
    return i/2;
}

int left_child(int i) {
    return 2*i;
}

int right_child(int i) {
    return (2*i)+1;
}
//-------------------------------
void insert(int new_element, char building[]) {
    size++;
    my_heap[size] = (Heap*)malloc(sizeof(Heap));
    my_heap[size]->distance = new_element;
    strcpy(my_heap[size]->building, building);

    int current = size;
    while (current > 1 && my_heap[current]->distance < my_heap[parent(current)]->distance) {
        Heap* temp = my_heap[current];
        my_heap[current] = my_heap[parent(current)];
        my_heap[parent(current)] = temp;
        current = parent(current);
    }

    //printf("done");
}


void deleteheap() {
    if (size == 0)
        return;

    free(my_heap[1]);
    my_heap[1]=NULL;
    if(size!=1)
    my_heap[1] = my_heap[size];
    size=size-1;

    int current = 1;
    while (1) {
        int left = left_child(current);
         int right = right_child(current);
        int smallest = current;
         if (left <= size && my_heap[left]->distance < my_heap[smallest]->distance)
            smallest = left;
    if (right <= size && my_heap[right]->distance < my_heap[smallest]->distance)
            smallest = right;
            if (smallest == current)
            break;
        Heap* temp = my_heap[current];
        my_heap[current] = my_heap[smallest];
        my_heap[smallest] = temp;

        current = smallest;
    }
}

//--------------------------------------
///7bshtcnat
void enqueue ( Queue * Q,char word[]){
    Queue * temp =(Queue * )malloc(sizeof(Queue));
    temp->next=NULL;
    strcpy(temp->word,word);
    if (rear == NULL) {
        Q->next = temp;
    } else {
        rear->next = temp;
    }
    rear = temp;
    ///rear ->next=temp;
    ///rear = rear->next;

}
void dequeue(Queue * Q ){
    if (Q->next==NULL)
        return;
Queue *temp=Q->next;
Q->next=temp->next;
temp->next=NULL;
 if (Q->next == NULL)
        rear = NULL;

free(temp);
}

void insert_vertix(C_Graph *G,C_Graph *new_v){
C_Graph *p1=G->next;
C_Graph *p2=G;

while(p1!=NULL){
    if (strcmp(p1->course_name,new_v->course_name)==0){
            free(new_v);
    return;
    }
    p1=p1->next;
    p2=p2->next;

}
p2->next=new_v;




}

void load_courses(C_Graph * G){
FILE * input;
input = fopen("input_courses.txt","r");
char word [90];
//fgets(word,90,input)!=NULL   fscanf(input,"%s",word)!=EOF
while (fgets(word,sizeof(word),input)!=NULL){

         word[strcspn(word, "\n")] = '\0';
        C_Graph * next_course = (C_Graph*)malloc(sizeof(C_Graph));
        C_Graph * next_course_fire = (C_Graph*)malloc(sizeof(C_Graph));

    //copy
        char *tok =strtok(word,"#");
        strcpy(next_course->course_name,tok);
        next_course->edge=NULL;
        next_course->next=NULL;
        next_course_fire->edge=NULL;
        next_course_fire->next=NULL;
        strcpy(next_course_fire->course_name,tok);
        insert_vertix(G,next_course_fire);

       // printf("%s\n",next_course->course_name);
       //   insert_vertix(G,next_course);

tok = strtok(NULL,"#");
    while(tok !=NULL){

    C_Graph * next_course1 = (C_Graph*)malloc(sizeof(C_Graph));
    next_course1->edge=NULL;
    next_course1->next=NULL;



strcpy(next_course1->course_name,tok);


insert_vertix(G,next_course1);

//printf("%s\n",next_course1->course_name);



        C_Graph * position = G->next;
        C_Graph * position1 = G;


        int is_in_graph =0 ;

        while(position!=NULL){
            if (strcmp(position->course_name,tok)==0){

                is_in_graph=1;
                C_Graph *edge_pointer= position;

                while(edge_pointer!=NULL){

                    if (edge_pointer->edge==NULL){
                        next_course->edge=NULL;
                        edge_pointer->edge=next_course;
                        break;
                    }
                    edge_pointer =edge_pointer->edge;
                }
               break;
}

            position=position->next;
            position1=position1->next;
        }


        if (!is_in_graph){

            C_Graph *new_pre_course = (C_Graph*)malloc(sizeof(C_Graph));
            strcpy(new_pre_course->course_name,tok);
            new_pre_course->next=NULL;
            position1->next=new_pre_course;

            new_pre_course->edge=next_course;
            next_course->edge=NULL;

}
tok = strtok(NULL,"#");

/*
                C_Graph*p=G->next;
    while(p!=NULL){
        C_Graph*p1=p->edge;
       printf("->%s \n",p->course_name);
        while(p1!=NULL){

           printf("%s\n",p1->course_name);
          p1=p1->edge;
       }
        printf(" ");
        p=p->next;
    }
printf("------------------------\n");*/
//close(next_course1);
}

}
}





/*
void load_courses(C_Graph * G){
FILE * input;
input = fopen("input_courses.txt","r");
char word [90];
//fgets(word,90,input)!=NULL   fscanf(input,"%s",word)!=EOF
while (fgets(word,90,input)!=NULL){
        word[strcspn(word, "\n")] = '\0';
    C_Graph * next_course = (C_Graph*)malloc(sizeof(C_Graph));
    C_Graph * next_course1 = (C_Graph*)malloc(sizeof(C_Graph));
    next_course->edge=NULL;
    next_course->next=NULL;
    next_course1->edge=NULL;
    next_course1->next=NULL;


    int i=0;
    while(i<90&&word[i]!='#'){
        next_course->course_name[i]=word[i];
        next_course1->course_name[i]=word[i];
        i++;
    }
    next_course->course_name[i]='\0';
    next_course1->course_name[i]='\0';
    i++;

insert_vertix(G,next_course1);
///printf("%s   ",next_course->course_name);
    while(word[i]!='\0'){
        char prev_course[10];
        int j=0;
        while(j<9&&word[i]!='#'&&word[i]!='\0'){
            prev_course[j]=word[i];
            i++;
            j++;
        }
        if (word[i]=='#')
            i++;
        prev_course[j]='\0';


///printf("%s ",prev_course);


        C_Graph * position = G->next;
        C_Graph * position1 = G;
        int is_in_graph =0 ;
        while(position!=NULL){
            if (strcmp(position->course_name,prev_course)==0){
                is_in_graph=1;
                C_Graph *edge_pointer= position;
                while(edge_pointer!=NULL){
                      ///  printf("%s\n",edge_pointer->course_name);
                    if (edge_pointer->edge==NULL){
                        next_course->edge=NULL;
                        edge_pointer->edge=next_course;
                        break;
                    }
                    edge_pointer =edge_pointer->edge;
                }
                break;

            }

        position=position->next;
         position1=position1->next;
        }

        if (!is_in_graph){
              ///  printf("%s  %s\n",prev_course,next_course->course_name);
            C_Graph *new_pre_course = (C_Graph*)malloc(sizeof(C_Graph));
            strcpy(new_pre_course->course_name,prev_course);
            new_pre_course->next=NULL;
            position1->next=new_pre_course;

            new_pre_course->edge=next_course;
            next_course->edge=NULL;

        }
    }





}


}
*/
void delete_all_v(C_Graph *G,char word[]){
C_Graph *p1=G->next;
C_Graph *p3=G;
while(p1!=NULL){
    if (strcmp(p1->course_name,word)==0){

       while(p1->edge!=NULL){
              C_Graph *p2=p1->edge;
            p1->edge=p2->edge;
            p2->edge= NULL;
            free(p2);

       }
    p3->next=p1->next;
    p1->next=NULL;
    p1->edge=NULL;
    free(p1);
    return;
    }
    p1=p1->next;
    p3=p3->next;
}

}

void topological_sort(C_Graph * G,Queue *Q,List *L){
    List * LP=L;

    while(G->next!=NULL){
        C_Graph *find_point_on_it=G->next;
        C_Graph *p1;
        C_Graph *p2;

        //for search
        while(find_point_on_it!=NULL){
                  int k=0;
                  p1=G->next;
        while(p1!=NULL){ // printf("test");
                p2=p1->edge;
                while(p2!=NULL){
                    if (strcmp(p2->course_name,find_point_on_it->course_name)==0){
                        k=1;
                        break;
                    }
                    p2=p2->edge;
                }
                if (k)
                break;
            p1=p1->next;

        }
        if (!k)
            enqueue(Q,find_point_on_it->course_name);

            find_point_on_it=find_point_on_it->next;


        }
        while(Q->next!=NULL){
            delete_all_v(G,Q->next->word);
        List* temp = (List*)malloc(sizeof(List));
        strcpy(temp->word,Q->next->word);
        LP->next=temp;
        LP=LP->next;
        dequeue(Q);
//printf("%s\n",LP->word);


        }



    }


}

void load_building(B_Graph *G ){
FILE * input;
input = fopen("input_buildings.txt","r");
char word[90];
while(fscanf(input,"%s",word)!=EOF){
    char from[20];
    char to[20];
    int distance ;
    strcpy(from,strtok(word,"#"));
    strcpy(to,strtok(NULL,"#"));
    distance = atoi(strtok(NULL,"#"));
    B_Graph * is_here=G->next;
    B_Graph * insert_here=G;
    //not found
    int k=0;
    while(is_here!=NULL){
            if (strcmp(is_here->building_name,from)==0){
                k=1;
                B_Graph * temp=is_here;
                //search about the best position
                while(temp!=NULL){
                        //find the best position
                    if (temp->edge==NULL){


                       B_Graph* new_building = (B_Graph*)malloc(sizeof(B_Graph));
                       new_building->edge=NULL;
                       new_building->next=NULL;
                       temp->edge=new_building;
                       new_building->distance=distance;
                       strcpy(new_building->building_name,to);
                       break;
                    }
                    temp=temp->edge;
                }
            }
        is_here=is_here->next;
        insert_here=insert_here->next;
    }
    //k=0 so it is new building
    if(!k){



        B_Graph * temp = (B_Graph*)malloc(sizeof(B_Graph));
        strcpy(temp->building_name,from);
        temp->next=NULL;
        insert_here->next=temp;
        B_Graph * temp1 = (B_Graph*)malloc(sizeof(B_Graph));
        temp1->next=NULL;
        temp1->distance=distance;
        strcpy(temp1->building_name,to);
        temp1->edge=NULL;
        temp->edge=temp1;



    }

     B_Graph* new_building1 = (B_Graph*)malloc(sizeof(B_Graph));
                        new_building1->edge=NULL;
                        new_building1->next=NULL;
                       if (!is_in_B_Graph(G,to)){
                        B_Graph *t=G;
                        while(t!=NULL){
                            if (t->next==NULL){
                                t->next=new_building1;
                                strcpy(new_building1->building_name,to);
                                break;
                            }
                            t=t->next;
                        }
                       }

}
}
int is_in_B_Graph(B_Graph *G,char word[]){
B_Graph * temp =G->next;
while(temp!=NULL){
    if (strcmp(word,temp->building_name)==0)
        return 1;
        temp=temp->next;
}
return 0;
}


void make_list_empty(List* L){
while(L->next!=NULL){
    List *temp=L->next;
    L->next=temp->next;
    temp->next=NULL;
    free(temp);
}


}
/*
int is_in_my_sheet(char building[] ){
   // printf("%d",sheet_size);
for (int i=0;i<sheet_size;i++){
    if (strcmp(building,my_sheet[i]->building_name)==0)
        return 1;


}

return 0 ;
}
*/


int  Calculate_the_shortest_distance_Print_the_shortest_route (B_Graph *G,char source [],char direction[],List * L){

B_Graph * p=G->next;
while(L->next!=NULL){
List * m = L->next;
L->next=m->next;
m->next=NULL;
free(m);
}
/*

for (int i=0;i<sheet_size;i++){
    printf("%s  ,  %d  ,  %s\n",my_sheet[i]->building_name,my_sheet[i]->distance,my_sheet[i]->building_come_from);
}
*/
//if (my_sheet[1]==NULL)
for (int i=0;i<100&&p!=NULL;i++){

   if (!one_d){
    my_sheet[i]=(dijkstra_sheet*)malloc(sizeof(dijkstra_sheet));
    sheet_size++;

    }
//printf("%s   %s",my_sheet[i]->building_name,p->building_name);

    strcpy(my_sheet[i]->building_name,p->building_name);
//printf("sss");
    if (strcmp(my_sheet[i]->building_name,source)==0){
        my_sheet[i]->distance=0;
        insert(0,p->building_name);
        strcpy(my_sheet[i]->building_come_from,"start");

    }
    else{
    my_sheet[i]->distance=-1;
    strcpy(my_sheet[i]->building_come_from,"null");
    }
p=p->next;
}
   one_d=1;
 // printf("sss");

/*
else {
    for (int i=0;i<sheet_size;i++){
        if (my_sheet[i]->distance==0){
            my_sheet[i]->distance=-1;
        strcpy(my_sheet[i]->building_come_from,"null");
        break;
        }
    }
    for (int i=0;i<sheet_size;i++){
        if (strcmp(my_sheet[i]->building_name,source)==0){
            my_sheet[i]->distance=0;
        strcpy(my_sheet[i]->building_come_from,"start");
        }
    }
}*/

//source index
int S;
if(my_heap[1]!=NULL)
while (my_heap[1]!=NULL){
    B_Graph * in_heap=G;
    while(in_heap!=NULL){
        if (strcmp(in_heap->building_name,my_heap[1]->building)==0)
            break;
        in_heap=in_heap->next;
    }
    for(S=0;S<sheet_size;S++){
       if (strcmp(my_sheet[S]->building_name,my_heap[1]->building)==0)
            break;
    }

    deleteheap();
    in_heap=in_heap->edge;
    while(in_heap!=NULL){
            insert(in_heap->distance,in_heap->building_name);

            for(int i=0;i<sheet_size;i++){
                if (strcmp(in_heap->building_name,my_sheet[i]->building_name)==0){
                    if(my_sheet[i]->distance==-1){
                        my_sheet[i]->distance=my_sheet[S]->distance+in_heap->distance;
                        strcpy(my_sheet[i]->building_come_from,my_sheet[S]->building_name);
                        break;
                    }
                    else if(my_sheet[i]->distance > my_sheet[S]->distance+in_heap->distance ){
                            my_sheet[i]->distance=my_sheet[S]->distance+in_heap->distance;
                        strcpy(my_sheet[i]->building_come_from,my_sheet[S]->building_name);
                        break;

                    }
                    else{
                        break;
                    }
                }
            }



        in_heap=in_heap->edge;
    }//printf(" %d,  %s\n",my_heap[1]!=NULL,my_heap[1]);



}








else{
       // free(my_sheet);
    printf("this source not available ");
    return 0 ;


}



//for calculate distance
int distance;
for(int i=0;i<sheet_size;i++){
    if (strcmp(my_sheet[i]->building_name,direction)==0)
        distance = my_sheet[i]->distance;
}

// to knew the road
Stack * s=new_Stack();
char gool[20];
strcpy(gool,direction);
for(int i=0;i<sheet_size;i++){
    if (strcmp(my_sheet[i]->building_name,gool)==0){
        if(my_sheet[i]->distance==0){
            push(s,source);
            break;
        }
        else{
                push(s,gool);
                strcpy(gool,my_sheet[i]->building_come_from);
                i=0;
        }
    }
}

List *LP=L;
while(s->next!=NULL){
        List * temp = (List*)malloc(sizeof(List));
        strcpy(temp->word,s->next->word);

        pop(s);
        LP->next=temp;
        temp->next=NULL;
        LP=LP->next;
}
/*
List*temp=L->next;
while(temp!=NULL){
    printf("%s -> ",temp->word);
temp=temp->next;
}*/
/*
for (int i=0;i<sheet_size;i++){
    printf("%s  ,  %d  ,  %s\n",my_sheet[i]->building_name,my_sheet[i]->distance,my_sheet[i]->building_come_from);
}
*/
//free(my_sheet);
/*
for (int i=0;i<30;i++)
    my_sheet[i]=NULL;*/
///after_end();
return distance ;

}
/*
void after_end (){
for (int i=sheet_size;i<=0;i--)
    my_sheet[i]=NULL;
}
*/

void menu(){
    printf("--------------------------------------------------------------------------------------------\n");
printf("1. Load the two files. \n");
printf("2. Calculate the shortest distance between two buildings. \n");
printf("3. Print the shortest route between two buildings and the total distance. \n");
printf("4. Sort the courses using the topological sort. \n");
printf("5. Print the sorted courses. \n");
printf("6. Exit\n");

 printf("--------------------------------------------------------------------------------------------\n");



}



int main()
{
    C_Graph * G=(C_Graph*)malloc(sizeof(C_Graph));
    G->edge=NULL;
    G->next=NULL;
    Queue *Q=(Queue *)malloc(sizeof(Queue));
    Q->next=NULL;
    List *L=(List*)malloc(sizeof(List));
    L->next=NULL;
    List *l=L->next;
   /*
   while(l!=NULL){
        printf("%s\n",l->word);
    l=l->next;
   }*/
   List *m;

B_Graph *G2 = (B_Graph*)malloc(sizeof(B_Graph));
G2->edge=NULL;
G2->next=NULL;
load_building(G2);


List * my_final_list=(List*)malloc(sizeof(List));
my_final_list->next=NULL;




    int x;
     menu();
     scanf("%d",&x);
     while(x!=1){
        printf("there is no memo press  1 to load it");
     scanf("%d",&x);
     }
   load_courses(G);
   load_building(G2);
        menu();


/*
                       C_Graph*p=G->next;
    while(p!=NULL){
        C_Graph*p1=p->edge;
        printf("->>>%s \n",p->course_name);
        while(p1!=NULL){

            printf("%s\n",p1->course_name);
            p1=p1->edge;
       }
        printf(" ");
        p=p->next;
    }*/
            scanf("%d",&x);

                    char source[20]="null";
                    char destination[20]="null";



    do{

            switch(x){
            case 1:     load_courses(G);


                        load_building(G2);
            break;
            case 2:
                    printf("Enter start point\n");
                    scanf("%s",source);
                    printf("Enter end point\n");
                    scanf("%s",destination);
                    int y=Calculate_the_shortest_distance_Print_the_shortest_route(G2,source,destination,my_final_list);
                    if (y==-1)
                        printf("NO WAYE\n");

                    printf(" the shortest distance between %s and %s = %d\n",source,destination,y);

            break;
            case 3: printf("Enter start point\n");
                    scanf("%s",source);
                    printf("Enter end point\n");
                    scanf("%s",destination);
                   int x= Calculate_the_shortest_distance_Print_the_shortest_route(G2,source,destination,my_final_list);
                   if (my_final_list->next!=NULL&&strcmp(source,"Masri")==0)
                   printf("%s ->",source);
                  if (x!=-1){
                   List*temp=my_final_list->next;
                    while(temp!=NULL){
                printf("%s -> ",temp->word);
                    temp=temp->next;
                                    }
                        printf("\n");
                  }
                  else
                    printf("NO WAYE \n");


            break;
            case 4:topological_sort(G,Q,L);
            break;
            case 5:
                    m=L->next;
                    while(m!=NULL){
                    printf("%s\n",m->word);
                    m=m->next;
                    }
            break;
            case 6:
            break;
            default:printf("this operation  not available");
            break;



            }
           // printf("test");
           menu();
               scanf("%d",&x);

    }while(x!=6);





























/*
B_Graph * p =G2->next;
while(p!=NULL){
         printf("->%s\n",p->building_name);
    B_Graph*p2=p->edge;
    while(p2!=NULL){
        printf("%d , %s\n",p2->distance,p2->building_name);
        p2=p2->edge;
    }

    p=p->next;
}

*/


//int x=Calculate_the_shortest_distance_Print_the_shortest_route(G2,"Masri","AL.Juraysi",my_final_list);

//Calculate_the_shortest_distance(G2,"Masri","A.Shaheen");






































//printf("sda");
//printf("%s %d %s",my_sheet[0]->building_name,my_sheet[0]->distance,my_sheet[0]->building_come_from);


///printf("%s %d",G2->next->edge->building_name,G2->next->edge->distance);
/*
insert(5,"ee");
insert(6,"eg");
insert(7,"ef");
insert(96,"eeff");
insert(10,"sseeff");
insert(11,"sddseeff");
insert(2,"ss");












for(int i=1;i<=size;i++){
    printf("%d  %s\n",my_heap[i]->distance,my_heap[i]->building);
}



/*
    C_Graph*p=G->next;
    while(p!=NULL){
        C_Graph*p1=p->edge;
        printf("%s \n\n",p->course_name);
        while(p1!=NULL){

            printf("%s\n",p1->course_name);
            p1=p1->edge;
       }
        printf("\n-----------\n");
        p=p->next;
    }
*/
    return 0;
}
