#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t running = 1;

/* Обработчик SIGALRM */
void handle_alarm(int sig) {
    const char msg[] = "Alarm received\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
}

/* Обработчик SIGINT */
void handle_sigint(int sig) {
    const char msg[] = "SIGINT received. Exiting...\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    running = 0;
}

int main() {
    /* Установка обработчиков сигналов */
    signal(SIGALRM, handle_alarm);
    signal(SIGINT, handle_sigint);

    /* Устанавливаем будильник на 10 секунд */
    alarm(10);

    /* Программа "спит" до 60 секунд */
    while (running) {
        sleep(60);
    }

    return 0;
}
