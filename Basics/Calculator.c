#include<stdio.h>
#include<math.h>

void addition();
void subtraction();
void multiplication();
void division();
void basic_operation();
void power_and_roots();
void fraction();
void percentage();
void advance_operation();
void square();
void cube();
void square_root();
void power();
void add_of_frac();
void sub_of_frac();
void mult_of_frac();
void div_of_frac();
void gcd();

int main(){
  char choice;
  do{
    printf("\n Which action do you want to perform: \n");
    printf("a. Basic Operation. \n");
    printf("b. Power and Roots. \n");
    printf("c. Fraction. \n");
    printf("d. Percentage. \n");
    printf("e. Advance Operation. \n");
    printf("x. Exit!. \n");
    scanf(" %c", &choice);

    if(choice == 'a'){
      printf("a. Basic Operation: ");
      basic_opration();
    }else if(choice == 'b'){
      printf("Power and Root: ");
      power_and_roots();
    }else if(choice == 'c'){
      printf("Fraction: ");
      fraction();
    }else if(choice == 'd'){
      printf("Percentage: ");
      persentage();
    }else if(choice == 'e'){
      printf("Advance Operation: ");
      advance_opration();
    }

  }while(choice != 'x');

  return 0;
}

void addition(){
  float x, y;
  printf("a. Addition\n");
  printf("Enter x: ");
  scanf("%f", &x);
  printf("Enter y: ");
  scanf("%f", &y);
  printf("Addition of %.2f + %.2f = %.2f. \n",x, y, x + y);
}
void subtraction(){
  float x, y;
  printf("b. Subtraction \n");
  printf("Enter x: ");
  scanf("%f", &x);
  printf("Enter y: ");
  scanf("%f", &y);
  printf("Subtraction of %.2f - %.2f = %.2f. \n", x, y, x - y);
}
void multiplication(){
  float x, y;
  printf("c. multiplication \n");
  printf("Enter x: ");
  scanf("%f", &x);
  printf("Enter y: ");
  scanf("%f", &y);
  printf("Multiplication of %.2f * %.2f = %.2f. \n", x, y, x * y);
}
void division(){
  float x, y;
  printf("d. division \n");
  printf("Enter x: ");
  scanf("%f", &x);
  printf("Enter y: ");
  scanf("%f", &y);
  if(y != 0){
      printf("Division of %.2f / %.2f = %.2f. \n", x, y, x/y);
    }else{
      printf("Cannot divide by zero!");
    }
}
void square(){
  long long n;
  printf("Enter Number: ");
  scanf("%lld", &n);
  printf("Square of %lld = %lld \n", n, n * n);
}
void cube(){
  long long n;
  printf("Enter Number: ");
  scanf("%lld", &n);
  printf("Cube of %lld = %lld \n", n, n * n * n);
}
void square_root(){
  double n;
  printf("Enter Number: ");
  scanf("%lf", &n);
  if(n >= 0){
    printf("Square Root of %.2f = %.2f\n", n, sqrt(n));
  }else{
    printf("Error! Square root of a negative number is not a real number.\n");
  }
}
void power(){
    double x, y;
    //take two numbers 'x' for base, 'y' for exponent.
    printf("Enter x (base): ");
    scanf("%lf", &x);
    printf("Enter y (exponent): ");
    scanf("%lf", &y);
    printf("x ^ y (%.2f ^%.2f ) = %.2f", x, y, pow(x,y));
}
void add_of_frac(){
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
}
void sub_of_frac(){}
void mult_of_frac(){}
void dic_of_frac(){}
void gcd(){
  do{}
}

void basic_operation(){
  int num;
do{
  printf("----------Basic Operations----------\n");
  printf("1. Addition. \n");
  printf("2. Subtraction. \n");
  printf("3. Multiplication \n");
  printf("4. Division. \n");
  printf("5. Go Back. \n");
  printf("   ");
  printf("Enter your Choice: ");
  scanf("%d", &num);

  if(num == 1){
    printf("Addition: \n");
    addition();
  }else if(num == 2){
    printf("Subtraction: \n");
    subtraction();
  }else if(num == 3){
    printf("Multiplication: \n");
    multiplication();
  }else if(num == 4){
    printf("Division: \n");
    division();
  }else if(num != 1 && num != 2 && num != 3 && num != 4 && num != 5){
    printf("Invalid choice! Try again. \n");
  }
}while(num != 5);
}
void power_and_roots(){
  int select;

  do{
    printf("----------Power and Roots---------- \n");
    printf("1. Square. \n");
    printf("2. Cubes. \n");
    printf("3. Square Root. \n");
    printf("4. Power (x^y). \n");
    printf("5. Go Back. \n");
    printf("Enter your Choice: ");
    scanf("%d", &select); 

    if(select == 1){
      printf("Square. \n");
      square();
    }else if(select == 2){
      printf("Cube. \n");
      cube();
    }else if(select == 3){
      printf("Square Root. \n");
      square_root();
    }else if(select == 4){
        printf("Power (x^y). \n");
        power();
    }else if(select != 5){
        printf("Invalid choice! Try again.\n");
    }

  }while(select != 5);
}
void fraction(){
  int select;
  do{
    printf("----------Fraction Calculator----------\n");
    printf("1. Addition of Fractions. \n");
    printf("2. Substraction of Fractions. \n");
    printf("3. Multiplication of Fractions. \n");
    printf("4. Division of Fractions. \n");
    printf("5. Go Back. \n");
    //Taking users choice
    printf("Enter your choice: ");
    scanf("%d", &select);

    if(select == 1){
      printf("Addition of Fractions. \n");
      add_of_frac();
    }else if(select == 2){
      printf("Subtraction of Fractions. \n");
      sub_of_frac();
    }else if(select == 3){
      printf("Multiplication of Fractions. \n");
      mult_of_frac();
    }else if(select == 4){
      printf("Division of Fractions. \n");
      div_of_frac();
    }else if(select != 5){
      printf("Invaild choice! Try again. \n");
    }
  }while(select != 5);
}