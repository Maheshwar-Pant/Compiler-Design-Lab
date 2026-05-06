#include<stdio.h>
#define pi 3.1415
int main()
{
    float r,area;
    printf("enter the radius of the circle:");
    scanf("%f",&r);
    area = pi*r*r;
    printf("the area of the circle is :%f",area);
    return 0;
}