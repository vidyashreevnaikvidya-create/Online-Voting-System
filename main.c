#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

// ---------- COLOR MACROS ----------
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define RESET   "\x1b[0m"

// ---------- STRUCTURES ----------
typedef struct Voter {
    char aadhar[20];
    char name[50];
    char birth_date[15];
    struct Voter *next;
} Voter;

// ---------- GLOBAL VARIABLES ----------
Voter *voter_list = NULL;
int votes[5] = {0};
int remaining_attempts = 3;

// ---------- FUNCTION DECLARATIONS ----------
void clearScreen();
void header(const char *title);
void mainMenu();
void voterLogin();
int validateVoter(const char *, const char *, const char *);
int hasVoted(Voter *, const char *);
Voter *recordVoter(Voter *, const char *, const char *, const char *);
void castVote();
void adminPanel();
void showVotes();
void showWinner();
void exitPortal();

// ---------- MAIN ----------
int main() {
    system("cls");
    printf(BLUE "\n\n\t====== WELCOME TO THE ONLINE VOTING PORTAL ======\n" RESET);
    Sleep(800);
    mainMenu();
    return 0;
}

// ---------- HELPER FUNCTIONS ----------
void clearScreen() {
    system("cls");
}

void header(const char *title) {
    clearScreen();
    printf(BLUE "\n=============================================\n" RESET);
    printf(GREEN "           %s\n" RESET, title);
    printf(BLUE "=============================================\n\n" RESET);
}

// ---------- MAIN MENU ----------
void mainMenu() {
    int choice;

    while (1) {
        header("MAIN MENU");
        printf(YELLOW "1. Cast Vote\n" RESET);
        printf(YELLOW "2. Admin Panel\n" RESET);
        printf(YELLOW "3. Show Current Winner\n" RESET);
        printf(YELLOW "4. Exit Portal\n" RESET);
        printf(BLUE "---------------------------------------------\n" RESET);
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: voterLogin(); break;
            case 2: adminPanel(); break;
            case 3: showWinner(); break;
            case 4: exitPortal(); break;
            default:
                printf(RED "\nInvalid choice! Please try again.\n" RESET);
                Sleep(1000);
        }
    }
}

// ---------- VOTER LOGIN ----------
void voterLogin() {
    header("VOTER LOGIN");

    char aadhar[20], name[50], dob[15];

    printf("Enter your Aadhar ID: ");
    scanf(" %[^\n]", aadhar);
    printf("Enter your Full Name: ");
    scanf(" %[^\n]", name);
    printf("Enter your Date of Birth (dd-mm-yyyy): ");
    scanf(" %[^\n]", dob);

    // Validate voter details
    if (!validateVoter(aadhar, name, dob)) {
        remaining_attempts--;
        printf(RED "\nInvalid credentials! Attempts left: %d\n" RESET, remaining_attempts);
        if (remaining_attempts == 0) {
            printf(RED "\nToo many failed attempts! Portal locked.\n" RESET);
            Sleep(1500);
            exitPortal();
        }
        Sleep(1200);
        return;
    }

    // Check if voter already voted
    if (hasVoted(voter_list, aadhar)) {
        printf(YELLOW "\n⚠️ You have already cast your vote!\n" RESET);
        Sleep(1500);
        return;
    }

    // Record the voter and vote
    voter_list = recordVoter(voter_list, aadhar, name, dob);
    castVote();
}

// ---------- VOTER VALIDATION ----------
int validateVoter(const char *aadhar, const char *name, const char *dob) {
    const char *validVoters[][3] = {
        {"10001", "Rajat Kumar", "31-03-1999"},
        {"10002", "Goutam Kumar Bhadani", "01-01-1999"},
        {"10003", "Gautam Kumar", "12-10-1999"},
        {"10004", "Kundan Kumar", "08-12-1999"},
        {"10005", "Aniket Arora", "28-08-1999"},
        {"10006", "Dipika Singh", "20-10-2000"},
        {"10007", "Avinash Kumar", "02-03-1999"},
        {"10008", "Ravi Raj", "26-12-1999"},
        {"10009", "Shubham Kumar", "02-01-1999"},
        {"10010", "Subham Kumar", "03-01-1999"}
    };

    for (int i = 0; i < 10; i++) {
        if (strcmp(aadhar, validVoters[i][0]) == 0 &&
            strcmp(name, validVoters[i][1]) == 0 &&
            strcmp(dob, validVoters[i][2]) == 0) {
            return 1;
        }
    }
    return 0;
}

// ---------- LINKED LIST OPS ----------
int hasVoted(Voter *head, const char *aadhar) {
    while (head) {
        if (strcmp(head->aadhar, aadhar) == 0)
            return 1;
        head = head->next;
    }
    return 0;
}

Voter *recordVoter(Voter *head, const char *aadhar, const char *name, const char *dob) {
    Voter *newNode = (Voter *)malloc(sizeof(Voter));
    strcpy(newNode->aadhar, aadhar);
    strcpy(newNode->name, name);
    strcpy(newNode->birth_date, dob);
    newNode->next = head;
    return newNode;
}

// ---------- CAST VOTE ----------
void castVote() {
    header("CANDIDATES LIST");

    printf(YELLOW "1. Mamata Banerjee\t(Fish)\n" RESET);
    printf(YELLOW "2. Deepa Dasmunsi\t(Boat)\n" RESET);
    printf(YELLOW "3. Protima Rajak\t(Motorcycle)\n" RESET);
    printf(YELLOW "4. Joydeb Halder\t(Broomstick)\n" RESET);
    printf(YELLOW "5. Kartik C. Ghosh\t(Wheel)\n" RESET);
    printf(BLUE "---------------------------------------------\n" RESET);

    int choice;
    printf("Enter your vote (1-5): ");
    scanf("%d", &choice);

    if (choice >= 1 && choice <= 5) {
        votes[choice - 1]++;
        printf(GREEN "\n✅ Vote recorded successfully! Thank you for voting.\n" RESET);
    } else {
        printf(RED "\n❌ Invalid choice! Vote not counted.\n" RESET);
    }

    printf("\nPress any key to return to main menu...");
    getch();
}

// ---------- ADMIN PANEL ----------
void adminPanel() {
    header("ADMIN PANEL");
    int password;
    printf("Enter admin password: ");
    scanf("%d", &password);

    if (password == 3692) {
        showVotes();
    } else {
        printf(RED "\nIncorrect password!\n" RESET);
        Sleep(1000);
    }
}

// ---------- SHOW CURRENT VOTES ----------
void showVotes() {
    header("CURRENT VOTE COUNT");
    printf(GREEN "1. Mamata Banerjee\t: %d\n" RESET, votes[0]);
    printf(GREEN "2. Deepa Dasmunsi\t: %d\n" RESET, votes[1]);
    printf(GREEN "3. Protima Rajak\t: %d\n" RESET, votes[2]);
    printf(GREEN "4. Joydeb Halder\t: %d\n" RESET, votes[3]);
    printf(GREEN "5. Kartik C. Ghosh\t: %d\n" RESET, votes[4]);
    printf(BLUE "---------------------------------------------\n" RESET);

    int option;
    printf("\nEnter 1234 to close the portal, or any key to return: ");
    scanf("%d", &option);

    if (option == 1234) exitPortal();
}

// ---------- SHOW WINNER ----------
void showWinner() {
    header("CURRENT WINNER");

    const char *candidates[] = {
        "Mamata Banerjee", "Deepa Dasmunsi", "Protima Rajak",
        "Joydeb Halder", "Kartik Chandra Ghosh"
    };

    int maxVotes = 0, winner = -1;
    for (int i = 0; i < 5; i++) {
        if (votes[i] > maxVotes) {
            maxVotes = votes[i];
            winner = i;
        }
    }

    if (winner == -1)
        printf(YELLOW "No votes have been cast yet.\n" RESET);
    else
        printf(GREEN "🏆 The current winner is %s with %d votes!\n" RESET, candidates[winner], maxVotes);

    printf("\nPress any key to return to menu...");
    getch();
}

// ---------- EXIT ----------
void exitPortal() {
    header("EXITING PORTAL");
    printf(GREEN "Thank you for using the Online Voting System!\n" RESET);
    Sleep(1500);
    exit(0);
}
