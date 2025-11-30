#include <stdio.h>
#include <string.h>

struct Transaction {
    char type[20];
    float amount;
    char date[15];
};

struct Account {
    int accountNumber;
    char type[20]; 
    float balance;
    struct Transaction history[50];
    int txnCount;
    char creationDate[15];
};

int main() {
    struct Account acc;
    acc.txnCount = 0;
    int choice;
    float amount;
    char date[15];

    printf("--- Create Account ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc.accountNumber);
    printf("Enter Date (DD/MM/YYYY): ");
    scanf("%s", acc.creationDate);
    
    printf("Select Type:\n1. Savings\n2. Current\n3. Fixed Deposit\nChoice: ");
    int typeChoice;
    scanf("%d", &typeChoice);

    float minBal = 0;
    if(typeChoice == 1) { strcpy(acc.type, "Savings"); minBal = 1000; }
    else if(typeChoice == 2) { strcpy(acc.type, "Current"); minBal = 5000; }
    else { strcpy(acc.type, "Fixed Deposit"); minBal = 10000; }

    do {
        printf("Enter Initial Balance (Min %.2f): ", minBal);
        scanf("%f", &acc.balance);
    } while(acc.balance < minBal);

    do {
        printf("\n1. Deposit\n2. Withdraw\n3. Show Info & History\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Amount: ");
            scanf("%f", &amount);
            printf("Date: ");
            scanf("%s", date);
            
            acc.balance += amount;
            strcpy(acc.history[acc.txnCount].type, "Deposit");
            acc.history[acc.txnCount].amount = amount;
            strcpy(acc.history[acc.txnCount].date, date);
            acc.txnCount++;
            printf("New Balance: %.2f\n", acc.balance);
        }
        else if (choice == 2) {
            printf("Amount: ");
            scanf("%f", &amount);
            printf("Date: ");
            scanf("%s", date);
            
            float limit = 0;
            if(strcmp(acc.type, "Savings") == 0) limit = 1000;
            if(strcmp(acc.type, "Current") == 0) limit = 5000;
            if(strcmp(acc.type, "Fixed Deposit") == 0) limit = 10000;

            if (acc.balance - amount >= limit) {
                acc.balance -= amount;
                strcpy(acc.history[acc.txnCount].type, "Withdrawal");
                acc.history[acc.txnCount].amount = amount;
                strcpy(acc.history[acc.txnCount].date, date);
                acc.txnCount++;
                printf("New Balance: %.2f\n", acc.balance);
            } else {
                printf("Error: Minimum balance limit reached.\n");
            }
        }
        else if (choice == 3) {
            float interestRate = 0;
            if(strcmp(acc.type, "Savings") == 0) interestRate = 0.04;
            if(strcmp(acc.type, "Fixed Deposit") == 0) interestRate = 0.07;
            
            printf("Type: %s\nBalance: %.2f\nInterest Income: %.2f\n", acc.type, acc.balance, acc.balance * interestRate);
            printf("--- History ---\n");
            for(int i=0; i<acc.txnCount; i++) {
                printf("%s: %.2f on %s\n", acc.history[i].type, acc.history[i].amount, acc.history[i].date);
            }
        }
    } while (choice != 4);

    return 0;
}