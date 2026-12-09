#include <stdio.h>
int main()
{
    int n, i;
    long long fact = 1;  
    printf("请输入n：");
    scanf("%d", &n);

    if(n < 0)
    {
        printf("负数没有阶乘！\n");
        return 0;
    }

    for(i = 1; i <= n; i++)
    {
        fact = fact * i;
    }
    printf("%d! = %lld\n", n, fact);
    return 0;
}

