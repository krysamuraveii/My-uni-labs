#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>

#define DELIM " \t"
#define PROMPT "> "

char *process(const char *);

int main(){
	char *input = readline(PROMPT);
	while (input != NULL){
		printf("\"%s\"\n", input);
		char *output = process(input);
		printf("\"%s\"\n", output);
		free(input);
		free(output);
		input = readline(PROMPT);
	}
	return 0;
}

char *process(const char *str){
	char *s = strdup(str);
	int s_len = strlen(s);
	char *res = calloc(s_len + 1, sizeof(char));
	int len = 0;
	char *word = strtok(s, DELIM);
	while (word != NULL){
		printf("Word: \"%s\"\n", word);
		int wlen = strlen(word);	
		if (wlen > 0){
			char *new = calloc(wlen + 1, sizeof(char));
			char *pointer = new;
			*pointer = word[0];
			pointer++;
			for (const char *current = word + 1; *current; current++){
				if (*(current) != *(current - 1)){
					*pointer = *current;
					pointer++;
				}
			}
			strcat(res, new);
			strcat(res, " ");
			free(new);
		}
		printf("Result: \"%s\"\n", res);
		word = strtok(NULL, DELIM);
	}
	free(s);
	len = strlen(res);
	if (len > 0){
		--len;
	}
	res[len] = '\0';
	res = realloc(res, (len + 1) * sizeof(char));
	return res;
}
