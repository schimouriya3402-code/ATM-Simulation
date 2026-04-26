#include <stdio.h>
#include "account.h"

/*
 * check_balance()
 * Displays the current balance of the logged-in account.
 */
void check_balance(Account *acc) {
    printf("\n----------------------------------------\n");
    printf("  Account Holder : %s\n", acc->name);
    printf("  Account ID     : %d\n", acc->account_id);
    printf("  Current Balance: Rs. %.2f\n", acc->balance);
    printf("----------------------------------------\n");
}

/*
 * deposit()
 * Prompts the user for an amount and adds it to the balance.
 * Validates that the amount is positive.
 */
void deposit(Account *acc) {
    float amount;

    printf("\n--- DEPOSIT ---\n");
    printf("Enter amount to deposit (Rs.): ");
    if (scanf("%f", &amount) != 1) {
        printf("[ERROR] Invalid input.\n");
        return;
    }

    if (amount <= 0) {
        printf("[ERROR] Deposit amount must be greater than zero.\n");
        return;
    }

    acc->balance += amount;
    printf("[SUCCESS] Rs. %.2f deposited successfully.\n", amount);
    printf("          New Balance: Rs. %.2f\n", acc->balance);

    log_transaction(acc, "Deposit", amount);
    save_log_to_file(acc);
}

/*
 * withdraw()
 * Prompts the user for an amount and deducts it from the balance.
 * Validates amount > 0 and sufficient funds.
 */
void withdraw(Account *acc) {
    float amount;

    printf("\n--- WITHDRAWAL ---\n");
    printf("Enter amount to withdraw (Rs.): ");
    if (scanf("%f", &amount) != 1) {
        printf("[ERROR] Invalid input.\n");
        return;
    }

    if (amount <= 0) {
        printf("[ERROR] Withdrawal amount must be greater than zero.\n");
        return;
    }

    if (amount > acc->balance) {
        printf("[ERROR] Insufficient balance.\n");
        printf("        Available: Rs. %.2f | Requested: Rs. %.2f\n",
               acc->balance, amount);
        return;
    }

    acc->balance -= amount;
    printf("[SUCCESS] Rs. %.2f withdrawn successfully.\n", amount);
    printf("          Remaining Balance: Rs. %.2f\n", acc->balance);

    log_transaction(acc, "Withdraw", amount);
    save_log_to_file(acc);
}
