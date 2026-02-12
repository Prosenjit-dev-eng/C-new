#include <stdio.h>
int findGCD(int a, int b){
    while (b!=0)
    {
        int r = a%b;
        a = b;
        b = r;
    }
    return a;
}
int main()
{
    printf("%d",findGCD(12,48));
    return 0;
}