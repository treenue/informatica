#include <stdio.h>
#include <string.h>

#define L1_KB 48
#define HOME_MODEL "i7-9700K"

char memory[65536];
char data[256 * 1024];

void print_text(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
    {
        putchar(s[i]);
    }
}

int main(void)
{
    char model[64];
    char sum_str[32];
    char code_home[32];
    char code_now[32];
    long long sum = 0;
    long long t;
    char tmp;
    int c;
    int i;
    int n = 0;
    int len = 0;
    int model_len = 0;
    int model_too_long = 0;
    int has_digits = 0;
    int bad_char = 0;

    if (256 <= L1_KB)
    {
        print_text("Ошибка: массив data не больше кэша L1\n");
        return 1;
    }

    setbuf(stdin, NULL);

    c = getchar();
    while (c != EOF && c != '\n')
    {
        if (model_len < 63)
        {
            model[model_len] = c;
            model_len++;
        }
        else
        {
            model_too_long = 1;
        }
        c = getchar();
    }
    model[model_len] = '\0';

    c = getchar();
    while (c != EOF && c != '\n')
    {
        if (c < '0' || c > '9')
        {
            bad_char = 1;
        }
        else
        {
            has_digits = 1;
            if (n <= 100000)
            {
                n = n * 10 + (c - '0');
            }
        }
        c = getchar();
    }

    if (model_too_long)
    {
        print_text("Ошибка 1: название модели длиннее 63 символов\n");
        return 1;
    }
    if (bad_char)
    {
        print_text("Ошибка 2: в числе N есть недопустимый символ\n");
        return 1;
    }
    if (!has_digits)
    {
        print_text("Ошибка 3: число N не введено\n");
        return 1;
    }
    if (n < 1 || n > 100000)
    {
        print_text("Ошибка 4: N должно быть от 1 до 100000\n");
        return 1;
    }

    for (i = 1; i <= n; i++)
    {
        sum += i;
        memory[i % 65536] = i % 256;
        data[i % (256 * 1024)] = (sum + i) % 256;
    }

    t = sum;
    while (t > 0)
    {
        sum_str[len] = t % 10 + '0';
        t = t / 10;
        len++;
    }
    for (i = 0; i < len / 2; i++)
    {
        tmp = sum_str[i];
        sum_str[i] = sum_str[len - 1 - i];
        sum_str[len - 1 - i] = tmp;
    }
    sum_str[len] = '\0';

    for (i = 0; i < len; i++)
    {
        code_home[i] = (sum_str[i] - '0' + HOME_MODEL[0]) % 10 + '0';
        code_now[i] = (sum_str[i] - '0' + model[0]) % 10 + '0';
    }
    code_home[len] = '\0';
    code_now[len] = '\0';

    print_text("Сумма: ");
    print_text(sum_str);
    putchar('\n');

    if (model_len == 0)
    {
        print_text("Код, полученный на домашнем ПК: ");
        print_text(code_home);
        putchar('\n');
    }
    else if (strcmp(model, HOME_MODEL) == 0)
    {
        print_text("Зашифрованная сумма: ");
        print_text(code_home);
        putchar('\n');
    }
    else
    {
        print_text("Код, полученный на домашнем ПК: ");
        print_text(code_home);
        putchar('\n');
        print_text("Код, рассчитанный на этом ПК: ");
        print_text(code_now);
        putchar('\n');
    }

    return 0;
}
