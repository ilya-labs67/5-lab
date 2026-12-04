#include "pharmacy.h"
#include <stdio.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#endif

static void printMenu() {
    printf("\n=== Аптека ===\n");
    printf("1. Показать ассортимент\n");
    printf("2. Добавить в корзину (по ID)\n");
    printf("3. Удалить из корзины (по ID)\n");
    printf("4. Поиск и добавление в корзину\n");
    printf("5. Показать корзину\n");
    printf("0. Выход\n");
    printf("Выберите действие: ");
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    int choice;

    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            // Очистка буфера на случай ввода букв
            while (getchar() != '\n');
            printf("Неверный ввод! Введите число.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printCatalog();
                break;
            case 2: {
                int id;
                printf("Введите ID товара: ");
                if (scanf("%d", &id) == 1) {
                    addToCart(id);
                }
                break;
            }
            case 3: {
                int id;
                printf("Введите ID товара для удаления: ");
                if (scanf("%d", &id) == 1) {
                    removeFromCart(id);
                }
                break;
            }
            case 4:
                searchAndAdd();
                break;
            case 5:
                printCart();
                break;
            case 0:
                printf("Выход...\n");
                break;
            default:
                printf("Неверный пункт меню.\n");
        }
    } while (choice != 0);

    return 0;
}