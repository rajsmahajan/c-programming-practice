#include<stdio.h>
int main(){
  int a,b,c,d;
  int Nr, Dr;
  printf("Tell values to generate fraction: \n");
  printf("Enter a(numerator): ");
  scanf("%d", &a);
  printf("Enter b(denominator): ");
  scanf("%d", &b);
  printf("Enter c(numerator): ");
  scanf("%d", &c);
  printf("Enter d(denominator): ");
  scanf("%d", &d);
  if(b == 0){
    printf("Error! Not able to calculate. \n");
  }else if(d == 0){
    printf("Error! Not able to calculate. \n");
  }else{
    printf("calulating... \n");
    Nr = (a * d) + (b * c);
    Dr = b * d;
    printf("Answer of %d/%d + %d/%d : %d/%d", a, b, c, d, Nr, Dr);
  }
    return 0;
}