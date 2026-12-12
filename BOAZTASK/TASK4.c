#include <stdio.h>
#include <stdlib.h>
#include <string.h>// for memset
#include <time.h>//for clock

#define NUMBER_OF_STUDENTS 10
#define GENERATE_RANDOM_DATA 1

typedef struct Student_init_data{
    int id;
    int *grades;
    int num_of_tests;
} Student_init_data;

typedef struct Student_processed_data{
    int id;
    float average;
} Student_processed_data;

typedef struct Statics{
    Student_processed_data * * students_above;
    int number_above;
    Student_processed_data * * students_below;
    int number_below;
    float total_average;

    // am helper to hold the vaerages array 
    

} Statics;


int *  Input_Data(int number_of_exams) {

      int* grades=(int*) malloc(sizeof(int) * number_of_exams);

        for(int i=0 ; i<number_of_exams ; i++){
            printf("Enter Grade For Test Number %d\n",i+1);
            if(GENERATE_RANDOM_DATA){
              grades[i]=rand()%101;  
            }else{

             printf("Not implimented  Yet");

             exit(1);
            }
        }



    return grades;
    
}

float Student_Average(const int * grades, int number_of_grades) {
    float sum=0;
    for(int i=0; i<number_of_grades;i++){
        sum+=grades[i];
    }
    float average=sum/number_of_grades;

    return average;
}

float Total_Average(const float * students_averagess){//Assume NUMBER_OF_STUDENTS
    float sum =0;

    for(int i=0;i<NUMBER_OF_STUDENTS;i++){
        sum+=students_averagess[i];
    }
    return sum/NUMBER_OF_STUDENTS;
}

void Classification(float total_average, const Student_processed_data *students_data, Statics * result){//Assume NUMBER_OF_STUDENTS

    result->number_above=0;
    result->number_below=0;
    result->total_average= total_average;
    for(int i=0;i<NUMBER_OF_STUDENTS;i++){
        if(students_data[i].average<total_average){
            result->students_below[result->number_below]=&students_data[i];

            result->number_below++;
        }else{
            result->students_above[result->number_above]=&students_data[i];

            result->number_above++;

        }
    
}
}
void Print_Tab(const Statics * statics){


    printf("This is the total Average %f \n",statics->total_average);
    printf("This is the number of students below total Average %d\n",statics->number_below);
    printf("This is the number of students above total Average %d\n",statics->number_above);
    printf("Students_Below:\n");
    for(int i=0;i<statics->number_below;i++){
       printf("  %d %f\n",statics->students_below[i]->id,statics->students_below[i]->average); 
    }
     printf("Students_Above:\n");
    for(int i=0;i<statics->number_above;i++){
       printf("  %d %f\n",statics->students_above[i]->id,statics->students_above[i]->average); 
    }
}

void Free_Memory(
    Student_init_data *students_data, //static allocated, Assume NUMBER_OF_STUDENTS
    Student_processed_data  * student_processed_data, // static alloated, Assume NUMBER_OF_STUDENTS
    Statics * statics, // on stack
    float** avarages, 
    int number_of_students) {

        
    
    for(int i =0; i<number_of_students; i++){
        
        
        if (students_data[i].grades != NULL){
            free(students_data[i].grades);
            students_data[i].grades = NULL;
        }
    }
    
    if(*avarages != NULL){
        free(*avarages);
        *avarages = NULL ;
    }

    if(statics->students_above != NULL){
     free(statics->students_above);   
     statics->students_above = NULL;
    } 

     if(statics->students_below != NULL){
     free(statics->students_below);   
     statics->students_below = NULL;
    } 
    

}

// Additonal functions that were not defined in the exersie e document 

void Init_Data(Student_init_data * students, 
    Student_processed_data * processed_data,
    float** avarages,
    int number_of_students,
    Statics * statics) {
    
    for(int i =0; i<NUMBER_OF_STUDENTS; i++){
        students[i].id=0;
        students[i].num_of_tests=0;
        students[i].grades=NULL;

        processed_data[i].id=0;
        processed_data[i].average=0;

    } 
    *avarages=(float *) malloc(sizeof(float)*NUMBER_OF_STUDENTS);
     memset(*avarages, 0 , sizeof(float)*NUMBER_OF_STUDENTS );
     
     statics->students_above=(Student_processed_data * *)malloc(sizeof(Student_processed_data*)*NUMBER_OF_STUDENTS);//MAX VALUE
     statics->students_below=(Student_processed_data * *)malloc(sizeof(Student_processed_data*)*NUMBER_OF_STUDENTS);//MAX VALUE
     
    
}


void Read_All_Students_Data(int number_of_students, Student_init_data * students ) {
    
    for(int i =0; i<NUMBER_OF_STUDENTS;i++){
        printf("Please Enter ID for Student  %d\n ", i+1);
         if(GENERATE_RANDOM_DATA){
            int min = 1000000;
            int max = 2000000;
            students[i].id=rand() % (max - min + 1) + min;
         }else{
            printf("Not implimented  Yet");

             exit(1);
        }

        printf("Please Enter Num Of Test for Student  %d\n ", students[i].id);
        if(GENERATE_RANDOM_DATA){

            students[i].num_of_tests=rand()%10+1;
        
            
        }else{
            printf("Not implimented  Yet");

             exit(1);
        }
        students[i].grades=Input_Data(students[i].num_of_tests);    
    


    }

    

}

void Fill_Process_Data(const Student_init_data * student, Student_processed_data * processed_data){

    processed_data->id=student->id;
    processed_data->average=Student_Average(student->grades,student->num_of_tests);

}


// Stroy
// init all static data so free_memory can be called later
// for each student (we assume const int NUMBER_OF_STUDENTS because it was not defined that is is 

//  read student ID and number of exams and grade, and call Input_Data to read the exams data
//  use Read_All_Students_Data

// for each studen calc and fill Student_processed_data
//  use Student_Average

// create a dynmaic array to accpet all averages
// fill it from user processed data
// call Total_Average

// do the classification, use 

// do the calssification, call  Classification
// print the results Print_Tab

// free the memory


// static data
static Student_init_data students[NUMBER_OF_STUDENTS];
static Student_processed_data student_processed_data[NUMBER_OF_STUDENTS];

void main()
{
    srand(time(NULL));

    // can be on stack
    Statics statics; // small enoug to be on the stack
    float * averages = NULL;
    
    Init_Data(students, student_processed_data, &averages, NUMBER_OF_STUDENTS, &statics);
    Read_All_Students_Data(NUMBER_OF_STUDENTS,students);

    averages= (float*)malloc(sizeof(float)*NUMBER_OF_STUDENTS);
    // compute data for all students
    for(int i =0 ;i<NUMBER_OF_STUDENTS;i++) {
        
        
        Fill_Process_Data(&students[i], &student_processed_data[i]);
        averages[i]=student_processed_data[i].average;
        
    }  
    
    
    float total_avarage = Total_Average(averages);

    Classification(total_avarage, student_processed_data, &statics);

    
    Print_Tab(&statics);




    Free_Memory(students, student_processed_data, &statics , &averages,NUMBER_OF_STUDENTS);
    

}