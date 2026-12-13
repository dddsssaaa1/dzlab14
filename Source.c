#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define MAX_SIZE 100

int* treeMax(int* a, int n);

int main(void) {
	int a[MAX_SIZE];
	int n;
	int i;
	int* result;

	setlocale(LC_ALL, ".UTF8");

	printf("Программа поиска третьего по величине элемента массива\n\n");

	printf("Введите количество элементов массива (от 1 до %d): ", MAX_SIZE);
	if (scanf("%d", &n) != 1 || n < 1 || n > MAX_SIZE) {
		printf("Ошибка: некорректный размер массива.\n");
		return 1;
	}

	for (i = 0; i < n; i++) {
		printf("a[%d] = ", i);
		if (scanf("%d", &a[i]) != 1) {
			printf("Ошибка ввода элемента массива.\n");
			return 1;
		}
	}

	printf("\nВведенный массив:\n");
	for (i = 0; i < n; i++) {
		printf("%d ", a[i]);
	}
	printf("\n\n");

	result = treeMax(a, n);

	if (result == NULL) {
		printf("В массиве нет третьего по величине элемента.\n");
	}
	else {
		printf("Третий по величине элемент: %d\n", *result);
	}

	return 0;
}

int* treeMax(int* a, int n) {
	int* m1 = NULL;
	int* m2 = NULL;
	int* m3 = NULL;
	int i;

	for (i = 0; i < n; i++) {
		if (m1 == NULL || a[i] > *m1) {
			m3 = m2;
			m2 = m1;
			m1 = &a[i];
		}
		else if (m2 == NULL || a[i] > *m2) {
			m3 = m2;
			m2 = &a[i];
		}
		else if (m3 == NULL || a[i] > *m3) {
			m3 = &a[i];
		}
	}

	return m3;
}