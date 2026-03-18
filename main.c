#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

/* Функція імітує запис даних із механізмом захисту від збоїв.
   Використовується принцип: запис у тимчасовий файл + атомарна заміна (rename). */
void simulate_crash_and_save(const char *filename, const char *data) {
    char temp_filename[256];
    snprintf(temp_filename, sizeof(temp_filename), "%s.tmp", filename);

    // Створюємо тимчасовий файл
    int fd = open(temp_filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Помилка при створенні тимчасового файлу");
        return;
    }

    printf("[INFO] Запис розпочато у тимчасовий файл: %s\n", temp_filename);

    // Симулюємо запис частини даних
    size_t len = strlen(data);
    if (write(fd, data, len / 2) < 0) {
        perror("Помилка запису");
        close(fd);
        return;
    }

    // Імітація критичного збою
    printf("[CRASH] Відбувся збій живлення або помилка сегментації!\n");
    printf("[INFO] Програма завершується ПЕРЕД командою rename().\n");
    
    // Закриваємо дескриптор, але НЕ викликаємо rename()
    close(fd); 
    exit(EXIT_FAILURE); 
    // --------------------------------

    // Код нижче ніколи не виконається в цій симуляції:
    write(fd, data + (len / 2), len - (len / 2));
    fsync(fd); // Гарантуємо, що дані фізично на диску
    close(fd);
    rename(temp_filename, filename); // Атомарна операція
}

int main() {
    const char *target_file = "data.txt";
    const char *secure_data = "Це дуже важливі дані, які мають бути збережені цілісно.";

    // Створюємо початковий стан файлу
    int fd = open(target_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    const char *old_msg = "Початкові (старі) дані.\n";
    write(fd, old_msg, strlen(old_msg));
    close(fd);

    printf("--- Початковий стан: %s містить старі дані ---\n", target_file);
    
    // Викликаємо функцію, яка "впаде"
    simulate_crash_and_save(target_file, secure_data);

    return 0;
}
