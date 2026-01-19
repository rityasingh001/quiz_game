#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h> 

 struct Question {
    char question[256];
    char optA[128];
    char optB[128];
    char optC[128];
    char optD[128];
    char solution; 
};

struct Player{
    char name[50];
    int score;
};

#define MAX_QUESTIONS 50
#define ADMIN_PASS "admin123"

void menu();
void startQuiz(struct Question q[], int total);
int loadQuestions(struct Question q[]);
void saveQuestions(struct Question q[], int count);
void addQuestion(struct Question q[], int *count);
void deleteQuestion(struct Question q[], int *count);
void adminPanel();
void shuffleQuestions(struct Question q[], int n);
void showHighScores();
void saveHighScore(char name[], int score);
int askQuestion(struct Question q);
void setColor(int color);
void delay(int ms);

int main() {
    system("cls");
    srand(time(NULL));  

    menu();
    return 0;
}

void menu() {
    int choice;
    while (1) {
        setColor(14);
        printf("\n==============================\n");
        printf("        QUIZ GAME 2025        \n");
        printf("==============================\n");
        printf("1. Start Quiz\n");
        printf("2. View High Scores\n");
        printf("3. Admin Mode\n");
        printf("4. Exit\n");
        printf("------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1: {
                struct Question qlist[MAX_QUESTIONS];
                int total = loadQuestions(qlist);
                if (total == 0) {
                    printf("No questions found! Please add questions in admin mode first.\n");
                    break;
                }
                startQuiz(qlist, total);
                break;
            }
            case 2:
                showHighScores();
                break;
            case 3:
                adminPanel();
                break;
            case 4:
                printf("Exiting... Bye!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

// ----------------------------- LOAD QUESTIONS FROM FILE ----------------------------- //
int loadQuestions(struct Question q[]) {
    FILE *fp = fopen("questions.txt", "r");
    if (!fp) return 0;

    int i = 0;
    while (fscanf(fp, "%[^\n]\n", q[i].question) != EOF) {
        fscanf(fp, "%[^\n]\n", q[i].optA);
        fscanf(fp, "%[^\n]\n", q[i].optB);
        fscanf(fp, "%[^\n]\n", q[i].optC);
        fscanf(fp, "%[^\n]\n", q[i].optD);
        fscanf(fp, " %c\n", &q[i].solution);
        i++;
    }
    fclose(fp);
    return i;
}

// ----------------------------- SAVE QUESTIONS TO FILE ----------------------------- //
void saveQuestions(struct Question q[], int count) {
    FILE *fp = fopen("questions.txt", "w");
    if (!fp) {
        printf("Error opening file to save questions!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n%s\n%s\n%s\n%s\n%c\n",
                q[i].question, q[i].optA, q[i].optB, q[i].optC, q[i].optD, q[i].solution);
    }
    fclose(fp);
}

// ----------------------------- ADMIN PANEL ----------------------------- //
void adminPanel() {
    char pass[20];
    printf("\nEnter admin password: ");
    scanf("%s", pass);

    if (strcmp(pass, ADMIN_PASS) != 0) {
        printf("Wrong password!\n");
        return;
    }

    struct Question qlist[MAX_QUESTIONS];
    int total = loadQuestions(qlist);

    int choice;
    while (1) {
        printf("\n--- Admin Panel ---\n");
        printf("1. Add Question\n");
        printf("2. Delete Question\n");
        printf("3. View All Questions\n");
        printf("4. Exit Admin Mode\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1)
            addQuestion(qlist, &total);
        else if (choice == 2)
            deleteQuestion(qlist, &total);
        else if (choice == 3) {
            for (int i = 0; i < total; i++)
                printf("\nQ%d: %s (%c)\n", i + 1, qlist[i].question, qlist[i].solution);
        }
        else if (choice == 4) {
            saveQuestions(qlist, total);
            printf("Exiting admin mode...\n");
            break;
        } else printf("Invalid choice!\n");
    }
}

// ----------------------------- ADD/DELETE QUESTIONS ----------------------------- //
void addQuestion(struct Question q[], int *count) {
    struct Question newQ;
    printf("Enter question: ");
    fgets(newQ.question, 256, stdin);
    newQ.question[strcspn(newQ.question, "\n")] = '\0';

    printf("Enter option A: "); fgets(newQ.optA, 128, stdin); newQ.optA[strcspn(newQ.optA, "\n")] = '\0';
    printf("Enter option B: "); fgets(newQ.optB, 128, stdin); newQ.optB[strcspn(newQ.optB, "\n")] = '\0';
    printf("Enter option C: "); fgets(newQ.optC, 128, stdin); newQ.optC[strcspn(newQ.optC, "\n")] = '\0';
    printf("Enter option D: "); fgets(newQ.optD, 128, stdin); newQ.optD[strcspn(newQ.optD, "\n")] = '\0';
    printf("Enter correct option (A/B/C/D): "); scanf(" %c", &newQ.solution);

    q[*count] = newQ;
    (*count)++;

    saveQuestions(q, *count);
    printf("Question added successfully!\n");
}

void deleteQuestion(struct Question q[], int *count) {
    int num;
    printf("Enter question number to delete (1-%d): ", *count);
    scanf("%d", &num);

    if (num < 1 || num > *count) {
        printf("Invalid number!\n");
        return;
    }
    for (int i = num - 1; i < *count - 1; i++)
        q[i] = q[i + 1];
    (*count)--;

    saveQuestions(q, *count);
    printf("Question deleted successfully!\n");
}

// ----------------------------- START QUIZ ----------------------------- //
void startQuiz(struct Question q[], int total) {
    if (total == 0) {
        printf("No questions available!\n");
        return;
    }

    int difficulty, numQuestions;
    printf("\nSelect Difficulty:\n1. Easy (5 questions)\n2. Medium (10 questions)\n3. Hard (15 questions)\n");
    scanf("%d", &difficulty);

    if (difficulty == 1) numQuestions = 5;
    else if (difficulty == 2) numQuestions = 10;
    else numQuestions = 15;

    if (numQuestions > total) numQuestions = total;

    shuffleQuestions(q, total);

    int score = 0;
    char name[50];
    printf("\nEnter your name: ");
    scanf("%s", name);

    for (int i = 0; i < numQuestions; i++) {
        int correct = askQuestion(q[i]);
        if (correct) score += 10;
    }

    printf("\nQuiz over! %s, your score: %d\n", name, score);
    saveHighScore(name, score);
}

// ----------------------------- ASK QUESTION ----------------------------- //
int askQuestion(struct Question q) {
    time_t start, end;
    double elapsed;
    char ans;

    printf("\n%s\n", q.question);
    printf("A. %s\nB. %s\nC. %s\nD. %s\n", q.optA, q.optB, q.optC, q.optD);
    printf("You have 10 seconds to answer!\n");

    time(&start);
    while (1) {
        time(&end);
        elapsed = difftime(end, start);
        if (elapsed >= 10.0) {
            Beep(600, 150);
            Beep(600, 150);
            Beep(600, 150);
            printf("⏰ Time up!\n");
            return 0;
        }
        if (kbhit()) { // detects keypress (non-standard; use <conio.h>)
            ans = toupper(getch());
            printf("%c\n", ans);
            if (ans == q.solution) {
                Beep(600, 150);
                printf("✅ Correct!\n");
                return 1;
            } else {
                Beep(600, 150);
                Beep(600, 150);
                printf("❌ Wrong! Correct: %c\n", q.solution);
                return 0;
            }
        }
    }
}

// ----------------------------- SHUFFLE QUESTIONS ----------------------------- //
void shuffleQuestions(struct Question q[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        struct Question temp = q[i];
        q[i] = q[j];
        q[j] = temp;
    }
}

// ----------------------------- HIGH SCORES ----------------------------- //
void saveHighScore(char name[], int score) {
    FILE *fp = fopen("scores.txt", "a");
    if (!fp) return;
    fprintf(fp, "%s %d\n", name, score);
    fclose(fp);
}

void showHighScores() {
    struct Player p[100];
    int count = 0;
    FILE *fp = fopen("scores.txt", "r");
    if (!fp) {
        printf("No scores found!\n");
        return;
    }
    while (fscanf(fp, "%s %d", p[count].name, &p[count].score) != EOF)
        count++;
    fclose(fp);

    // sort
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (p[j].score > p[i].score) {
                struct Player tmp = p[i];
                p[i] = p[j];
                p[j] = tmp;
            }
        }
    }

    printf("\n--- High Scores ---\n");
    for (int i = 0; i < count && i < 5; i++)
        printf("%d. %s - %d\n", i + 1, p[i].name, p[i].score);
}

// ----------------------------- HELPER FUNCTIONS ----------------------------- //
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void delay(int ms) {
    clock_t start_time = clock();
    while (clock() < start_time + ms);
}
