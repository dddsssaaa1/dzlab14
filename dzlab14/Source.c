#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX_CARS 100
#define NAME_LEN 50

struct Date {
    int day;
    int month;
    int year;
};

struct Car {
    char brand[NAME_LEN];
    char manufacturer[NAME_LEN];
    char type[NAME_LEN];
    int release_year;
    struct Date reg_date;
};

void print_car(const struct Car* car) {
    printf("Марка: %s\n", car->brand);
    printf("Производитель: %s\n", car->manufacturer);
    printf("Тип: %s\n", car->type);
    printf("Год выпуска: %d\n", car->release_year);
    printf("Дата регистрации: %02d.%02d.%04d\n",
        car->reg_date.day, car->reg_date.month, car->reg_date.year);
}

void process_cars(const struct Car cars[], int n) {
    int found = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(cars[i].brand, "Ford") == 0 && cars[i].reg_date.year < 2000) {
            found++;
        }
    }

    printf("\nНайдено автомобилей марки Ford, зарегистрированных до 2000 года: %d\n", found);

    for (int i = 0; i < n; i++) {
        if (strcmp(cars[i].brand, "Ford") == 0 && cars[i].reg_date.year < 2000) {
            printf("\n");
            print_car(&cars[i]);
        }
    }
}

int readfile(const char* fname, struct Car cars[], int max) {
    FILE* in;
    int count = 0;

    if ((in = fopen(fname, "rt")) == NULL) {
        return -1;
    }

    unsigned char bom[3];
    if (fread(bom, 1, 3, in) != 3 || bom[0] != 0xEF || bom[1] != 0xBB || bom[2] != 0xBF) {
        fseek(in, 0, SEEK_SET);
    }

    while (count < max &&
        fscanf(in, "%49s %49s %49s %d %d %d %d",
            cars[count].brand, cars[count].manufacturer, cars[count].type,
            &cars[count].release_year,
            &cars[count].reg_date.day, &cars[count].reg_date.month,
            &cars[count].reg_date.year) == 7) {
        count++;
    }

    fclose(in);
    return count;
}

int main(void) {
    setlocale(LC_ALL, ".UTF8");

    struct Car cars[MAX_CARS];
    char fname[100];
    int count;

    printf("Введите имя файла с данными: ");
    scanf("%99s", fname);

    count = readfile(fname, cars, MAX_CARS);
    if (count < 0) {
        printf("Ошибка: не удалось открыть файл %s\n", fname);
        return 1;
    }

    printf("Прочитано записей из файла: %d\n", count);

    printf("\nВсе записи:\n");
    for (int i = 0; i < count; i++) {
        printf("\n");
        print_car(&cars[i]);
    }

    process_cars(cars, count);

    return 0;
}