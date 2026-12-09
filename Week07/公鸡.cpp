#include <stdio.h>
int main(void)
{
    int x, y, z;
    // x：公鸡最多 100/5=20只
    for(x = 0; x <= 20; x++)
    {
        // y：母鸡最多 100/3≈33只
        for(y = 0; y <= 33; y++)
        {
            z = 100 - x - y;
            if(z >= 0 && z % 3 == 0 && 5*x + 3*y + z/3 == 100)
            {
                printf("公鸡：%d只，母鸡：%d只，小鸡：%d只\n", x, y, z);
            }
        }
    }
    return 0;
}

