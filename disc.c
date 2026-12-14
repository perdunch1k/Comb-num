#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int long long factorial(int n) // Факториал
{
    if (n <= 1)
        return 1;
    else
        return n * factorial(n - 1);
}

int permutation(int k, int n) // Перестановка
{
    return (factorial(n) / factorial(n - k));
}

int long long combination(int n, int k) // Сочетание
{
    if (n < 0 || k < 0 || n < k)
        return 0;
    else
        return (factorial(n) / (factorial(k) * factorial(n - k)));
}

int cmp(const void *a, const void *b) // Функция сравнения для qsort
{
    return *(int *)a - *(int *)b;
}

//
// ПЕРЕСТАНОВКИ
int num_perm(int *a, int n) // Поиск номера
{

    int *perm = calloc(n, sizeof a[0]);
    memcpy(perm, a, sizeof(a[0]) * n);

    int *dict = calloc(n, sizeof a[0]);
    memcpy(dict, a, sizeof(a[0]) * n);
    qsort(dict, n, sizeof(int), cmp);

    int num = 0;
    int fin = n;      // Постоянная для размера цикла
    int prev = n - 1; // Размер алфавита - 1

    for (int i = 0; i < fin; i++)
    {
        int lower = 0;
        for (int j = 0; j < n; ++j)
        {
            if (perm[i] > dict[j])
            {
                lower++;
            }
            if (perm[i] == dict[j])
            {
                memmove(&dict[j], &dict[j + 1], (n - j - 1) * sizeof(int)); // Избавление от использованных значений
                dict = realloc(dict, (n - 1) * sizeof(int));
                n--;
            }
        }
        num += lower * factorial(prev);
        prev--;
    }
    free(dict);
    free(perm);

    return num;
}
//
int rev_perm(int *a, int num, int n) // Поиск строки
{
    int *dict = calloc(n, sizeof a[0]);
    memcpy(dict, a, sizeof(a[0]) * n);
    qsort(dict, n, sizeof(int), cmp);
    int pos;
    int fin = n; // Постоянная для размера цикла
    for (int i = 0; i < fin; i++)
    {
        n--;
        pos = num / factorial(n);
        num = num % factorial(n);
        printf("%d ", dict[pos]);
        memmove(&dict[pos], &dict[pos + 1], n * sizeof(dict[0])); // Избавление от использованных значений
        dict = realloc(dict, n * sizeof(int));
    }

    printf("\n");
    free(dict);
}
//
//
//
// РАЗМЕЩЕНИЯ
int num_partperm(int *a, int n, int *b, int m) // Поиск номера
{
    // n - размер строки, m - размер словаря
    int *perm = calloc(n, sizeof a[0]);
    memcpy(perm, a, sizeof(a[0]) * n);

    int *dict = calloc(m, sizeof b[0]);
    memcpy(dict, b, sizeof(b[0]) * m);
    qsort(dict, m, sizeof(int), cmp);

    int num = 0;
    int prev = m - 1;
    int k = n - 1;
    for (int i = 0; i < n; i++) // n и m не меняются, можно не добавлять константы
    {
        int lower = 0;
        for (int j = 0; j < m; j++)
        {
            if (perm[i] > dict[j])
            {
                lower++;
            }
            if (perm[i] == dict[j])
            {
                memmove(&dict[j], &dict[j + 1], (m - j - 1) * sizeof(int)); // Избавление от использованных значений
                m--;
            }
        }
        num += lower * permutation(k, prev);
        prev--;
        k--;
    }
    free(perm);
    free(dict);
    return num;
}
//
int rev_partperm(int num, int k, int *a, int n) // Поиск строки
{
    int pos;
    int *tmp = calloc(n, sizeof a[0]);
    memcpy(tmp, a, sizeof(a[0]) * n);
    for (int i = 0; i < n; i++)
    {
        if (k == 0)
            pos = num;
        else
        {
            pos = num / permutation(k - 1, n - 1);
            num = num % permutation(k - 1, n - 1);
        }
        printf("%d ", tmp[pos]);
        n--;
        if (k > 0)
            k--;
        memmove(&tmp[pos], &tmp[pos + 1], n * sizeof(tmp[0])); // Избавление от использованных значений
    }
    free(tmp);
    printf("\n");
}
//
//
//
// СОЧЕТАНИЯ
int num_combination(int *a, int k, int *b, int n) // Поиск номера
{

    int num = 0;
    int min = -1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < k; j++)
        {
            if (a[j] == b[i])
            {
                a[j] = i;
            }
        }
    }
    for (int i = 0; i < k; i++)
    {

        num += combination(n - min - 1, k - i) - combination(n - a[i], k - i);
        min = a[i];
    }

    return num;
}
//
int rev_combination(int num, int k, int *b, int n) // Поиск строки
{
    int min = 0;
    num++;
    for (int i = 0; i < k; i++)
    {
        int rem = k - i - 1;
        for (int x = min + 1; x <= n - rem + 1; x++)
        {
            int block = combination(n - x, rem);
            if (num <= block)
            {
                printf("%d ", b[x - 1]);
                min = x;
                break;
            }
            num -= block;
        }
    }
    printf("\n");
}
//
//
//
void main(void)
{
    char tmp[1];
    int *a = calloc(1, sizeof(int));
    int *b = calloc(1, sizeof(int));
    printf("Режим(1 - Перестановки, 2 - Размещения, 3 - Сочетания):");
    scanf("%s", tmp);
    if (strcmp(tmp, "1") == 0)
    {
        printf("Действие(1 - Номер, 2 - Восстановление): ");
        scanf("%s", tmp);
        if (strcmp(tmp, "1") == 0)
        {
            int n = 0;
            printf("Размер строки: ");
            scanf("%d", &n);

            a = realloc(a, n * sizeof(int));
            printf("Строка: ");
            for (int i = 0; i < n; i++)
            {
                scanf("%d", &a[i]);
            }

            printf("num = %d\n", num_perm(a, n));
            free(a);
            free(b);
            exit(0);
        }
        if (strcmp(tmp, "2") == 0)
        {
            int number;
            int n;

            printf("Номер: ");
            scanf("%d", &number);

            printf("Размер: ");
            scanf("%d", &n);
            a = realloc(a, n * sizeof(int));

            printf("Алфавит: ");
            for (int i = 0; i < n; i++)
            {
                scanf("%d", &a[i]);
            }

            rev_perm(a, number, n);
            free(a);
            free(b);
            exit(0);
        }
    }
    if (strcmp(tmp, "2") == 0)
    {

        printf("Действие(1 - Номер, 2 - Восстановление): ");
        scanf("%s", tmp);
        if (strcmp(tmp, "1") == 0)
        {
            int n = 0;
            printf("Размер строки: ");
            scanf("%d", &n);
            a = realloc(a, n * sizeof(int));

            printf("Строка: ");
            for (int i = 0; i < n; i++)
            {
                scanf("%d", &a[i]);
            }

            int m = 0;
            printf("Размер алфавита: ");
            scanf("%d", &m);
            b = realloc(b, m * sizeof(int));

            printf("Алфавит: ");
            for (int i = 0; i < m; i++)
            {
                scanf("%d", &b[i]);
            }

            printf("num = %d\n", num_partperm(a, n, b, m));
            free(a);
            free(b);
            exit(0);
        }
        if (strcmp(tmp, "2") == 0)
        {
            int num;
            printf("Номер: ");
            scanf("%d", &num);

            int k;
            printf("Размер строки: ");
            scanf("%d", &k);

            int n = 0;
            printf("Размер алфавита: ");
            scanf("%d", &n);
            a = realloc(a, n * sizeof(int));
            printf("Алфавит: ");
            for (int i = 0; i < n; i++)
            {
                scanf("%d", &a[i]);
            }
            rev_partperm(num, k, a, n);
            free(a);
            free(b);
            exit(0);
        }
    }
    if (strcmp(tmp, "3") == 0)
    {

        printf("Действие(1 - Номер, 2 - Восстановление): ");
        scanf("%s", tmp);
        if (strcmp(tmp, "1") == 0)
        {
            int n = 0;
            printf("Размер строки: ");
            scanf("%d", &n);

            a = realloc(a, n * sizeof(int));
            printf("Строка: ");
            for (int i = 0; i < n; i++)
            {
                scanf("%d", &a[i]);
            }

            int m = 0;
            printf("Размер алфавита: ");
            scanf("%d", &m);
            b = realloc(b, m * sizeof(int));

            printf("Алфавит: ");
            for (int i = 0; i < m; i++)
            {
                scanf("%d", &b[i]);
            }

            printf("num = %d\n", num_combination(a, n, b, m));
            free(a);
            free(b);
            exit(0);
        }
        if (strcmp(tmp, "2") == 0)
        {
            int num;
            printf("Номер: ");
            scanf("%d", &num);

            int k;
            printf("Размер строки: ");
            scanf("%d", &k);

            int n = 0;
            printf("Размер алфавита: ");
            scanf("%d", &n);
            b = realloc(b, n * sizeof(int));

            printf("Алфавит: ");
            for (int i = 0; i < n; i++)
            {
                scanf("%d", &b[i]);
            }
            rev_combination(num, k, b, n);
            free(a);
            free(b);
            exit(0);
        }
    }
}