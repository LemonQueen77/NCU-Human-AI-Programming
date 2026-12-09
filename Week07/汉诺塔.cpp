#include <stdio.h>

// 将 n 个圆盘从 x 借助 y 移到 z
void hanoi(int n, char x, char y, char z)
{
    // 出口（终止条件）：只剩 1 个盘，直接移动
    if (n == 1)
    {
        printf("%c -> %c\n", x, z);
        return;
    }

    // ① 先把上面 n-1 个盘：从 x 借助 z 移到 y
    hanoi(n - 1, x, z, y);

    // ② 把最大的盘：从 x 直接移到 z
    printf("%c -> %c\n", x, z);

    // ③ 再把 n-1 个盘：从 y 借助 x 移到 z
    hanoi(n - 1, y, x, z);
}

int main()
{
    int n;
    printf("请输入圆盘个数：");
    scanf("%d", &n);

    printf("移动步骤如下：\n");
    hanoi(n, 'A', 'B', 'C');

    return 0;
}

