#include "mystring.h"
#include <stdio.h>
#include <stdlib.h>


size_t mystrlen(const char *s){
	int res = 0;
	while (*s){
		s++;
		res++;
	}
	return res;
}

char *mystrchr(const char *s, int c){
	while (*s){
		if (*s == c){
			return (char *) s;
		}
		s++;
	}
	return NULL;
}

char *mystrtok(char *dst, const char *delim){
	static char *last = NULL;
	if (dst == NULL){
		dst = last;
	}
	while (*dst && mystrchr(delim, *dst)){
		dst++;
	}
	if (*dst == '\0'){
		last = NULL;
		return NULL;
	}
	char *current;
	current = dst;
	while (*dst && !mystrchr(delim, *dst)){
		dst++;
	}
	if (*dst){
		*dst++ = '\0';
	}
	last = dst;
	return current;
}

char *mystrcat(char *dst, const char *src){
	char *res = dst + mystrlen(dst);
	while (*src){
		*res = *src;
		res++;
		src++;
	}
	*res = '\0';
	return dst;	
}

void *mymemcpy (char *dest, const char *src, int n){
	int num = 0;
	while (num < n){
		*dest = *src;
		dest++;
		src++;
		num++;
	}
	return dest;
}

char *get_str(){
	char buf[81] = {0};
	char *res = NULL;
	int len = 0;
	int n = 0;
	do{
		n = scanf("%80[^\n]", buf);
		if (n < 0){
			if (!res){
				return NULL;	 
			}
		}
		else if (n > 0){
			int chunk_len = mystrlen(buf);
			int str_len = len + chunk_len;
			res = realloc(res, str_len + 1);
			mymemcpy(res + len, buf, chunk_len);
			len = str_len;
		}
		else {
			scanf("%*c");
		}
	} while (n > 0);
	if (len > 0){
		res[len] = '\0';
	}
	else {
		res = calloc(1, sizeof(char));
	}
	return res;
}

char *mystrdup(const char *str){
	int len = mystrlen(str);
	char *res = calloc(len + 1, sizeof(char));
	char *help;
	help = res;
	while (*str){
		*help = *str;
		help++;
		str++;
	}
	return res;
}
