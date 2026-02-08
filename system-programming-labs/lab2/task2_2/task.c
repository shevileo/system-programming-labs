#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define FILE_NAME "shared.txt"

// Создаём мьютекс
pthread_mutex_t file_mutex;

void *write_numbers1(void *arg) {
    FILE *f = fopen(FILE_NAME, "a");
    if (!f) {
        perror("Ошибка открытия shared.txt");
        pthread_exit(NULL);
    }

    for (int i = 1; i <= 50; i++) {
        // Блокируем мьютекс перед записью
        pthread_mutex_lock(&file_mutex);
        fprintf(f, "%d\n", i);
        pthread_mutex_unlock(&file_mutex);
    }

    fclose(f);
    pthread_exit(NULL);
}

void *write_numbers2(void *arg) {
    FILE *f = fopen(FILE_NAME, "a");
    if (!f) {
        perror("Ошибка открытия shared.txt");
        pthread_exit(NULL);
    }

    for (int i = 51; i <= 100; i++) {
        pthread_mutex_lock(&file_mutex);
        fprintf(f, "%d\n", i);
        pthread_mutex_unlock(&file_mutex);
    }

    fclose(f);
    pthread_exit(NULL);
}

int main() {
    pthread_t thread1, thread2;

    // Инициализация мьютекса
    if (pthread_mutex_init(&file_mutex, NULL) != 0) {
        perror("Ошибка инициализации мьютекса");
        return 1;
    }

    // Удаляем файл перед началом, если существует
    remove(FILE_NAME);

    // Создание потоков
    pthread_create(&thread1, NULL, write_numbers1, NULL);
    pthread_create(&thread2, NULL, write_numbers2, NULL);

    // Ожидание завершения потоков
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Уничтожение мьютекса
    pthread_mutex_destroy(&file_mutex);

    printf("Оба потока завершены. Числа записаны в %s\n", FILE_NAME);
    return 0;
}
