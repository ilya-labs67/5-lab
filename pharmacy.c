#include "pharmacy.h"

// БД
Product catalog[MAX_CATALOG] = {
    {1, "Средство от кашля", 100.00},
    {2, "Таблетки", 40.00},
    {3, "Лирика", 315.00}
};

// Корзина
CartItem cart[MAX_CART];
int cart_count = 0;

void initCatalog() {
    
}

void printCatalog() {
    printf("\n=== Ассортимент аптеки ===\n");
    for (int i = 0; i < MAX_CATALOG; i++) {
        printf("ID: %d | %s | Цена: %.2f руб.\n", catalog[i].id, catalog[i].name, catalog[i].price);
    }
    printf("==========================\n");
}

void addToCart(int product_id) {
    // Ищем товар в каталоге
    Product* p = NULL;
    for (int i = 0; i < MAX_CATALOG; i++) {
        if (catalog[i].id == product_id) {
            p = &catalog[i];
            break;
        }
    }

    if (!p) {
        printf("Товар с ID %d не найден в каталоге.\n", product_id);
        return;
    }

    // Проверяем, есть ли уже этот товар в корзине
    for (int i = 0; i < cart_count; i++) {
        if (cart[i].product_id == product_id) {
            cart[i].quantity++;
            printf("Товар '%s' добавлен в корзину (теперь %d шт.).\n", p->name, cart[i].quantity);
            return;
        }
    }

    // Если товара еще нет в корзине, добавляем новый
    if (cart_count < MAX_CART) {
        cart[cart_count].product_id = p->id;
        strcpy(cart[cart_count].name, p->name);
        cart[cart_count].price = p->price;
        cart[cart_count].quantity = 1;
        cart_count++;
        printf("Товар '%s' добавлен в корзину.\n", p->name);
    } else {
        printf("Корзина переполнена!\n");
    }
}

void removeFromCart(int product_id) {
    for (int i = 0; i < cart_count; i++) {
        if (cart[i].product_id == product_id) {
            // Сдвигаем элементы массива, чтобы удалить товар
            for (int j = i; j < cart_count - 1; j++) {
                cart[j] = cart[j + 1];
            }
            cart_count--;
            printf("Товар удален из корзины.\n");
            return;
        }
    }
    printf("Товара с ID %d нет в корзине.\n", product_id);
}

void searchAndAdd() {
    char search_name[50];
    printf("Введите название для поиска (например, 'кашель' или 'Таблетки'): ");
    scanf(" %49[^\n]", search_name);

    int found = 0;
    for (int i = 0; i < MAX_CATALOG; i++) {
        if (strstr(catalog[i].name, search_name) != NULL) {
            printf("Найден товар: ID: %d | %s | %.2f руб.\n", catalog[i].id, catalog[i].name, catalog[i].price);
            addToCart(catalog[i].id);
            found = 1;
        }
    }

    if (!found) {
        printf("Товар не найден.\n");
    }
}

void printCart() {
    if (cart_count == 0) {
        printf("\nКорзина пуста.\n");
        return;
    }

    printf("\n=== Ваша корзина ===\n");
    float total = 0;
    for (int i = 0; i < cart_count; i++) {
        printf("ID: %d | %s | %.2f руб. x %d шт. = %.2f руб.\n", 
               cart[i].product_id, cart[i].name, cart[i].price, cart[i].quantity, cart[i].price * cart[i].quantity);
        total += cart[i].price * cart[i].quantity;
    }
    printf("Итого: %.2f руб.\n", total);
    printf("=====================\n");
}