#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2;
    int status;

    // Создание первого дочернего процесса
    pid1 = fork();
    if (pid1 < 0) {
        perror("Ошибка при создании первого дочернего процесса");
        exit(EXIT_FAILURE);
    }

    if (pid1 == 0) {
        // Первый дочерний процесс
        printf("Первый дочерний процесс (PID=%d, PPID=%d) выполняет ps aux\n", getpid(), getppid());
        execlp("ps", "ps", "aux", NULL);
        // Если exec завершился ошибкой
        perror("Ошибка при выполнении ps aux");
        exit(EXIT_FAILURE);
    }

    // Создание второго дочернего процесса
    pid2 = fork();
    if (pid2 < 0) {
        perror("Ошибка при создании второго дочернего процесса");
        exit(EXIT_FAILURE);
    }

    if (pid2 == 0) {
        // Второй дочерний процесс
        printf("Второй дочерний процесс (PID=%d, PPID=%d) выполняет date\n", getpid(), getppid());
        execlp("date", "date", NULL);
        // Если exec завершился ошибкой
        perror("Ошибка при выполнении date");
        exit(EXIT_FAILURE);
    }

    // Родительский процесс ждёт завершения обоих дочерних процессов
    if (waitpid(pid1, &status, 0) == -1) {
        perror("Ошибка при ожидании первого дочернего процесса");
    }

    if (waitpid(pid2, &status, 0) == -1) {
        perror("Ошибка при ожидании второго дочернего процесса");
    }

    printf("Все дочерние процессы завершены.\n");
    return 0;
}
