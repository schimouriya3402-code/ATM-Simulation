#include <stdio.h>
#include "account.h"

/*
 * login()
 * Asks the user to select an account by ID, then enter PIN.
 * Allows MAX_ATTEMPTS tries before locking.
 * Returns the index of the authenticated account, or -1 on failure.
 */
int login(void) {
    int id, pin, attempts, i;

    printf("\n========================================\n");
    printf("         WELCOME TO NEPAL BANK ATM      \n");
    printf("========================================\n");

    /* List available accounts */
    printf("\nAvailable Accounts:\n");
    for (i = 0; i < total_accounts; i++) {
        printf("  [%d] Account ID: %d  |  %s\n",
               i + 1, accounts[i].account_id, accounts[i].name);
    }

    printf("\nEnter your Account ID: ");
    if (scanf("%d", &id) != 1) { return -1; }

    /* Find the account */
    int idx = -1;
    for (i = 0; i < total_accounts; i++) {
        if (accounts[i].account_id == id) { idx = i; break; }
    }

    if (idx == -1) {
        printf("\n[ERROR] Account ID not found.\n");
        return -1;
    }

    /* PIN verification with attempt limit */
    attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        printf("Enter PIN: ");
        if (scanf("%d", &pin) != 1) { return -1; }

        if (pin == accounts[idx].pin) {
            printf("\n[SUCCESS] Welcome, %s!\n", accounts[idx].name);
            log_transaction(&accounts[idx], "Login", 0.0f);
            return idx;
        } else {
            attempts++;
            int remaining = MAX_ATTEMPTS - attempts;
            if (remaining > 0) {
                printf("[ERROR] Wrong PIN. %d attempt(s) remaining.\n", remaining);
            }
        }
    }

    printf("\n[LOCKED] Too many wrong attempts. Card blocked.\n");
    printf("         Please contact your bank.\n");
    return -1;
}
