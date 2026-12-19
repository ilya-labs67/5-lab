#ifndef PHARMACY_H
#define PHARMACY_H

#define MAX_STR 100

typedef struct {
    char  name[MAX_STR];
    float price;
} Medicine;

typedef struct Node {
    Medicine data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} DB;

void init_db(DB *db);
void free_db(DB *db);
void add_medicine(DB *db);
void print_medicines(DB *db);
void edit_medicine(DB *db);
void delete_medicine(DB *db);
void search_medicines(DB *db);
void load_from_file(DB *db, char *filename);
void save_to_file(DB *db, char *filename);

#endif