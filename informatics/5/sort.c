#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include "sort.h"

void shaker(Voter *list, int len, int (*compare)(const void *, const void *)){
	int left = 0;
	int right = len - 1;
	while (left <= right){
		for (int i = right; i > left; i--){
			if ((compare(&list[i-1], &list[i])) > 0){
				Voter qwe = list[i];
				list[i] = list[i - 1];
				list[i - 1] = qwe;
			}
		}
		left++;
		for (int i = left; i < right; i++){
			if (compare(&list[i], &list[i+1]) > 0){
				Voter zxc = list[i];
				list[i] = list[i + 1];
				list[i + 1] = zxc;
			}
		}
		right--;	
	} 
}

void insertion(Voter *list, int len, int (*compare)(const void *, const void *)){
	for (int i = 1; i < len; i++){
		Voter qwe = list[i];
		int j = i - 1;
		while (j >= 0 && compare(&list[j], &qwe)>0){
			list[j + 1] = list[j];
			j--;
		}
		list[j + 1] = qwe;
	}
}

void free_struct(Voter *list, int len){
	if (list == NULL) return;
	for (int i = 0; i < len; i++){
		free(list[i].fio);
	}
	free(list);
}

int comp_fio(const void *fio1, const void *fio2){
	return strcmp(((Voter*)fio1)->fio,((Voter*)fio2)->fio);	
}

int reverse_comp_fio(const void *fio1, const void *fio2){
	return (-1)*strcmp(((Voter*)fio1)->fio,((Voter*)fio2)->fio);
}

int comp_number(const void *num1, const void *num2){
	return strcmp(((Voter*)num1)->number,((Voter*)num2)->number);
}

int reverse_comp_number(const void *num1, const void *num2){
	return (-1)*strcmp(((Voter*)num1)->number,((Voter*)num2)->number);
}

int comp_age(const void *age1, const void *age2){
	return (((Voter*)age1)->age - ((Voter*)age2)->age);
}

int reverse_comp_age(const void *age1, const void *age2){
	return (-1)*(((Voter*)age1)->age - ((Voter*)age2)->age);
}

int input_bin(Voter **list, int *len, char *name){
	FILE * file = fopen(name, "r");
	if (!file){
		printf("error opening bin file\n");
		return 1;
	}
	if (fread(len, sizeof(int), 1, file) != 1){
		printf("error reading bin file\n");
		fclose(file);
		return 1;
	}
	*list = malloc((*len)*sizeof(Voter));
	if (*list == NULL){
		printf("(input_bin)memory error\n");
		fclose(file);
		return 1;
	}
	for (int i = 0; i < *len; i++){
		int fio_len = 0;
		if (fread(&fio_len, sizeof(int), 1, file)!=1){
			printf("Error reading fio length\n");
			free(*list);
			fclose(file);
			return 1;
		}
		(*list)[i].fio = malloc(fio_len+1);
		if ((*list)[i].fio == NULL){
			printf("(input_bin)memory error for fio\n");
			free(*list);
			fclose(file);
			return 1;
		}
		if (fread((*list)[i].fio, sizeof(char), fio_len, file) != (size_t)(fio_len)){
			printf("error reading bin file (fio)\n");
			free((*list)[i].fio);
			free(*list);
			fclose(file);
			return 1;
		}
		(*list)[i].fio[fio_len] = '\0';
		if (fread((*list)[i].number, sizeof(char), 8, file) != 8){
			printf("error reading bin file (number)\n");
			free((*list)[i].fio);
			free(*list);
			fclose(file);
			return 1;
		}
		if (fread(&(*list)[i].age, sizeof(int), 1, file) != 1){
			printf("error reading bin file (age)\n");
			free((*list)[i].fio);
			free(*list);
			fclose(file);
			return 1;
		}		
	}
	fclose(file);
	return 0;	
}
int input_txt(Voter **list, int *len, char *name){
	FILE * file = fopen(name, "r");
	if (!file){
		printf("error opening txt file\n");
		return 1;
	}
	int i = 0;
	if (fscanf(file, "%d", len) != 1){
		printf("Error reading from txt\n");
		fclose(file);
		return 1;
	}
	*list = malloc((*len)*sizeof(Voter));
	if (*list==NULL){
		printf("(input_txt)memory error\n");
		fclose(file);
		return 1;
	}
	for (i = 0; i < (*len); i++){
		char temp[256];
		if (fscanf(file, "%255s %7s %d", temp, (*list)[i].number, &((*list)[i].age)) != 3){
			printf("error reading Voter data from txt\n");
			free(*list);
			fclose(file);
			return 1;
		}
		(*list)[i].fio = strdup(temp);
		if ((*list)[i].fio == NULL){
			printf("(input txt)memory error for fio");
			free(*list);
			fclose(file);
			return 1;
		}
	}
	fclose(file);
	return 0;
}

int input_console(Voter **list, int *len){
	printf("Input the number of voters: ");
	int num = 0;
	scanf("%d", &num);
	*list = malloc(num *sizeof(Voter));
	if (*list == NULL){
		printf("memory error(input_console)");
		return 1;
	}
	for (int i = 0; i<num; i++){
		char temp[256];
		printf("Fio: ");
		scanf("%255s", temp);
		(*list)[i].fio = strdup(temp);
		if ((*list)[i].fio == NULL){
			printf("(console input)memory error for fio");
			free(*list);
			return 1;
		}
		printf("Number: ");
		scanf("%7s", (*list)[i].number);
		printf("Age: ");
		scanf("%d", &(*list)[i].age);
	}
	*len = num;
	return num;	
}

int output_console(Voter *list, int len){
	for (int i = 0; i < len; i++){
		printf("%s\n", list[i].fio);
		printf("%s\n", list[i].number);
		printf("%d\n",list[i].age);
	}
	return 0;
}

int output_bin(Voter *list, int len, char *name){
	FILE *file = fopen(name, "wb");
	if (!file){
		printf("error opening output bin file\n");
		return 1;
	}
	if (fwrite(&len, sizeof(int), 1, file) != 1){
		printf("Error writing in bin\n");
		fclose(file);
		return 1;
	}
	for (int i = 0; i < len; i++){
		int fio_len = strlen(list[i].fio);
		if (fwrite(&fio_len, sizeof(int), 1, file) != 1 || fwrite(list[i].fio, sizeof(char), fio_len, file)!=(size_t)fio_len || fwrite(list[i].number, sizeof(char), 8, file) != 8 || fwrite(&list[i].age, sizeof(int), 1, file)!=1){
			printf("Error writing list in bin\n");
			fclose(file);
			return 1;
		}
	}
	fclose(file);
	return 0;
}

int output_txt(Voter *list, int len, char *name){
	FILE *file = fopen(name, "w");
	if (!file){
		printf("error opening output txt file\n");
		return 1;
	}
	fprintf(file, "%d\n", len);
	for (int i = 0; i < len; i++){
		fprintf(file, "%s %s %d\n", list[i].fio, list[i].number, list[i].age);
	}
	fclose(file);
	return 0;
}
