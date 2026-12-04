#ifndef PHARMACY_H
#define PHARMACY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATALOG 3
#define MAX_CART 10

// Структура товара в каталоге
typedef struct {
    int id;
    char name[50];
    float price;
} Product;

// Структура товара в корзине
typedef struct {
    int product_id;
    char name[50];
    float price;
    int quantity;
} CartItem;

// БД
extern Product catalog[MAX_CATALOG];
extern CartItem cart[MAX_CART];
extern int cart_count;

// Функции
void initCatalog();
void printCatalog();
void addToCart(int product_id);
void removeFromCart(int product_id);
void searchAndAdd();
void printCart();

#endif