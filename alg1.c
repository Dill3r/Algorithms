#include <stdio.h>

int is_separator(char c) {
    return (c == '\0' || c == ' ' || c == '\t' ||
            c == ',' || c == '.' || c == '!' ||
            c == '?' || c == ';' || c == ':' || c == '\n');
}

int main() {
    char str[256];

    printf("Введите строку: ");
    if (fgets(str, sizeof(str), stdin) == NULL) return 1;

    char *p = str;
    while (*p != '\0') {
        if (*p == ',') {
            char *after = p + 1;

            // пропускаем пробелы
            while (*after == ' ' || *after == '\t') after++;

            // если есть слово после запятой — ищем его конец
            if (*after != '\0' && !is_separator(*after)) {
                char *q = after;
                while (!is_separator(*q)) q++;

                // сдвигаем остаток строки влево
                char *dst = after;
                char *src = q;
                while ((*dst++ = *src++) != '\0');
            }
        }
        p++;
    }

    printf("Результат: %s\n", str);
    return 0;
}


