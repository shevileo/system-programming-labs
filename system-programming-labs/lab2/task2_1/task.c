#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_NUM 100

void *write_numbers(void *arg) {
    FILE *fout = fopen("output.txt", "w");
    if (!fout) {
        perror("Ошибка открытия output.txt");
        pthread_exit(NULL);
    }

    for (int i = 1; i <= MAX_NUM; i++) {
        fprintf(fout, "%d\n", i);
    }

    fclose(fout);
    printf("Поток записи завершён\n");
    pthread_exit(NULL);
}

void *count_lines(void *arg) {
    FILE *fin = fopen("input.txt", "r");
    if (!fin) {
        perror("Ошибка открытия input.txt");
        pthread_exit(NULL);
    }

    int lines = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), fin)) {
        lines++;
    }

    fclose(fin);
    printf("Поток подсчёта строк: всего %d строк\n", lines);
    pthread_exit(NULL);
}

int main() {
    pthread_t thread1, thread2;

    // Создание потоков
    if (pthread_create(&thread1, NULL, write_numbers, NULL) != 0) {
        perror("Ошибка создания потока записи");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&thread2, NULL, count_lines, NULL) != 0) {
        perror("Ошибка создания потока подсчёта строк");
        exit(EXIT_FAILURE);
    }

    // Ожидание завершения потоков
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Оба потока завершены\n");
    return 0;
}
