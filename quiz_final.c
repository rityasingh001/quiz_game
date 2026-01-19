#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <ctype.h>

struct Question{
    char question[256];
    char solution;

    char option_A[128];
    char option_B[128];
    char option_C[128];
    char option_D[128];
};

struct player{
    char name[50];
    int score;
};

#define max_questions 25
#define admin_password "abcdxyz123"
int highest_Score=0;

void menu();
int load_Questions(struct Question que[]);
void save_Questions(struct Question que[], int count);
void add_Questions(struct Question que[], int *p);
void delete_Questions(struct Question que[], int *p);
void admin_Mode();
void start_Quiz(struct Question que[], int total);
void save_High_Score(char name[], int score);
void High_Scores();
void shuffle_Questions(struct Question que[], int n);
int ask_Question(struct Question *que);
void initialize_HighestScore();


int main(){
    system("cls");
    srand(time(NULL));
    initialize_HighestScore();
    menu();
    return 0;
}

void menu(){
    int select;
    while(1){
        printf("\n __________________________________\n");
        printf("            QUIZ GAME              \n");
        printf("__________________________________ \n");
        printf("1.Start Quiz \n");
        printf("2.Admin Mode \n");
        printf("3.High Scores \n");
        printf("4.Exit Game \n");
        printf("\n");
        printf("Enter your choice:");
        scanf("%d",&select);
        getchar();

    switch (select){
        case 1:{
            struct Question list[max_questions];
            int total_questions = load_Questions(list); 
            if(total_questions==0){
                printf("No question found");
                break;
            }
            start_Quiz(list,total_questions);
            break;
        }
        case 2: {
            admin_Mode();
            break;
        }
        case 3: {
            High_Scores();
            break;
        }
        case 4: {
            printf("Exiting Quiz!");
            exit(0);
        }
        default:
            printf("Invalid choice");
        }
    }
}
int load_Questions(struct Question que[]){
    FILE *questions_file=fopen("questions.txt", "r");
    if(!questions_file) 
        return 0;
    
    int i=0;
    while(fscanf(questions_file,"%[^\n]\n",que[i].question) !=EOF) {
        fscanf(questions_file, "%[^\n]\n",que[i].option_A);
        fscanf(questions_file, "%[^\n]\n",que[i].option_B);
        fscanf(questions_file, "%[^\n]\n",que[i].option_C);
        fscanf(questions_file, "%[^\n]\n",que[i].option_D);
        fscanf(questions_file,"%c\n",&que[i].solution);
        i++;
    }
    fclose(questions_file);
    return i; //returns number of questions scanned
}

void save_Questions(struct Question que[], int count){
    FILE *questions_file=fopen("questions.txt", "w");
    if(!questions_file){
        printf("Error opening file");
        return;
    }
    for(int i=0; i<count; i++){
        fprintf(questions_file,"%s\n%s\n%s\n%s\n%s\n%c\n",que[i].question,que[i].option_A,que[i].option_B,que[i].option_C,que[i].option_D,que[i].solution);
    }
    fclose(questions_file);
}
void add_Questions(struct Question que[],int *p){
    struct Question new;
    printf("Enter Question:");
    fgets(new.question,256,stdin);
    new.question[strcspn(new.question,"\n")]='\0';
    printf("Enter option A:");
    fgets(new.option_A,128,stdin);
    new.option_A[strcspn(new.option_A,"\n")]='\0';
    printf("Enter option B:");
    fgets(new.option_B,128,stdin);
    new.option_B[strcspn(new.option_B,"\n")]='\0';
    printf("Enter option C:");
    fgets(new.option_C,128,stdin);
    new.option_C[strcspn(new.option_C,"\n")]='\0';
    printf("Enter option D:");
    fgets(new.option_D,128,stdin);
    new.option_D[strcspn(new.option_D,"\n")]='\0';
    printf("Enter correct option: ");
    scanf(" %c", &new.solution);
    que[*p]=new;
    (*p)++;
    save_Questions(que,*p);
    printf("Questions added successfully \n");
}
void delete_Questions(struct Question que[],int *p){
    int num;
    printf("Enter the question you want to delete (1-%d):",*p);
    scanf("%d", &num);
    if(num<1||num>*p){
        printf("invalid number!! \n");
        return;
    }
    for(int i=num-1;i<*p-1;i++)
    {
    que[i]=que[i+1]; //moving questions ahead, replacing the question to be deleted
    }
    (*p)--;

    save_Questions(que,*p);
    printf("Question delete successfully");
}
void admin_Mode(){
    char password[20];
    printf("\nEnter password:"); //logging in using password
    scanf("%s",password);
    if(strcmp(password,admin_password)!=0){
        printf("Wrong password");
        return;
    }
    struct Question list[max_questions];
    int total=load_Questions(list);
    int choice;
    while(1){
        printf("\n---Admin Mode---\n");
        printf("1.View Questions \n");
        printf("2.Add Question \n");
        printf("3.Delete Question \n");
        printf("4.Exit Admin Mode \n");
        printf("Enter your choice:");
        scanf("%d",&choice);
        getchar();

        switch(choice){
            case 1:{
                for(int i=0;i<total;i++)
                printf("\nQ%d: %s \nA. %s  \nB. %s  \nC. %s  \nD. %s  \nSolution:%c\n",i+1,list[i].question,list[i].option_A, list[i].option_B, list[i].option_C, list[i].option_D,list[i].solution);
                break;
            }
            case 2: {
                add_Questions(list,&total);
                break;
            }
            case 3: {
                delete_Questions(list,&total);
                break;
            }
            case 4: {
                save_Questions(list,total);
                printf("Exiting Admin Mode..\n");
                return;
            }
            default: printf("invalid choice!!\n");
        }
    }
}

void start_Quiz(struct Question que[],int total){
    if(total==0){
        printf("No questions available \n");
        return;
    }
    int difficulty_level, number_of_questions;
    printf("Select difficulty level: \n1.Easy(5 questions) \n2. Moderate \n3. Difficult \n");
    printf("Enter difficult level you want to attempt:");
    scanf("%d",&difficulty_level);
    if(difficulty_level==1) 
    number_of_questions=5;
    else if(difficulty_level==2)
    number_of_questions=10;
    else 
    number_of_questions=15;

    if(number_of_questions>total)number_of_questions=total;

    shuffle_Questions(que,total);

    int score=0;
    char name[50];
    printf("Enter your name:");
    scanf("%s",name);

    for(int i=0;i<number_of_questions;i++){
        int correct= ask_Question(&que[i]);
        if(correct)
        score=score+10;
    }
    printf("\n Quiz Over. Your score: %d\n",score);
    if (score==(number_of_questions*10))
    {
        printf("congratulations!! You got a full score.");
    }
    save_High_Score(name,score);
}
void save_High_Score(char name[], int score){
    if(score >= highest_Score){
        highest_Score = score;
        printf("\n-- New High Score! --\n");
    }

    FILE *scores_file = fopen("scores.txt","a");
    if(!scores_file){
        printf("Warning: Unable to save score!\n");
        return;
    }

    fprintf(scores_file,"%s %d\n",name,score);
    fclose(scores_file);
}
void High_Scores(){
    struct player p[100];
    int count=0;
    FILE *scores_file=fopen("scores.txt","r");
    if(!scores_file){
        printf("No scores found \n");
        return;
    }
    while(fscanf(scores_file,"%s %d",p[count].name,&p[count].score)!=EOF)
    count++;
    fclose(scores_file);

    for(int i=0;i<count-1;i++){
        for(int j=i+1;j<count;j++){
            if(p[j].score>p[i].score)
            {
                struct player tmp = p[i];
                p[i] = p[j];
                p[j] = tmp;
            }
        }
    }
    printf("\n---High Scores--\n");
    for(int i=0;i<count && i<5; i++)
    printf("%d. %s- %d\n",i+1,p[i].name,p[i].score);
}
void initialize_HighestScore(){
    FILE *scores_file = fopen("scores.txt", "r");
    int score;
    if(!scores_file) {
        highest_Score=0; // no scores yet
        return;
    }
        
    char name[50];
    while(fscanf(scores_file, "%s %d", name, &score) != EOF){
        if(score > highest_Score)
            highest_Score = score;
    }
    fclose(scores_file);
}
void shuffle_Questions(struct Question que[],int n){
    for(int i=n-1;i>0;i--){
        int j=rand()%(i+1);
        struct Question temp=que[i];
        que[i]=que[j];
        que[j]=temp;
    }
}
int ask_Question(struct Question que[]){
    time_t start,end;
    double elapsed;
    char ans;
   
    printf("\n%s\n",que->question);
    printf("A. %s\nB. %s \nC. %s \nD. %s \n",que->option_A,que->option_B,que->option_C,que->option_D);
    printf("You have 10 seconds to answer\n");

    time(&start);
    while(1){
        time(&end);
        elapsed=difftime(end, start);
        if(elapsed>=10.0){
           Beep(600, 150);
            Beep(600, 150);
            Beep(600, 150);
            printf("⏰ Time up!\n");
            return 0; 
        }
        if(kbhit()){
            ans=toupper(getch());
            printf("%c\n",ans);
            if(ans==que->solution){
                Sleep(1000);
                Beep(600,150);
                printf("Correct\n");
                return 1;
            }
            else{
                Sleep(1000);
                Beep(600, 150);
                Beep(600, 150);
                printf("Wrong! Correct: %c\n", que->solution);
                return 0;
            }
        }
    }
}
//add feature for multiple admins