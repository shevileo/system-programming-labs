#include <stdio.h>
#include <stdlib.h>

int main() {
    size_t size = 1024 * 1024; // 1 МБ

    char *ptr = (char *)malloc(size);
    if (ptr == NULL) {
        perror("malloc failed");
        return 1;
    }

    // Используем память
    for (size_t i = 0; i < size; i++) {
        ptr[i] = 'A';
    }

    printf("Memory allocated and used successfully\n");

    free(ptr);
    return 0;
}
