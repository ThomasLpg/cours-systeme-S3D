#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

typedef enum {
    S_START,
    S_INT,
    S_DOT_ONLY,
    S_FRAC,
    S_DOT_AFTER_INT,
    S_ERROR
} Etat;

bool est_flottant(const char *chaine) {
    Etat etat = S_START;

    for (int i = 0; chaine[i] != '\0'; i++) {
        char c = chaine[i];

        switch (etat) {
            case S_START:
                if (isdigit((unsigned char)c)) {
                    etat = S_INT;
                } else if (c == '.') {
                    etat = S_DOT_ONLY;
                } else {
                    etat = S_ERROR;
                }
                break;

            case S_INT:
                if (isdigit((unsigned char)c)) {
                    etat = S_INT;
                } else if (c == '.') {
                    etat = S_DOT_AFTER_INT;
                } else {
                    etat = S_ERROR;
                }
                break;

            case S_DOT_ONLY:
                if (isdigit((unsigned char)c)) {
                    etat = S_FRAC;
                } else {
                    etat = S_ERROR;
                }
                break;

            case S_FRAC:
                if (isdigit((unsigned char)c)) {
                    etat = S_FRAC;
                } else {
                    etat = S_ERROR;
                }
                break;

            case S_DOT_AFTER_INT:
                if (isdigit((unsigned char)c)) {
                    etat = S_FRAC;
                } else {
                    etat = S_ERROR;
                }
                break;

            case S_ERROR:
                return false;
        }
    }

    return (etat == S_FRAC || etat == S_DOT_AFTER_INT);
}

int main(void) {
    const char *tests[] = {"3.14", ".5", "12.", "42", "1.2.3", "."};
    int n = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < n; i++) {
        printf("%-6s -> %s\n", tests[i], est_flottant(tests[i]) ? "Valide" : "Invalide");
    }
    return 0;
}
