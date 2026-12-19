#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pharmacy.h"



void init_db(DB *db) {
    db->head = NULL;
}

void free_db(DB *db) {
    Node *current = db->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    db->head = NULL;
}



void add_medicine(DB *db) {
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Ошибка памяти!\n");
        return;
    }

    printf("Введите название: "); scanf(" %[^\n]", new_node->data.name);
    printf("Введите цену: ");     scanf("%f", &new_node->data.price);
    new_node->next = NULL;

    if (db->head == NULL) {
        db->head = new_node;
    } else {
        Node *current = db->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    printf("Лекарство добавлено!\n");
}



void print_medicines(DB *db) {
    if (db->head == NULL) {
        printf("База пуста.\n");
        return;
    }

    printf("\nНазвание\t\tЦена\n");
    Node *current = db->head;
    while (current != NULL) {
        printf("%s\t\t%.2f\n",
               current->data.name,
               current->data.price);
        current = current->next;
    }
}



void edit_medicine(DB *db) {
    char name[MAX_STR];
    printf("Введите название для редактирования: ");
    scanf(" %[^\n]", name);

    Node *current = db->head;
    while (current != NULL) {
        if (strcmp(current->data.name, name) == 0) {
            printf("Введите новое название: "); scanf(" %[^\n]", current->data.name);
            printf("Введите новую цену: ");     scanf("%f", &current->data.price);
            printf("Обновлено!\n");
            return;
        }
        current = current->next;
    }
    printf("Лекарство не найдено.\n");
}



void delete_medicine(DB *db) {
    char name[MAX_STR];
    printf("Введите название для удаления: ");
    scanf(" %[^\n]", name);

    Node *current = db->head;
    Node *prev = NULL;

    while (current != NULL) {
        if (strcmp(current->data.name, name) == 0) {
            if (prev == NULL) {
                db->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            printf("Удалено!\n");
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("Лекарство не найдено.\n");
}



void search_medicines(DB *db) {
    char name_q[MAX_STR] = "";
    float min_price = 0.0f, max_price = 0.0f;
    int use_name = 0, use_price = 0;

    printf("Искать по названию? (ДА(1)/НЕТ(0)): ");
    scanf("%d", &use_name);
    if (use_name) {
        printf("Введите название: ");
        scanf(" %[^\n]", name_q);
    }

    printf("Искать по цене? (ДА(1)/НЕТ(0)): ");
    scanf("%d", &use_price);
    if (use_price) {
        printf("Введите минимальную цену: ");
        scanf("%f", &min_price);
        printf("Введите максимальную цену: ");
        scanf("%f", &max_price);
    }

    if (!use_name && !use_price) {
        printf("Не выбран ни один параметр.\n");
        return;
    }

    int found = 0;
    Node *current = db->head;
    while (current != NULL) {
        int ok = 1;
        if (use_name  && strstr(current->data.name, name_q) == NULL)          ok = 0;
        if (use_price && (current->data.price < min_price ||
                          current->data.price > max_price))                    ok = 0;
        if (ok) {
            printf("%s | %.2f\n", current->data.name, current->data.price);
            found = 1;
        }
        current = current->next;
    }
    if (!found) printf("Ничего не найдено.\n");
}



void load_from_file(DB *db, char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        Node *new_node = malloc(sizeof(Node));
        if (new_node == NULL) break;

        char *token = strtok(line, "|");
        if (token == NULL) { free(new_node); continue; }
        strncpy(new_node->data.name, token, MAX_STR - 1);
        new_node->data.name[MAX_STR - 1] = '\0';

        token = strtok(NULL, "|\n");
        if (token == NULL) { free(new_node); continue; }
        new_node->data.price = (float)atof(token);

        new_node->next = NULL;

        if (db->head == NULL) {
            db->head = new_node;
        } else {
            Node *current = db->head;
            while (current->next != NULL) current = current->next;
            current->next = new_node;
        }
    }
    fclose(f);
}

void save_to_file(DB *db, char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Не удалось открыть файл для записи.\n");
        return;
    }
    Node *current = db->head;
    while (current != NULL) {
        fprintf(f, "%s|%.2f\n", current->data.name, current->data.price);
        current = current->next;
    }
    fclose(f);
}