#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>  // this is for the  llround

// ---------- Utility ----------
static void trim_newline(char *s) {
    if (!s) return;
    size_t n = strlen(s);
    if (n && s[n-1] == '\n') s[n-1] = '\0';
}

static int read_line(char *buf, size_t sz) {
    if (!fgets(buf, (int)sz, stdin)) return 0;
    trim_newline(buf);
    return 1;
}

/* Read a menu choice (int). Returns 1 on success, 0 on EOF, and writes to *out. */
static int read_int_choice(const char *prompt, int *out) {
    char line[128];
    while (1) {
        printf("%s", prompt);
        if (!read_line(line, sizeof line)) return 0;  // EOF
        char *endptr = NULL;
        long v = strtol(line, &endptr, 10);
        // Ensure entire line is numeric (allow leading/trailing spaces)
        while (endptr && *endptr && isspace((unsigned char)*endptr)) endptr++;
        if (line[0] != '\0' && endptr && *endptr == '\0') {
            *out = (int)v;
            return 1;
        }
        printf("Invalid input. Please enter a number.\n");
    }
}

/*
 * Read a positive money amount (like 123.45) and return it in cents (>=1).
 * Returns 1 on success and writes to *cents_out; never returns 0 unless EOF.
 */
static int read_amount_cents(const char *prompt, long long *cents_out) {
    char line[256];
    while (1) {
        printf("%s", prompt);
        if (!read_line(line, sizeof line)) return 0; // EOF
        // Use strtod, then convert to cents safely
        char *endptr = NULL;
        double val = strtod(line, &endptr);
        while (endptr && *endptr && isspace((unsigned char)*endptr)) endptr++;

        if (line[0] == '\0' || (endptr && *endptr != '\0')) {
            printf("Invalid amount. Try again (e.g., 50 or 12.75).\n");
            continue;
        }
        if (val <= 0.0) {
            printf("Amount must be positive.\n");
            continue;
        }
        long long cents = llround(val * 100.0);
        if (cents <= 0) {
            printf("Amount must be at least $0.01.\n");
            continue;
        }
        *cents_out = cents;
        return 1;
    }
}

// ---------- ATM Operations ----------
static void print_balance(long long balance_cents) {
    printf("\n------------------------------\n");
    printf("Current balance: $%lld.%02lld\n",
           balance_cents / 100, llabs(balance_cents % 100));
    printf("------------------------------\n\n");
}

static void check_balance(long long balance_cents) {
    print_balance(balance_cents);
}

static void deposit(long long *balance_cents) {
    long long amt = 0;
    if (!read_amount_cents("Enter amount to deposit: $", &amt)) return;
    // Validation: positive already ensured by reader
    *balance_cents += amt;
    printf("Deposited: $%lld.%02lld\n", amt / 100, amt % 100);
    print_balance(*balance_cents);
}

static void withdraw(long long *balance_cents) {
    long long amt = 0;
    if (!read_amount_cents("Enter amount to withdraw: $", &amt)) return;
    if (amt > *balance_cents) {
        printf("Insufficient funds. You tried to withdraw $%lld.%02lld but your balance is $%lld.%02lld.\n",
               amt / 100, amt % 100,
               *balance_cents / 100, *balance_cents % 100);
        return;
    }
    *balance_cents -= amt;
    printf("Withdrew: $%lld.%02lld\n", amt / 100, amt % 100);
    print_balance(*balance_cents);
}

// ---------- Main ----------
static void print_menu(void) {
    printf("==== Simple ATM Operations ====\n");
    printf("1) Check Balance\n");
    printf("2) Deposit\n");
    printf("3) Withdraw\n");
    printf("4) Exit\n");
}

int main(void) {
    long long balance_cents = 200000;

    while (1) {
        print_menu();
        int choice = 0;
        if (!read_int_choice("Choose an option (1-4): ", &choice)) {
            // EOF or error -> exit gracefully
            printf("\nGoodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
                check_balance(balance_cents);
                break;
            case 2:
                deposit(&balance_cents);
                break;
            case 3:
                withdraw(&balance_cents);
                break;
            case 4:
                printf("Exiting... Have a nice day!\n");
                return 0;
            default:
                printf("Invalid choice. Please select 1-4.\n");
        }
    }
    return 0;
}