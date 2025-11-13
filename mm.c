#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_TRANSACTIONS 1000
#define PIN_LENGTH 4

// Structure definitions
typedef struct {
    char phone[12];
    char name[50];
    char pin[PIN_LENGTH + 1];
    float balance;
    int is_active;
} User;

typedef struct {
    char from_phone[12];
    char to_phone[12];
    float amount;
    char timestamp[20];
    char type[20]; // "DEPOSIT", "WITHDRAWAL", "TRANSFER"
} Transaction;

// Global arrays
User users[MAX_USERS];
Transaction transactions[MAX_TRANSACTIONS];
int user_count = 0;
int transaction_count = 0;

// Function prototypes
void initializeSystem();
int findUserByPhone(const char* phone);
int authenticateUser(const char* phone, const char* pin);
void registerUser();
void userLogin();
void mainMenu(const char* phone);
void checkBalance(const char* phone);
void depositMoney(const char* phone);
void withdrawMoney(const char* phone);
void transferMoney(const char* from_phone);
void viewTransactionHistory(const char* phone);
void changePIN(const char* phone);
void generateTimestamp(char* buffer);
void saveTransaction(const char* from, const char* to, float amount, const char* type);

int main() {
    initializeSystem();
    int choice;
    
    printf("=== MOBILE MONEY APPLICATION ===\n");
    
    while(1) {
        printf("\n1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                registerUser();
                break;
            case 2:
                userLogin();
                break;
            case 3:
                printf("Thank you for using our Mobile Money service!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

void initializeSystem() {
    // Initialize with some sample users
    strcpy(users[0].phone, "255123456789");
    strcpy(users[0].name, "John Doe");
    strcpy(users[0].pin, "1234");
    users[0].balance = 1000.0;
    users[0].is_active = 1;
    
    strcpy(users[1].phone, "255987654321");
    strcpy(users[1].name, "Jane Smith");
    strcpy(users[1].pin, "5678");
    users[1].balance = 500.0;
    users[1].is_active = 1;
    
    user_count = 2;
    
    printf("System initialized with %d users\n", user_count);
}

int findUserByPhone(const char* phone) {
    for(int i = 0; i < user_count; i++) {
        if(strcmp(users[i].phone, phone) == 0 && users[i].is_active) {
            return i;
        }
    }
    return -1;
}

int authenticateUser(const char* phone, const char* pin) {
    int user_index = findUserByPhone(phone);
    if(user_index != -1 && strcmp(users[user_index].pin, pin) == 0) {
        return user_index;
    }
    return -1;
}

void registerUser() {
    if(user_count >= MAX_USERS) {
        printf("System cannot accept more users!\n");
        return;
    }
    
    User new_user;
    
    printf("\n=== USER REGISTRATION ===\n");
    
    printf("Enter phone number (11 digits): ");
    scanf("%s", new_user.phone);
    
    // Check if user already exists
    if(findUserByPhone(new_user.phone) != -1) {
        printf("User with this phone number already exists!\n");
        return;
    }
    
    printf("Enter full name: ");
    getchar(); // Clear input buffer
    fgets(new_user.name, sizeof(new_user.name), stdin);
    new_user.name[strcspn(new_user.name, "\n")] = 0; // Remove newline
    
    printf("Set 4-digit PIN: ");
    scanf("%s", new_user.pin);
    
    if(strlen(new_user.pin) != PIN_LENGTH) {
        printf("PIN must be exactly 4 digits!\n");
        return;
    }
    
    new_user.balance = 0.0;
    new_user.is_active = 1;
    
    users[user_count] = new_user;
    user_count++;
    
    printf("\nRegistration successful!\n");
    printf("Welcome %s! Your account has been created.\n", new_user.name);
}

void userLogin() {
    char phone[12];
    char pin[PIN_LENGTH + 1];
    
    printf("\n=== USER LOGIN ===\n");
    printf("Enter phone number: ");
    scanf("%s", phone);
    printf("Enter PIN: ");
    scanf("%s", pin);
    
    int user_index = authenticateUser(phone, pin);
    if(user_index != -1) {
        printf("\nLogin successful! Welcome back, %s!\n", users[user_index].name);
        mainMenu(phone);
    } else {
        printf("Invalid phone number or PIN!\n");
    }
}

void mainMenu(const char* phone) {
    int user_index = findUserByPhone(phone);
    if(user_index == -1) return;
    
    int choice;
    
    while(1) {
        printf("\n=== MAIN MENU ===\n");
        printf("Welcome, %s\n", users[user_index].name);
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Money\n");
        printf("5. Transaction History\n");
        printf("6. Change PIN\n");
        printf("7. Logout\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                checkBalance(phone);
                break;
            case 2:
                depositMoney(phone);
                break;
            case 3:
                withdrawMoney(phone);
                break;
            case 4:
                transferMoney(phone);
                break;
            case 5:
                viewTransactionHistory(phone);
                break;
            case 6:
                changePIN(phone);
                break;
            case 7:
                printf("Logged out successfully!\n");
                return;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

void checkBalance(const char* phone) {
    int user_index = findUserByPhone(phone);
    if(user_index != -1) {
        printf("\n=== ACCOUNT BALANCE ===\n");
        printf("Account: %s\n", users[user_index].name);
        printf("Phone: %s\n", users[user_index].phone);
        printf("Current Balance: $%.2f\n", users[user_index].balance);
    }
}

void depositMoney(const char* phone) {
    int user_index = findUserByPhone(phone);
    if(user_index == -1) return;
    
    float amount;
    printf("\n=== DEPOSIT MONEY ===\n");
    printf("Enter amount to deposit: $");
    scanf("%f", &amount);
    
    if(amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }
    
    users[user_index].balance += amount;
    saveTransaction("SYSTEM", phone, amount, "DEPOSIT");
    
    printf("Deposit successful!\n");
    printf("New balance: $%.2f\n", users[user_index].balance);
}

void withdrawMoney(const char* phone) {
    int user_index = findUserByPhone(phone);
    if(user_index == -1) return;
    
    float amount;
    printf("\n=== WITHDRAW MONEY ===\n");
    printf("Enter amount to withdraw: $");
    scanf("%f", &amount);
    
    if(amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }
    
    if(amount > users[user_index].balance) {
        printf("Insufficient balance!\n");
        return;
    }
    
    users[user_index].balance -= amount;
    saveTransaction(phone, "SYSTEM", amount, "WITHDRAWAL");
    
    printf("Withdrawal successful!\n");
    printf("New balance: $%.2f\n", users[user_index].balance);
}

void transferMoney(const char* from_phone) {
    int from_index = findUserByPhone(from_phone);
    if(from_index == -1) return;
    
    char to_phone[12];
    float amount;
    
    printf("\n=== TRANSFER MONEY ===\n");
    printf("Enter recipient's phone number: ");
    scanf("%s", to_phone);
    
    if(strcmp(from_phone, to_phone) == 0) {
        printf("Cannot transfer to yourself!\n");
        return;
    }
    
    int to_index = findUserByPhone(to_phone);
    if(to_index == -1) {
        printf("Recipient not found!\n");
        return;
    }
    
    printf("Enter amount to transfer: $");
    scanf("%f", &amount);
    
    if(amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }
    
    if(amount > users[from_index].balance) {
        printf("Insufficient balance!\n");
        return;
    }
    
    // Perform transfer
    users[from_index].balance -= amount;
    users[to_index].balance += amount;
    saveTransaction(from_phone, to_phone, amount, "TRANSFER");
    
    printf("Transfer successful!\n");
    printf("Transferred $%.2f to %s\n", amount, users[to_index].name);
    printf("Your new balance: $%.2f\n", users[from_index].balance);
}

void viewTransactionHistory(const char* phone) {
    printf("\n=== TRANSACTION HISTORY ===\n");
    int found = 0;
    
    for(int i = 0; i < transaction_count; i++) {
        if(strcmp(transactions[i].from_phone, phone) == 0 || 
           strcmp(transactions[i].to_phone, phone) == 0) {
            printf("Time: %s\n", transactions[i].timestamp);
            printf("Type: %s\n", transactions[i].type);
            
            if(strcmp(transactions[i].type, "DEPOSIT") == 0) {
                printf("Amount: +$%.2f\n", transactions[i].amount);
            } else if(strcmp(transactions[i].type, "WITHDRAWAL") == 0) {
                printf("Amount: -$%.2f\n", transactions[i].amount);
            } else if(strcmp(transactions[i].type, "TRANSFER") == 0) {
                if(strcmp(transactions[i].from_phone, phone) == 0) {
                    printf("To: %s\n", transactions[i].to_phone);
                    printf("Amount: -$%.2f\n", transactions[i].amount);
                } else {
                    printf("From: %s\n", transactions[i].from_phone);
                    printf("Amount: +$%.2f\n", transactions[i].amount);
                }
            }
            printf("----------------------------\n");
            found = 1;
        }
    }
    
    if(!found) {
        printf("No transactions found.\n");
    }
}

void changePIN(const char* phone) {
    int user_index = findUserByPhone(phone);
    if(user_index == -1) return;
    
    char current_pin[PIN_LENGTH + 1];
    char new_pin[PIN_LENGTH + 1];
    char confirm_pin[PIN_LENGTH + 1];
    
    printf("\n=== CHANGE PIN ===\n");
    printf("Enter current PIN: ");
    scanf("%s", current_pin);
    
    if(strcmp(users[user_index].pin, current_pin) != 0) {
        printf("Incorrect current PIN!\n");
        return;
    }
    
    printf("Enter new 4-digit PIN: ");
    scanf("%s", new_pin);
    
    if(strlen(new_pin) != PIN_LENGTH) {
        printf("PIN must be exactly 4 digits!\n");
        return;
    }
    
    printf("Confirm new PIN: ");
    scanf("%s", confirm_pin);
    
    if(strcmp(new_pin, confirm_pin) != 0) {
        printf("PINs do not match!\n");
        return;
    }
    
    strcpy(users[user_index].pin, new_pin);
    printf("PIN changed successfully!\n");
}

void generateTimestamp(char* buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", t);
}

void saveTransaction(const char* from, const char* to, float amount, const char* type) {
    if(transaction_count >= MAX_TRANSACTIONS) {
        printf("Transaction history full!\n");
        return;
    }
    
    Transaction new_transaction;
    strcpy(new_transaction.from_phone, from);
    strcpy(new_transaction.to_phone, to);
    new_transaction.amount = amount;
    strcpy(new_transaction.type, type);
    generateTimestamp(new_transaction.timestamp);
    
    transactions[transaction_count] = new_transaction;
    transaction_count++;
}
