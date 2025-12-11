#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_TOTAL_QUESTIONS 500

typedef struct {
    char question[256];
    char options[4][100];
    int correct_answer;
} QuizQuestion;

void loadQuestions(QuizQuestion questions[], int *total) {
    FILE *file = fopen("question.txt", "r");
    if (!file) {
        printf("Error opening file! Make sure 'question.txt' exists.\n");
        exit(1);
    }
    *total = 0;
    while (fgets(questions[*total].question, sizeof(questions[*total].question), file)) {
        questions[*total].question[strcspn(questions[*total].question, "\n")] = 0; // Remove newline
        for (int i = 0; i < 4; i++) {
            fgets(questions[*total].options[i], sizeof(questions[*total].options[i]), file);
            questions[*total].options[i][strcspn(questions[*total].options[i], "\n")] = 0; // Remove newline
        }
        fscanf(file, "%d\n", &questions[*total].correct_answer);
        (*total)++;
        if (*total >= MAX_TOTAL_QUESTIONS) break; // Prevent overflow
    }
    fclose(file);
}

void shuffleQuestions(QuizQuestion questions[], int total) {
    srand(time(NULL));
    for (int i = total - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        QuizQuestion temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

int main() {
    QuizQuestion allQuestions[MAX_TOTAL_QUESTIONS];
    QuizQuestion selectedQuestions[MAX_QUESTIONS];
    int total_questions = 0, score = 0, answer;
    char playerName[50];

    // Asking for player's name
    printf("Enter your name: ");
    fgets(playerName, sizeof(playerName), stdin);
    playerName[strcspn(playerName, "\n")] = 0; // Remove newline

    // Open file to store results
    FILE *resultFile = fopen("quiz_results.txt", "a");
    if (!resultFile) {
        printf("Error opening results file!\n");
        return 1;
    }

    // Add a separator for each new quiz attempt
    fprintf(resultFile, "\n====================\n");
    fprintf(resultFile, "Player: %s\n", playerName);
    fprintf(resultFile, "--------------------\n");

    loadQuestions(allQuestions, &total_questions);
    shuffleQuestions(allQuestions, total_questions);

    int numSelected = (total_questions < MAX_QUESTIONS) ? total_questions : MAX_QUESTIONS;
    for (int i = 0; i < numSelected; i++) {
        selectedQuestions[i] = allQuestions[i];
    }
    shuffleQuestions(selectedQuestions, numSelected);

    printf("\nWelcome to the Quiz Game, %s!\n\n", playerName);

    for (int i = 0; i < numSelected; i++) {
        printf("%d. %s\n", i + 1, selectedQuestions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("   %d) %s\n", j + 1, selectedQuestions[i].options[j]);
        }
        printf("Enter your answer (1-4): ");
        scanf("%d", &answer);

        // Store quiz details in file
        fprintf(resultFile, "Q%d: %s\n", i + 1, selectedQuestions[i].question);
        for (int j = 0; j < 4; j++) {
            fprintf(resultFile, "   %d) %s\n", j + 1, selectedQuestions[i].options[j]);
        }
        fprintf(resultFile, "Your Answer: %d (%s)\n", answer, selectedQuestions[i].options[answer - 1]);
        fprintf(resultFile, "Correct Answer: %d (%s)\n", selectedQuestions[i].correct_answer, selectedQuestions[i].options[selectedQuestions[i].correct_answer - 1]);
        fprintf(resultFile, "--------------------\n");

        if (answer == selectedQuestions[i].correct_answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %s.\n", selectedQuestions[i].options[selectedQuestions[i].correct_answer - 1]);
        }
        printf("\n");
    }

    printf("Quiz Over! Your final score is: %d/%d\n", score, numSelected);
    
    // Store final score in file
    fprintf(resultFile, "Final Score: %d/%d\n", score, numSelected);
    fprintf(resultFile, "====================\n\n");

    fclose(resultFile);
    return 0;
}

