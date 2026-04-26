#include <stdio.h>
#include <string.h>
#include "account.h"

/*
 * log_transaction()
 * Appends a transaction record to the account's in-memory history array.
 */
void log_transaction(Account *acc, const char *type, float amount) {
    if (acc->history_count >= MAX_HISTORY) {
        /* Shift history left to make room (circular buffer behavior) */
        int i;
        for (i = 0; i < MAX_HISTORY - 1; i++) {
            acc->history[i] = acc->history[i + 1];
        }
        acc->history_count = MAX_HISTORY - 1;
    }

    int idx = acc->history_count;
    strncpy(acc->history[idx].type, type, sizeof(acc->history[idx].type) - 1);
    acc->history[idx].type[sizeof(acc->history[idx].type) - 1] = '\0';
    acc->history[idx].amount        = amount;
    acc->history[idx].balance_after = acc->balance;
    acc->history_count++;
}

/*
 * view_history()
 * Prints the full transaction history for the current session.
 */
void view_history(Account *acc) {
    printf("\n========================================\n");
    printf("     TRANSACTION HISTORY — %s\n", acc->name);
    printf("     Account ID: %d\n", acc->account_id);
    printf("========================================\n");

    if (acc->history_count == 0) {
        printf("  No transactions recorded yet.\n");
        printf("========================================\n");
        return;
    }

    printf("  %-5s  %-12s  %-12s  %-12s\n", "No.", "Type", "Amount(Rs.)", "Balance(Rs.)");
    printf("  -----------------------------------------------\n");

    int i;
    for (i = 0; i < acc->history_count; i++) {
        printf("  %-5d  %-12s  %-12.2f  %-12.2f\n",
               i + 1,
               acc->history[i].type,
               acc->history[i].amount,
               acc->history[i].balance_after);
    }
    printf("========================================\n");
}

/*
 * save_log_to_file()
 * Appends the latest transaction to logs.txt for external record-keeping.
 * This satisfies the requirement: "Output/logs saved externally (text files)".
 */
void save_log_to_file(Account *acc) {
    FILE *fp = fopen("logs.txt", "a");
    if (fp == NULL) {
        printf("[WARNING] Could not open logs.txt for writing.\n");
        return;
    }

    if (acc->history_count > 0) {
        int last = acc->history_count - 1;
        fprintf(fp,
                "AccountID: %d | Name: %-20s | Type: %-10s | Amount: %8.2f | Balance: %10.2f\n",
                acc->account_id,
                acc->name,
                acc->history[last].type,
                acc->history[last].amount,
                acc->history[last].balance_after);
    }

    fclose(fp);
}
