#include <stdio.h>
#include <string.h>

// ---------- Constants ----------
#define MAX_VOTERS 5
#define MAX_CANDIDATES 3

// ---------- Structures ----------
struct Voter {
    int id;
    char name[30];
    int hasVoted;
};

struct Candidate {
    int id;
    char name[30];
    int votes;
};

// ---------- Global Variables ----------
struct Voter voters[MAX_VOTERS] = {
    {101, "Rahul", 0},
    {102, "Anita", 0},
    {103, "Suresh", 0},
    {104, "Priya", 0},
    {105, "Amit", 0}
};

struct Candidate candidates[MAX_CANDIDATES] = {
    {1, "Candidate A", 0},
    {2, "Candidate B", 0},
    {3, "Candidate C", 0}
};

// ---------- Function Prototypes ----------
void mainMenu();
void voterMenu();
void adminMenu();
int voterLogin();
void castVote(int voterIndex);
void showCandidates();
void showResults();
int adminLogin();

// ---------- Main Function ----------
int main() {
    mainMenu();
    return 0;
}

// ---------- Main Menu ----------
void mainMenu() {
    int choice;

    while (1) {
        printf("\n===== ONLINE VOTING SYSTEM =====\n");
        printf("1. Voter Login\n");
        printf("2. Admin Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                voterMenu();
                break;
            case 2:
                adminMenu();
                break;
            case 3:
                printf("Thank you for using the system.\n");
                return;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

// ---------- Voter Menu ----------
void voterMenu() {
    int voterIndex = voterLogin();
    if (voterIndex == -1)
        return;

    if (voters[voterIndex].hasVoted) {
        printf("You have already voted!\n");
        return;
    }

    showCandidates();
    castVote(voterIndex);
}

// ---------- Voter Login ----------
int voterLogin() {
    int id, i;
    printf("Enter Voter ID: ");
    scanf("%d", &id);

    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].id == id) {
            printf("Welcome %s!\n", voters[i].name);
            return i;
        }
    }

    printf("Invalid Voter ID!\n");
    return -1;
}

// ---------- Cast Vote ----------
void castVote(int voterIndex) {
    int choice, i;
    printf("Enter Candidate ID to vote: ");
    scanf("%d", &choice);

    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].id == choice) {
            candidates[i].votes++;
            voters[voterIndex].hasVoted = 1;
            printf("Vote cast successfully!\n");
            return;
        }
    }

    printf("Invalid Candidate ID!\n");
}

// ---------- Display Candidates ----------
void showCandidates() {
    int i;
    printf("\n--- Candidate List ---\n");
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("ID: %d | Name: %s\n",
               candidates[i].id,
               candidates[i].name);
    }
}

// ---------- Admin Menu ----------
void adminMenu() {
    if (!adminLogin())
        return;

    int choice;
    while (1) {
        printf("\n===== ADMIN PANEL =====\n");
        printf("1. View Results\n");
        printf("2. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                showResults();
                break;
            case 2:
                return;
            default:
                printf("Invalid choice!\n");
        }
    }
}

// ---------- Admin Login ----------
int adminLogin() {
    char password[20];
    printf("Enter Admin Password: ");
    scanf("%s", password);

    if (strcmp(password, "admin123") == 0) {
        printf("Admin Login Successful!\n");
        return 1;
    } else {
        printf("Wrong Password!\n");
        return 0;
    }
}

// ---------- Show Results ----------
void showResults() {
    int i;
    printf("\n===== VOTING RESULTS =====\n");
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s : %d votes\n",
               candidates[i].name,
               candidates[i].votes);
    }
}
