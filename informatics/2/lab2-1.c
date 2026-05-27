#include <stdio.h>
#include <math.h>


double cos1(double number, int sign){
	double square = number * number, step = 0.5, summ = 0;
	for (int digit = 1; digit <= sign; digit ++){
		step = (step * square * (-4))/(2 * digit * (2 * digit - 1));
		summ += step;
	}
	return summ + 1;
}


int input(double *data){
	double num;
	int res = scanf("%lf", &num);
	if (res == EOF){
		return 3;
	}
	if (res != 1){
		printf("error\n");
		int qwe;
		while(((qwe = getchar())!='\n') && (qwe != EOF));
		return 1;
	}
	if (num<=0){
		printf("error\n");
		return 2;
	}
	*data = num;
	return 0;
}

int main(){
	double number = 0, sign = 0;
	int val1 = 0, val2 = 0;
	printf("Enter number of terms:\nEnter number:\n");
	val1 = input(&sign);
	if (val1 == 3){
		return 3;
	}
	while (val1!=0){
		printf("Enter number of terms: ");
		val1 = input(&sign);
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
	printf("%lf\n", cos(number) * cos(number));
	printf("%lf\n", cos1(number, sign));
	return 0;
}
