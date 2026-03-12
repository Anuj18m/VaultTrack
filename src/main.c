#include <stdio.h>

struct Account {
    int accountNumber;
    char name[50];
    float balance;
};

struct Account bank[100];
int totalAccounts = 0;
FILE *fp;

void createAccount();
void displayAccounts();
void depositMoney();
void withdrawMoney();
void saveAccounts();
void loadAccounts();

int main() {

    loadAccounts();

    int choice;

    while(1) {

        printf("\n--- VaultTrack Banking System ---\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. View All Accounts\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                printf("Check balance selected\n");
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}

void createAccount() {

    printf("\nEnter Account Number: ");
    scanf("%d", &bank[totalAccounts].accountNumber);

    printf("Enter Customer Name: ");
    scanf("%s", bank[totalAccounts].name);

    printf("Enter Initial Balance: ");
    scanf("%f", &bank[totalAccounts].balance);

    totalAccounts++;

    saveAccounts();

    printf("\nAccount created successfully!\n");
}

void displayAccounts() {

    if(totalAccounts == 0) {
        printf("\nNo accounts found.\n");
        return;
    }

    printf("\n--- Account List ---\n");

    for(int i = 0; i < totalAccounts; i++) {

        printf("\nAccount Number: %d", bank[i].accountNumber);
        printf("\nCustomer Name: %s", bank[i].name);
        printf("\nBalance: %.2f\n", bank[i].balance);

        printf("------------------------\n");
    }
}

void depositMoney() {

    int accNo;
    float amount;
    int found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    for(int i = 0; i < totalAccounts; i++) {

        if(bank[i].accountNumber == accNo) {

            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            bank[i].balance += amount;

            saveAccounts();

            printf("\nDeposit Successful!");
            printf("\nUpdated Balance: %.2f\n", bank[i].balance);

            found = 1;
            break;
        }
    }

    if(found == 0) {
        printf("\nAccount not found.\n");
    }
}

void withdrawMoney() {

    int accNo;
    float amount;
    int found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    for(int i = 0; i < totalAccounts; i++) {

        if(bank[i].accountNumber == accNo) {

            printf("Enter Withdrawal Amount: ");
            scanf("%f", &amount);

            if(bank[i].balance >= amount) {

                bank[i].balance -= amount;

                saveAccounts();

                printf("\nWithdrawal Successful!");
                printf("\nRemaining Balance: %.2f\n", bank[i].balance);

            } else {

                printf("\nInsufficient Balance.\n");

            }

            found = 1;
            break;
        }
    }

    if(found == 0) {
        printf("\nAccount not found.\n");
    }
}

void saveAccounts() {

    fp = fopen("../data/accounts.dat", "wb");

    if(fp == NULL) {
        printf("Error saving data\n");
        return;
    }

    fwrite(bank, sizeof(struct Account), totalAccounts, fp);

    fclose(fp);
}

void loadAccounts() {

    fp = fopen("../data/accounts.dat", "rb");

    if(fp == NULL) {
        totalAccounts = 0;
        return;
    }

    totalAccounts = fread(bank, sizeof(struct Account), 100, fp);

    fclose(fp);
}
