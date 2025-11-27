/* pan_generator.c
   Generates a PAN-like ID:
   - 3 random uppercase letters (A-Z)
   - one char from {P,C,G,U}
   - surname initial (first char after first space in name)
   - 4-digit random number (always printed with 4 digits, leading zeros if needed)
   - final letter derived from the user's name (checksum-like)
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

char *first_three_digit(void);
char fourth_digit(void);
char surname_letter(const char user_name[]);
int last_four_number(void);
char last_digit_number(const char user_name[]);

int main(void)
{
    char user_name[100];
    char *first3;
    char fourth;
    char surname;
    int last4;
    char checksum;

    printf("Enter your full name: ");
    if (fgets(user_name, sizeof user_name, stdin) == NULL) {
        fprintf(stderr, "Error reading name.\n");
        return 1;
    }

    // remove trailing newline if present 
    size_t len = strlen(user_name);
    if (len > 0 && user_name[len - 1] == '\n') {
        user_name[len - 1] = '\0';
    }

    // seed RNG once 
    srand((unsigned)time(NULL));

    first3 = first_three_digit();
    fourth = fourth_digit();
    surname = surname_letter(user_name);
    last4 = last_four_number();
    checksum = last_digit_number(user_name);

    // Print: AAA P S 0123 X  -> but without spaces as a single ID
    // ensure 4 digits with leading zeros using %04d
    printf("Your PAN-like ID is: %s%c%c%04d%c\n",
           first3, fourth, surname, last4, checksum);

    return 0;
}

// returns pointer to a static 4-char buffer containing 3 letters + '\0'
char *first_three_digit(void)
{
    static char ch[4];
    ch[0] = 'A' + rand() % 26;
    ch[1] = 'A' + rand() % 26;
    ch[2] = 'A' + rand() % 26;
    ch[3] = '\0';
    return ch;
}

char fourth_digit(void)
{
    char options[] = { 'P', 'C', 'G', 'U' };
    return options[rand() % 4];
}

/* returns the first letter after the first space in the name.
   If no space found, returns the first letter of the provided name (fallback). */
char surname_letter(const char user_name[])
{
    const char *p = strchr(user_name, ' ');
    if (p != NULL && *(p + 1) != '\0') {
        return *(p + 1);
    }
    /* fallback: return first non-space char (if any) */
    for (size_t i = 0; user_name[i] != '\0'; ++i) {
        if (user_name[i] != ' ') return user_name[i];
    }
    return 'X'; /* ultimate fallback if name somehow empty */
}

int last_four_number(void)
{
    return rand() % 10000; /* 0..9999 */
}

/* checksum-like final letter: sum of all chars in name mod 26 -> 'A'..'Z' */
char last_digit_number(const char user_name[])
{
    unsigned long sum = 0;
    for (size_t i = 0; user_name[i] != '\0'; ++i) {
        sum += (unsigned char)user_name[i];
    }
    return (char)((sum % 26) + 'A');
}
