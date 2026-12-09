#include<stdio.h>
int main()
{
int n,i;
printf("enter the number of items:");
scanf("%d",&n);
for(i=1;i<=n;i++);
{
printf("Enter price of item %d:",i);
scanf("%f",&price);
total=total+price;
}
printf("\nTotal Shopping Cost =%.2f\n",total);
}
