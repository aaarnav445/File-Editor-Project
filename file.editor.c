#include <stdio.h>
#include <stdlib.h>

void create_or_overwrite();
void view_file();
void append_to_file();

int main() {
    int choice;

    while (1) {
        printf("\n=== Simple File Editor ===\n");
        printf("1. Create/Overwrite file\n");
        printf("2. View file\n");
        printf("3. Append to file\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                create_or_overwrite();
                break;
            case 2:
                view_file();
                break;
            case 3:
                append_to_file();
                break;
            case 4:
                printf("Exiting editor.\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

void create_or_overwrite() {
    char filename[100];
    char line[1024];
    FILE *fp;

    printf("Enter filename to create/overwrite: ");
    fgets(filename, sizeof(filename), stdin);
    // remove newline from filename
    for (int i = 0; filename[i] != '\0'; i++) {
        if (filename[i] == '\n') {
            filename[i] = '\0';
            break;
        }
    }

    fp = fopen(filename, "w"); // create or overwrite[web:13][web:14]
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter text (single line, end with ENTER):\n");
    fgets(line, sizeof(line), stdin);
    fprintf(fp, "%s", line); // write text to file[web:14][web:17]

    fclose(fp);
    printf("File saved successfully.\n");
}

void view_file() {
    char filename[100];
    FILE *fp;
    int ch;

    printf("Enter filename to view: ");
    fgets(filename, sizeof(filename), stdin);
    for (int i = 0; filename[i] != '\0'; i++) {
        if (filename[i] == '\n') {
            filename[i] = '\0';
            break;
        }
    }

    fp = fopen(filename, "r"); // open for reading[web:13][web:14]
    if (fp == NULL) {
        printf("File not found or cannot be opened.\n");
        return;
    }

    printf("\n--- File Contents ---\n");
    while ((ch = fgetc(fp)) != EOF) { // read character by character[web:17]
        putchar(ch);
    }
    printf("\n--- End of File ---\n");

    fclose(fp);
}

void append_to_file() {
    char filename[100];
    char line[1024];
    FILE *fp;

    printf("Enter filename to append to: ");
    fgets(filename, sizeof(filename), stdin);
    for (int i = 0; filename[i] != '\0'; i++) {
        if (filename[i] == '\n') {
            filename[i] = '\0';
            break;
        }
    }

    fp = fopen(filename, "a"); // open for appending[web:14][web:16]
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter text to append (single line, end with ENTER):\n");
    fgets(line, sizeof(line), stdin);
    fprintf(fp, "%s", line); // append text[web:14][web:17]

    fclose(fp);
    printf("Text appended successfully.\n");
}
