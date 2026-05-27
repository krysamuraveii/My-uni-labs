#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_bst_file(const char *filename, int num_elements) {
	FILE *file = fopen(filename, "w");
	if (file == NULL) {
		perror("Unable to open file");
	    exit(EXIT_FAILURE);
	}
    // Записываем количество элементов
	fprintf(file, "%d\n", num_elements);
    // Инициализируем генератор случайных чисел
    srand((unsigned int)time(NULL));
	for (int i = 0; i < num_elements; i++) {
		// Генерируем случайный беззнаковый целый ключ (0 - 1000)
	    unsigned int key = rand() % 1001;
        // Генерируем случайный набор информации
        fprintf(file, "%u information_%d\n", key, rand() % 100 + 1);
    }
    fclose(file);
}

int main() {
	generate_bst_file("tree9000.txt", 9000);
	return 0;
}
