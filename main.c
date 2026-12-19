#include <stdio.h>
#include "pharmacy.h"

int main(void) {
    DB db;
    init_db(&db);
    char filename[] = "pharmacy_db.txt";

    load_from_file(&db, filename);

    int choice;
    while (1) {
        printf("\n    МЕНЮ    \n");
        printf("1. Вывести все\n");
        printf("2. Добавить\n");
        printf("3. Редактировать\n");
        printf("4. Удалить\n");
        printf("5. Поиск\n");
        printf("6. Сохранить\n");
        printf("0. Выход\n");
        printf("Введите номер: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Неверный ввод!\n");
            continue;
        }

        if (choice == 1) print_medicines(&db);
        else if (choice == 2) add_medicine(&db);
        else if (choice == 3) edit_medicine(&db);
        else if (choice == 4) delete_medicine(&db);
        else if (choice == 5) search_medicines(&db);
        else if (choice == 6) { save_to_file(&db, filename); printf("Сохранено.\n"); }
        else if (choice == 0) {
            save_to_file(&db, filename);
            printf("Сохранено. Выход.\n");
            break;
        }
        else printf("Неверный ввод!\n");
    }

    free_db(&db);
    return 0;
}