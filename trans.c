#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
 
#define MAX 100 
 
// Structure definition 
struct clientData { 
    unsigned int acctNum; 
    char lastName[15]; 
    char firstName[10]; 
    double balance; 
    int pin; 
    int attempts; 
    double lastTransaction; 
}; 
 
// Function prototypes 
unsigned int menu(); 
void newAccount(FILE *); 
void viewAccount(FILE *); 
void updateAccount(FILE *); 
void deleteAccount(FILE *); 
void listAll(FILE *); 
void transfer(FILE *); 
void totalBalance(FILE *); 
void addInterest(FILE *); 
void highestBalance(FILE *); 
void resetPin(FILE *); 
 
// Main function 
int main() { 
    FILE *fp; 
 
    if ((fp = fopen("credit.dat", "rb+")) == NULL) { 
        printf("File not found!\n"); 
        exit(1); 
    } 
 
    int choice; 
 
    while ((choice = menu()) != 11) { 
        switch (choice) { 
            case 1: newAccount(fp); break; 
            case 2: viewAccount(fp); break; 
            case 3: updateAccount(fp); break; 
            case 4: deleteAccount(fp); break; 
            case 5: listAll(fp); break; 
            case 6: transfer(fp); break; 
            case 7: totalBalance(fp); break; 
            case 8: addInterest(fp); break; 
            case 9: highestBalance(fp); break; 
            case 10: resetPin(fp); break; 
            default: printf("Invalid choice\n"); 
        } 
    } 
 
    fclose(fp); 
    return 0; 
} 
 
// Menu function 
unsigned int menu() { 
    int ch; 
 
    printf("\n===== BANK MENU =====\n"); 
    printf("1. Create New Account\n"); 
    printf("2. View Account\n"); 
    printf("3. Update Account\n"); 
    printf("4. Delete Account\n"); 
    printf("5. List All Accounts\n"); 
    printf("6. Transfer Money\n"); 
    printf("7. Total Bank Balance\n"); 
    printf("8. Add Interest\n"); 
    printf("9. Highest Balance Account\n"); 
    printf("10. Reset PIN\n"); 
    printf("11. Exit\n"); 
    printf("Enter choice: "); 
 
    scanf("%d", &ch); 
    return ch; 
} 
 
// Create new account 
void newAccount(FILE *fp) { 
    struct clientData c = {0}; 
    int acc; 
 
    printf("Enter account number: "); 
    scanf("%d", &acc); 
 
    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET); 
    fread(&c, sizeof(c), 1, fp); 
 
    if (c.acctNum != 0) { 
        printf("Account already exists!\n"); 
        return; 
    } 
 
    printf("Enter lastname firstname balance PIN:\n"); 
    scanf("%s %s %lf %d", 
          c.lastName, c.firstName, 
          &c.balance, &c.pin); 
 
    c.acctNum = acc; 
    c.attempts = 0; 
 
    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET); 
    fwrite(&c, sizeof(c), 1, fp); 
} 
 
// View account 
void viewAccount(FILE *fp) { 
    struct clientData c; 
    int acc, pin; 
 
    printf("Enter account number: "); 
    scanf("%d", &acc); 
 
    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET); 
    fread(&c, sizeof(c), 1, fp); 
 
    if (c.acctNum == 0) { 
        printf("Account not found\n"); 
        return; 
    } 
 
    printf("Enter PIN: "); 
    scanf("%d", &pin); 
 
    if (pin != c.pin) { 
        c.attempts++; 
        printf("Wrong PIN!\n"); 
 
        if (c.attempts >= 3) 
            printf("Account locked!\n"); 
 
        fseek(fp, -(long)sizeof(c), SEEK_CUR); 
        fwrite(&c, sizeof(c), 1, fp); 
        return; 
    } 
 
    c.attempts = 0; 
 
    printf("\nAccount Details:\n"); 
    printf("%d %s %s %.2f\n", 
           c.acctNum, c.lastName, 
           c.firstName, c.balance); 
 
    fseek(fp, -(long)sizeof(c), SEEK_CUR); 
    fwrite(&c, sizeof(c), 1, fp); 
} 
 
// Update account 
void updateAccount(FILE *fp) { 
    struct clientData c; 
    int acc; 
    double amt; 
 
    printf("Enter account number: "); 
    scanf("%d", &acc); 
 
    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET); 
    fread(&c, sizeof(c), 1, fp); 
 
    if (c.acctNum == 0) { 
        printf("Account not found\n"); 
        return; 
    } 
 
    printf("Enter amount (+/-): "); 
    scanf("%lf", &amt); 
 
    c.balance += amt; 
    c.lastTransaction = amt; 
 
    fseek(fp, -(long)sizeof(c), SEEK_CUR); 
    fwrite(&c, sizeof(c), 1, fp); 
} 
 
// Delete account 
void deleteAccount(FILE *fp) { 
    struct clientData c = {0}; 
    int acc; 
 
    printf("Enter account number to delete: "); 
    scanf("%d", &acc); 
 
    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET); 
    fwrite(&c, sizeof(c), 1, fp); 
 
    printf("Account deleted\n"); 
} 
 
// List all accounts 
void listAll(FILE *fp) { 
    struct clientData c; 
 
    rewind(fp); 
    printf("\n--- All Accounts ---\n"); 
 
    while (fread(&c, sizeof(c), 1, fp)) { 
        if (c.acctNum != 0) { 
            printf("%d %s %s %.2f\n", 
                   c.acctNum, 
                   c.lastName, 
                   c.firstName, 
                   c.balance); 
        } 
    } 
} 
 
// Transfer money 
void transfer(FILE *fp) { 
    int a, b; 
    double amt; 
    struct clientData c1, c2; 
 
    printf("From account: "); 
    scanf("%d", &a); 
 
    printf("To account: "); 
    scanf("%d", &b); 
 
    printf("Amount: "); 
    scanf("%lf", &amt); 
 
    fseek(fp, (a - 1) * sizeof(c1), SEEK_SET); 
    fread(&c1, sizeof(c1), 1, fp); 
 
    fseek(fp, (b - 1) * sizeof(c2), SEEK_SET); 
    fread(&c2, sizeof(c2), 1, fp); 
 
    if (c1.balance < amt) { 
        printf("Insufficient funds\n"); 
        return; 
    } 
 
    c1.balance -= amt; 
    c2.balance += amt; 
 
    fseek(fp, (a - 1) * sizeof(c1), SEEK_SET); 
    fwrite(&c1, sizeof(c1), 1, fp); 
 
    fseek(fp, (b - 1) * sizeof(c2), SEEK_SET); 
    fwrite(&c2, sizeof(c2), 1, fp); 
 
    printf("Transfer successful\n"); 
} 
 
// Total balance 
void totalBalance(FILE *fp) { 
    struct clientData c; 
    double total = 0; 
 
    rewind(fp); 
 
    while (fread(&c, sizeof(c), 1, fp)) { 
        if (c.acctNum != 0) 
            total += c.balance; 
    } 
 
    printf("Total bank balance: %.2f\n", total); 
} 
 
// Add interest 
void addInterest(FILE *fp) { 
    struct clientData c; 
    double rate = 0.05; 
 
    rewind(fp); 
 
    while (fread(&c, sizeof(c), 1, fp)) { 
        if (c.acctNum != 0) { 
            c.balance += c.balance * rate; 
 
            fseek(fp, -(long)sizeof(c), SEEK_CUR); 
            fwrite(&c, sizeof(c), 1, fp); 
        } 
    } 
 
    printf("Interest added to all accounts\n"); 
} 
 
// Highest balance 
void highestBalance(FILE *fp) { 
    struct clientData c, max = {0}; 
 
    rewind(fp); 
 
    while (fread(&c, sizeof(c), 1, fp)) { 
        if (c.acctNum != 0 && c.balance > max.balance) 
            max = c; 
    } 
 
    printf("Highest balance account:\n"); 
    printf("%d %s %.2f\n", 
           max.acctNum, 
           max.lastName, 
           max.balance); 
} 
 
// Reset PIN 
void resetPin(FILE *fp) { 
    struct clientData c; 
    int acc, newPin; 
 
    printf("Enter account number: "); 
    scanf("%d", &acc); 
 
    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET); 
    fread(&c, sizeof(c), 1, fp); 
 
    if (c.acctNum == 0) { 
        printf("Account not found\n"); 
        return; 
    } 
 
    printf("Enter new PIN: "); 
    scanf("%d", &newPin); 
 
    c.pin = newPin; 
 
    fseek(fp, -(long)sizeof(c), SEEK_CUR); 
    fwrite(&c, sizeof(c), 1, fp); 
 
    printf("PIN updated successfully\n"); 
}