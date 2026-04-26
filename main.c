#include <stdio.h>
#include <stdlib.h>
#include "account.h"

/*
 * show_menu()
 * Displays the ATM main menu options.
 */
void show_menu(void) {
    printf("\n========================================\n");
    printf("           NEPAL BANK — MAIN MENU       \n");
    printf("========================================\n");
    printf("  1. Check Balance\n");
    printf("  2. Deposit Money\n");
    printf("  3. Withdraw Money\n");
    printf("  4. Transaction History\n");
    printf("  5. Logout\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

/*
 * main()
 * Program entry point.
 * Initializes accounts, handles login, then runs the menu loop.
 */
int main(void) {
    int choice;
    int account_idx;

    /* Step 1: Load accounts into memory */
    init_accounts();

    /* Step 2: Authenticate user */
    account_idx = login();
    if (account_idx == -1) {
        printf("\nExiting system. Goodbye.\n");
        return 1;
    }

    Account *current = &accounts[account_idx];

    /* Step 3: Main ATM menu loop */
    int running = 1;
    while (running) {
        show_menu();

        if (scanf("%d", &choice) != 1) {
            /* Clear invalid input */
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("[ERROR] Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                check_balance(current);
                break;
            case 2:
                deposit(current);
                break;
            case 3:
                withdraw(current);
                break;
            case 4:
                view_history(current);
                break;
            case 5:
                printf("\n[LOGOUT] Thank you, %s. Have a great day!\n",
                       current->name);
                printf("         Please collect your card.\n\n");
                running = 0;
                break;
            default:
                printf("[ERROR] Invalid option. Please choose 1-5.\n");
                break;
        }
    }

    return 0;
}
