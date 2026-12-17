#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_LEN 64
#define MSG_LEN 256

int main(void) {
    setlocale(LC_ALL,"RUS");

    char user1[NAME_LEN];
    char user2[NAME_LEN];
    char msg[MSG_LEN];
    int turn = 0;

    printf("Введите имя первого участника (без пробелов, через _): ");
    if (scanf("%63s", user1) != 1) {
        return 1;
    }

    printf("Введите имя второго участника (без пробелов, через _): ");
    if (scanf("%63s", user2) != 1) {
        return 1;
    }

    printf("Чат начат. Для выхода введите /quit\n");

    while (1) {
        const char* current_user = (turn % 2 == 0) ? user1 : user2;
        printf("%s: ", current_user);

        if (scanf("%255s", msg) != 1) {
            break;
        }

        if (strcmp(msg, "/quit") == 0) {
            printf("Чат завершён.\n");
            break;
        }

        time_t now = time(NULL);
        struct tm* tm_info = localtime(&now);
        char time_buf[16];
        strftime(time_buf, sizeof(time_buf), "%H:%M:%S", tm_info);

        FILE* f = fopen("chat.txt", "a");
        if (f == NULL) {
            perror("Ошибка открытия chat.txt");
            return 1;
        }

        fprintf(f, "[%s] %s: %s\n", time_buf, current_user, msg);
        fclose(f);

        turn++;
    }

    return 0;
}
