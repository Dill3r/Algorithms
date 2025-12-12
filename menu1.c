#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int choice;
    char cmd[256];
    char program[32];
    char filename[128];

    while (1) {
        printf("============== МЕНЮ ЛАБОРАТОРНЫХ РАБОТ ==============\n");
        printf("1 — Лабораторная №1\n");
        printf("2 — Лабораторная №2\n");
        printf("3 — Лабораторная №3\n");
        printf("4 — Лабораторная №4\n");
        printf("5 — Лабораторная №5\n");
        printf("0 — Выход\n");
        printf("Ваш выбор: ");

        scanf("%d", &choice);
        getchar(); // удаляем \n

        if (choice == 0) {
            printf("Выход...\n");
            break;
        }

        switch (choice) {

            case 1:
                strcpy(program, "alg1");

                printf("Введите имя файла (например test.c): ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0'; // убрать \n

                break;

            case 2:
                strcpy(program, "alg2");
                filename[0] = '\0';
                break;

            case 3:
                strcpy(program, "alg3");
                filename[0] = '\0';
                break;

            case 4:
                strcpy(program, "alg4");
                filename[0] = '\0';
                break;

            case 5:
                strcpy(program, "alg5");
                filename[0] = '\0';
                break;

            default:
                printf("Ошибка выбора!\n");
                continue;
        }

        // --- КРОССПЛАТФОРМЕННЫЙ ЗАПУСК ---
#ifdef _WIN32
        if (filename[0] != '\0')
            snprintf(cmd, sizeof(cmd), "%s.exe %s", program, filename);
        else
            snprintf(cmd, sizeof(cmd), "%s.exe", program);
#else
        if (filename[0] != '\0')
            snprintf(cmd, sizeof(cmd), "./%s %s", program, filename);
        else
            snprintf(cmd, sizeof(cmd), "./%s", program);
#endif
        // ----------------------------------

        int r = system(cmd);
        if (r == -1)
            printf("Ошибка запуска программы: %s\n", cmd);

        printf("\nНажмите Enter чтобы продолжить...");
        getchar();
    }

    return 0;
}

