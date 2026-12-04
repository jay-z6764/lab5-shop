#include "shop.h"

void read_string(char *buffer, int size) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

void init_db(Database *db) {
    db->items = NULL;
    db->count = 0;
}

void free_db(Database *db) {
    if (db->items != NULL) {
        free(db->items);
        db->items = NULL;
    }
    db->count = 0;
}

void print_products(const Database *db) {
    if (db->count == 0) {
        printf("\nБаза данных пуста.\n");
        return;
    }
    printf("\n--- СПИСОК ТОВАРОВ ---\n");
    printf("%-5s | %-20s | %-10s | %-10s\n", "ID", "Название", "Цена", "Кол-во");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < db->count; i++) {
        printf("%-5d | %-20s | %-10.2f | %-10d\n", 
            db->items[i].id, db->items[i].name, db->items[i].price, db->items[i].quantity);
    }
    printf("--------------------------------------------------\n");
}

void add_product(Database *db) {
    Product *temp = realloc(db->items, (db->count + 1) * sizeof(Product));
    if (temp == NULL) {
        printf("Ошибка выделения памяти!\n");
        return;
    }
    db->items = temp;

    Product *new_prod = &db->items[db->count];
    printf("\n--- Добавление товара ---\n");
    printf("Введите ID (число): ");
    scanf("%d", &new_prod->id);
    
    printf("Введите название: ");
    read_string(new_prod->name, 50);
    
    printf("Введите цену: ");
    scanf("%f", &new_prod->price);
    
    printf("Введите количество: ");
    scanf("%d", &new_prod->quantity);

    db->count++;
    printf("Товар успешно добавлен!\n");
}

void search_products(const Database *db) {
    if (db->count == 0) {
        printf("База пуста, искать нечего.\n");
        return;
    }

    char search_name[50];
    float max_price;

    printf("\n--- Поиск ---\n");
    printf("Введите часть названия: ");
    read_string(search_name, 50);
    printf("Введите максимальную цену: ");
    scanf("%f", &max_price);

    int found = 0;
    printf("\n--- Результаты поиска ---\n");
    for (int i = 0; i < db->count; i++) {
        if (strstr(db->items[i].name, search_name) != NULL && db->items[i].price <= max_price) {
            printf("ID: %d | %s | Цена: %.2f | Кол-во: %d\n", 
                db->items[i].id, db->items[i].name, db->items[i].price, db->items[i].quantity);
            found++;
        }
    }
    if (found == 0) printf("Ничего не найдено.\n");
}

void delete_product(Database *db) {
    if (db->count == 0) {
        printf("База пуста.\n");
        return;
    }
    int id;
    printf("Введите ID товара для удаления: ");
    scanf("%d", &id);

    int found_idx = -1;
    for (int i = 0; i < db->count; i++) {
        if (db->items[i].id == id) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == -1) {
        printf("Товар с таким ID не найден.\n");
        return;
    }

    for (int i = found_idx; i < db->count - 1; i++) {
        db->items[i] = db->items[i + 1];
    }

    db->count--;
    if (db->count > 0) {
        db->items = realloc(db->items, db->count * sizeof(Product));
    } else {
        free(db->items);
        db->items = NULL;
    }
    printf("Товар удален.\n");
}

void edit_product(Database *db) {
    if (db->count == 0) return;
    int id;
    printf("Введите ID товара для редактирования: ");
    scanf("%d", &id);

    for (int i = 0; i < db->count; i++) {
        if (db->items[i].id == id) {
            printf("Текущее название: %s\n", db->items[i].name);
            printf("Введите новое название: ");
            read_string(db->items[i].name, 50);
            
            printf("Введите новую цену: ");
            scanf("%f", &db->items[i].price);
            
            printf("Введите новое количество: ");
            scanf("%d", &db->items[i].quantity);
            
            printf("Товар обновлен!\n");
            return;
        }
    }
    printf("Товар не найден.\n");
}

void save_to_file(const Database *db, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Ошибка открытия файла для записи.\n");
        return;
    }
    for (int i = 0; i < db->count; i++) {
        fprintf(file, "%d|%s|%f|%d\n", 
            db->items[i].id, db->items[i].name, db->items[i].price, db->items[i].quantity);
    }
    fclose(file);
    printf("Данные сохранены в %s\n", filename);
}

void load_from_file(Database *db, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Файл базы данных не найден. Создана новая база.\n");
        return;
    }

    Product temp;
    while (fscanf(file, "%d|%49[^|]|%f|%d\n", &temp.id, temp.name, &temp.price, &temp.quantity) == 4) {
        db->items = realloc(db->items, (db->count + 1) * sizeof(Product));
        db->items[db->count] = temp;
        db->count++;
    }
    fclose(file);
    printf("Успешно загружено %d товаров.\n", db->count);
}