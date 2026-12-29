#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void translate(int choice) {
    char text[1000];
    FILE *fp;

    printf("Enter word or sentence: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    fp = fopen("input.txt", "w");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    fprintf(fp, "%s", text);
    fclose(fp);

    if (choice == 1) {
        system("powershell -NoProfile -Command \""
        "$t = Get-Content input.txt -Raw -Encoding UTF8;"
        "$q = [uri]::EscapeDataString($t);"
        "$r = Invoke-RestMethod "
        "('https://api.mymemory.translated.net/get?q=' "
        "+ $q + '&langpair=hi%7Cen');"
        "if ($r.responseStatus -eq 200) {"
        "$r.responseData.translatedText;"
        "$r.responseData.translatedText | "
        "Out-File history.txt -Append -Encoding utf8"
        "} else { Write-Host 'Translation failed' }\"");
    }
    else {
        system("powershell -NoProfile -Command \""
        "$t = Get-Content input.txt -Raw -Encoding UTF8;"
        "$q = [uri]::EscapeDataString($t);"
        "$r = Invoke-RestMethod "
        "('https://api.mymemory.translated.net/get?q=' "
        "+ $q + '&langpair=en%7Chi');"
        "if ($r.responseStatus -eq 200) {"
        "$r.responseData.translatedText;"
        "$r.responseData.translatedText | "
        "Out-File history.txt -Append -Encoding utf8"
        "} else { Write-Host 'Translation failed' }\"");
    }

    remove("input.txt");
}

void userPanel() {
    int choice;
    char input[20];

    while (1) {
        printf("\n===== USER PANEL =====\n");
        printf("1. Hindi to English\n");
        printf("2. English to Hindi\n");
        printf("3. Back\n");
        printf("Enter choice: ");

        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        switch (choice) {
            case 1:
                translate(1);
                break;

            case 2:
                translate(2);
                break;

            case 3:
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}

void adminPanel() {
    char password[50];
    char input[20];
    int choice;

    printf("Enter admin password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (strcmp(password, "admin123") != 0) {
        printf("Wrong password!\n");
        return;
    }

    printf("Login successful!\n");

    while (1) {
        printf("\n===== ADMIN PANEL =====\n");
        printf("1. View history\n");
        printf("2. Delete history\n");
        printf("3. Logout\n");
        printf("Enter choice: ");

        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        switch (choice) {
            case 1:
                system("powershell -NoProfile -Command "
                "\"if (Test-Path history.txt) {"
                "Get-Content history.txt -Encoding UTF8"
                "} else { Write-Host 'No history' }\"");
                break;

            case 2:
                if (remove("history.txt") == 0)
                    printf("History deleted!\n");
                else
                    printf("No history found!\n");
                break;

            case 3:
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}

int main() {
    int choice;
    char input[20];

    system("chcp 65001 > nul");

    while (1) {
        printf("\n=========================\n");
        printf("   LANGUAGE TRANSLATOR\n");
        printf("=========================\n");

        printf("1. User\n");
        printf("2. Admin\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        switch (choice) {
            case 1:
                userPanel();
                break;

            case 2:
                adminPanel();
                break;

            case 3:
                printf("Thank you!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}