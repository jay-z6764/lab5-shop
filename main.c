#include "shop.h"

void print_menu() {
    printf("\n=== ПРОДУКТОВЫЙ МАГАЗИН ===\n");
    printf("1. Вывести все товары\n");
    printf("2. Добавить товар\n");
    printf("3. Поиск (название + цена)\n");
    printf("4. Удалить товар\n");
    printf("5. Редактировать товар\n");
    printf("0. Выход (с сохранением)\n");
    printf("Выберите действие: ");
}

int main() {
    Database db;
    init_db(&db);
    
    load_from_file(&db, "shop_db.txt");

    int choice;
    do {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Ошибка! Введите число.\n");
            continue;
        }

        switch (choice) {
            case 1: print_products(&db); break;
            case 2: add_product(&db); break;
            case 3: search_products(&db); break;
            case 4: delete_product(&db); break;
            case 5: edit_product(&db); break;
            case 0: 
                printf("Сохранение и выход...\n");
                save_to_file(&db, "shop_db.txt");
                break;
            default: printf("Неверный пункт меню.\n");
        }
    } while (choice != 0);

    free_db(&db);
    return 0;
}