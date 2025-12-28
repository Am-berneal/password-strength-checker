#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define DICT_SIZE 5

const char *common_passwords[DICT_SIZE] = {
    "password",
    "123456",
    "12345678",
    "qwerty",
    "abc123"
};

int is_in_dictionary(const char *password) {
    for (int i = 0; i < DICT_SIZE; i++) {
        if (strcmp(password, common_passwords[i]) == 0)
            return 1;
    }
    return 0;
}

int has_repeated_chars(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (i > 0 && password[i] == password[i - 1])
            return 1;
    }
    return 0;
}

int has_sequential_chars(const char *password) {
    for (int i = 0; password[i + 1] != '\0'; i++) {
        if (password[i + 1] == password[i] + 1)
            return 1;
    }
    return 0;
}

double calculate_entropy(const char *password) {
    int length = strlen(password);
    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;
    int possible_chars = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) has_lower = 1;
        else if (isupper(password[i])) has_upper = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else has_special = 1;
    }

    if (has_lower) possible_chars += 26;
    if (has_upper) possible_chars += 26;
    if (has_digit) possible_chars += 10;
    if (has_special) possible_chars += 32; // Approx for printable special chars

    return length * log2(possible_chars);
}

void check_password_strength(const char *password) {
    if (is_in_dictionary(password)) {
        printf("Weak: Password found in common passwords dictionary.\n");
        return;
    }

    if (has_repeated_chars(password)) {
        printf("Weak: Password has repeated characters.\n");
    }

    if (has_sequential_chars(password)) {
        printf("Weak: Password has sequential characters.\n");
    }

    double entropy = calculate_entropy(password);

    printf("Entropy estimate: %.2f bits\n", entropy);

    if (entropy < 40) {
        printf("Overall Strength: Weak\n");
    } else if (entropy < 60) {
        printf("Overall Strength: Medium\n");
    } else {
        printf("Overall Strength: Strong\n");
    }
}

int main() {
    char password[100];

    printf("Enter password to check: ");
    scanf("%99s", password);

    check_password_strength(password);

    return 0;
}
