#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#include "sort.h"



int main(int argc, char **argv){
	int hf = 0, rf = 0, cf = 0, nf = 0;
	char *svalue = NULL;
	char *ovalue = NULL;
	char *ivalue = NULL;
	int c;
	Voter *list = NULL;
	int len = 0;
	opterr = 0;
	while ((c = getopt(argc, argv, "hcnro:i:s:")) != -1){
		switch (c)
		{
			case 'o':
				ovalue = optarg;
				break;
			case 'i':
				ivalue = optarg;
				break;
			case 's':
				svalue = optarg;
				break;
			case 'h':
				hf = 1;
				break;
			case 'r':
				rf = 1;
				break;
			case 'c':
				cf = 1;
				break;
			case 'n':
				nf = 1;
				break;
			case '?':
				if (optopt == 'o' || optopt == 'i' || optopt == 's')
					fprintf (stderr, "Option requires an argument, -h for help.\n");
				else if (isprint (optopt))
					fprintf(stderr, "Unknown option, -h for help.\n");
				else
					fprintf (stderr,
							"Unknown option character '\\xx%x', -h for help.\n",
							optopt);
				return 1;
			default:
				abort();
		}
	}
	printf("nf: %d hf: %d rf: %d cf: %d\n", nf, hf, rf, cf );
	if (hf == 1){
		printf("***HELP***\n-c for console input, -n for console output\n-i file.*format* for file input\n-o file.*format* for file output\n-s *field:method* for sorting(field: fio, number, age. method:shaker, insert or quick)\n-r for reverse sorting\n");
		return 0;
	}
	if (cf == 1){
		input_console(&list, &len);
	}
	else if(ivalue != NULL){
		if (ivalue[strlen(ivalue)-1] == 'n'){
			input_bin(&list, &len, ivalue);
		}
		else if (ivalue[strlen(ivalue)-1] == 't'){
			input_txt(&list, &len, ivalue);
		}
		else{
			printf("No input\n");
			free_struct(list, len);
			return 1;
		}
	}
	else{
		printf("No input for type of input\n");
		free_struct(list, len);
		return 1;
	}
	
	if (svalue != NULL){
		char *method = strchr(svalue,':');
		if (!method){
			printf("invalid sorting format. Use -s field:method\n");
			free_struct(list, len);
			return 1;
		}
		*method = '\0';
		method++;
		int (*comp)(const void*, const void*) = NULL;
		if (strcmp(svalue, "fio") == 0){
			if(rf == 1){
				comp = reverse_comp_fio;
			}
			else comp = comp_fio;
		}
		else if (strcmp(svalue, "number") == 0){
			if(rf == 1){
				comp = reverse_comp_number;
			}
			else comp = comp_number;
		}
		else if (strcmp(svalue, "age") == 0){
			if(rf == 1){
				comp = reverse_comp_age;
			}
			else comp = comp_age;
		}
		else {
			printf("invalid sorting field. Fio, number, or age\n");
			free_struct(list, len);
			return 1;
		}
		if (strcmp(method, "shaker") == 0){
			clock_t start = clock();
			shaker(list, len, comp);
			clock_t end = clock();
			float t = (float)(end - start)/CLOCKS_PER_SEC;
			printf("time - %f\n", t);
		}
		else if (strcmp(method, "insert") == 0){
			clock_t start = clock();
			insertion(list, len, comp);
			clock_t end = clock();
			float t = (float)(end - start)/CLOCKS_PER_SEC;
			printf("time - %f\n", t);
		}
		else if (strcmp(method, "quick") == 0){
			clock_t start = clock();
			qsort(list, len, sizeof(Voter), comp);
			clock_t end = clock();
			float t = (float)(end - start)/CLOCKS_PER_SEC;
			printf("time - %f\n", t);
		}
		else{
			printf("invalid sorting method. Use shaker, insert or quick.\n");
			free_struct(list, len);
			return 1;
		}
	}
	else if(rf == 1){
		qsort(list, len, sizeof(Voter), reverse_comp_fio);
	}
	else{
		printf("You've chosen no sorting.\n");
	}
	
	if (nf == 1){
		output_console(list, len);
	}
	else if (ovalue != NULL){
		if (ovalue[strlen(ovalue)-1] == 'n'){
			output_bin(list, len, ovalue);
		}
		else if (ovalue[strlen(ovalue)-1] == 't'){
			output_txt(list, len, ovalue);
		}
		else{
			printf("No output file\n");
			free_struct(list, len);
			return 1;
		}
	}
	else{
		printf("No output\n");
		free_struct(list, len);
		return 1;
	}
	free_struct(list, len);
	return 0;
}
