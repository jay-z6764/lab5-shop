#ifndef SHOP_H
#define SHOP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Product;

typedef struct {
    Product *items;
    int count;
} Database;

void init_db(Database *db);
void free_db(Database *db);
void add_product(Database *db);
void print_products(const Database *db);
void search_products(const Database *db);
void delete_product(Database *db);
void edit_product(Database *db);
void save_to_file(const Database *db, const char *filename);
void load_from_file(Database *db, const char *filename);
void read_string(char (*buffer), int size);

#endif