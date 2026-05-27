#include <stdio.h>
#include <stdlib.h>
#include "mystring.h"


#define DELIM " \t"

char *process(const char *);

int main(){
	printf(">");
	char *input = get_str();
	while (input != NULL){
		printf("\"%s\"\n", input);
	    char *output = process(input);
	    printf("\"%s\"\n", output);
	    free(input);
	    free(output);
	    printf(">");
	    input = get_str();
	}
	return 0;
}

char *process(const char *str){
	char *s = mystrdup(str);
	int s_len = mystrlen(s);
	char *res = calloc(s_len + 1, sizeof(char));
	int len = 0;
	char *word = mystrtok(s, DELIM);
	while (word != NULL){
		printf("Word: \"%s\"\n", word);
	    int wlen = mystrlen(word);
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
	        mystrcat(res, new);
	        mystrcat(res, " ");
	        free(new);
	    }
	    printf("Result: \"%s\"\n", res);
	    word = mystrtok(NULL, DELIM);
	}
	free(s);
	len = mystrlen(res);
	if (len > 0){
		--len;
	}
	res[len] = '\0';
	res = realloc(res, (len + 1) * sizeof(char));
	return res;
}         	                                                                                                                	                                                	               	                	                                                                                                                	                                                	                                                	                                                                                                                        	                                
	                	                                                                                                                	                                                	                                                	                                                                                                                       
	                	                                                                                                              	                                                
	                	                                                                                                                                        
