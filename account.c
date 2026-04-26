#include <string.h>
#include "account.h"

Account accounts[MAX_ACCOUNTS];
int     total_accounts = 0;

/*
 * init_accounts()
 * Seeds the system with 3 pre-loaded demo accounts.
 * In a real system this would read from a file/database.
 */
void init_accounts(void) {
    /* Account 1 */
    accounts[0].account_id    = 1001;
    strcpy(accounts[0].name,    "Nabin Koli");
    accounts[0].pin           = 1234;
    accounts[0].balance       = 15000.00f;
    accounts[0].history_count = 0;

    /* Account 2 */
    accounts[1].account_id    = 1002;
    strcpy(accounts[1].name,    "Diwas Upreti");
    accounts[1].pin           = 5678;
    accounts[1].balance       = 8500.50f;
    accounts[1].history_count = 0;

    /* Account 3 */
    accounts[2].account_id    = 1003;
    strcpy(accounts[2].name,    "Ramit KC");
    accounts[2].pin           = 9999;
    accounts[2].balance       = 25000.00f;
    accounts[2].history_count = 0;

    total_accounts = 3;
}
