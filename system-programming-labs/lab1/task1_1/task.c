#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#define BUFFER_SIZE 512

int main() {
    int src_fd, dest_fd;
    ssize_t bytes_read, bytes_written;
    char buffer[BUFFER_SIZE];

    // Открываем исходный файл для чтения
    src_fd = open("source.txt", O_RDONLY);
    if (src_fd == -1) {
        perror("Ошибка при открытии source.txt");
        exit(EXIT_FAILURE);
    }

    // Создаем/открываем файл назначения для записи (0777 — права доступа)
    dest_fd = open("destination.txt", O_WRONLY | O_CREAT | O_TRUNC, 0777);
    if (dest_fd == -1) {
        perror("Ошибка при открытии destination.txt");
        close(src_fd);
        exit(EXIT_FAILURE);
    }

    // Копируем данные порциями по 512 байт
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written == -1) {
            perror("Ошибка при записи в destination.txt");
            close(src_fd);
            close(dest_fd);
            exit(EXIT_FAILURE);
        }
    }

    if (bytes_read == -1) {
        perror("Ошибка при чтении source.txt");
    }

    // Закрываем файлы
    close(src_fd);
    close(dest_fd);

    printf("Копирование завершено успешно.\n");
    return 0;
}
