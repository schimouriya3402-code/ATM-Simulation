#ifndef ACCOUNT_H
#define ACCOUNT_H

#define MAX_ACCOUNTS 5
#define MAX_HISTORY  50
#define MAX_NAME_LEN 50
#define PIN_LENGTH   4
#define MAX_ATTEMPTS 3

/* ---------- Transaction record ---------- */
typedef struct {
    char type[20];   /* "Deposit", "Withdraw", "Login" */
    float amount;
    float balance_after;
} Transaction;

/* ---------- Bank account ---------- */
typedef struct {
    int   account_id;
    char  name[MAX_NAME_LEN];
    int   pin;
    float balance;
    Transaction history[MAX_HISTORY];
    int   history_count;
} Account;

/* ---------- Globals (defined in account.c) ---------- */
extern Account accounts[MAX_ACCOUNTS];
extern int     total_accounts;

/* ---------- Function prototypes ---------- */

/* account.c */
void init_accounts(void);

/* auth.c */
int  login(void);          /* returns index into accounts[], or -1 */

/* transactions.c */
void check_balance(Account *acc);
void deposit(Account *acc);
void withdraw(Account *acc);

/* history.c */
void view_history(Account *acc);
void log_transaction(Account *acc, const char *type, float amount);
void save_log_to_file(Account *acc);

#endif /* ACCOUNT_H */
