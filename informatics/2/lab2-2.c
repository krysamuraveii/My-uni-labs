#include <stdio.h>
#include <math.h>


double cos2(double, double, int *i);


int input(double *data){
	double num;
	int res = scanf("%lf", &num);
	if (res == EOF){
		return 3;
	}
	if (res != 1){
		printf("error\n");
		int qwe;
		while (((qwe = getchar())!='\n') && (qwe != EOF));
		return 1;
	}
	if (num<=0){
		printf("error\n");
		return 2;
	}
	*data = num;
	return 0;	
}

int accuracy(double acc){
	int count = 0;
	while (acc < 1){
		acc *= 10;
		count += 1;
	}
	return count;
}


int main(){
	double number = 0, acc = 0;
	int i = 0, val1 = 0, val2 = 0;
	printf("Enter accuracy:\nEnter number:\n");
	val1 = input(&acc);
	if (val1 == 3){
		return 3;
	}
	while (val1!=0){
		printf("Enter accuracy: ");
		val1 = input(&acc);
		if (val1 == 3){
			return 3;
		}
	}
	val2 = input(&number);
		if (val2 == 3){
			return 3;
		}
		while (val2!=0){
			printf("Enter number: ");
			val2 = input(&number);
			if (val2 == 3){
				return 3;
			}
		}
	int qwe = accuracy(acc);
	printf("%.*lf\n",qwe, cos(number) * cos(number));
	printf("%.*lf\n",qwe, cos2(number, acc, &i));
	printf("%d\n", i);
	return 0;
}


double cos2(double number, double acc, int *i){
	double square = number * number, step = 0.5, summ = 0;
	int digit = 1;
	*i = 1;
	while (fabsl(step)>acc){
		step = (-4 * square * step)/(2*digit*(2*digit-1));
		digit += 1;
		*i+=1;
		summ+=step;
	}
	return summ + 1;
}
