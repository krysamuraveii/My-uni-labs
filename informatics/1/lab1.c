#include <stdio.h>
int chet_nechet(int num){
	int count = 0;
	while (num!=0){
		num/=10;
		count+=1;
	}
	return count%2;
}

int inverse(int num){
	int new = 0;
	while (num > 0){
		new*=10;
		new+=num%10;
		num/=10;
	}
	return new;
}

int pair(int num){
	int result = 0;
	while (num!=0){
		int a=0,b=0;
		a=num%10;
		b=(num%100)/10;
		result*=100;
		result+=b*10+a;
		num/=100;
	}
	return result;
}

int inverse_pair(int num){
	int result = 0 ;
	if (chet_nechet(num)==1){
		int last = num%10;
		num/=10;
		num = inverse(num);
		result = pair(num);
		result*=10;
		result+=last;
	}
	else
	{
		num = inverse(num);
		result = pair(num);
	}
	return result;
}

int main(){
	int number = 0,result = 0;
	if (scanf("%d",&number)!=1){
		printf("error\n");
	}
	else{
	result = inverse_pair(number);
	printf("%d\n",result);
	}
	return 0;
}
