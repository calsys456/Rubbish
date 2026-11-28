#include <stdio.h>
#include <stdlib.h>

double calculate(char *input)
{
    double numstack[256];
    int p_numstack = 0;
    double result = 0;
    double a;
    double b;
    double temp;
    char operator = 'g';
    char operator_r = 'p';
    int len;

    sscanf(input, "%lf %c %n %lf %c", &a, &operator, &len, &b, &operator_r);
    if (operator == '+' || operator == '-')
    {
        numstack[p_numstack++] = a;
        input = input + len - 1;
    }
    else if (operator == '*' || operator == '/')
    {
        temp = a;
        while (operator != '+' && operator != '-')
        {
            if (operator == '*')
            {
                temp = temp * b;
            }
            else if (operator == '/')
            {
                temp = temp / b;
            }
            input += len;
            operator = 'g';
            operator_r = 'p';
            sscanf(input, "%lf %c %n %lf %c", &a, &operator, &len, &b, &operator_r);
            if (operator == 'g' && operator_r == 'p')
            {
                break;
            }
        }
        numstack[p_numstack] = temp;
        p_numstack += 1;
        input -= 1;
    }
    else if (operator == 'g' && operator_r == 'p')
    {
        return a;
    }

    operator = 'g';
    sscanf(input, "%c %lf %n %c %lf", &operator, &a, &len, &operator_r, &b);
    while (operator != 'g')
    {

        if (operator == '+' && operator_r != '*' && operator_r != '/')
        {
            numstack[p_numstack] = a;
            p_numstack += 1;
        }
        else if (operator == '-' && operator_r != '*' && operator_r != '/')
        {
            numstack[p_numstack] = -a;
            p_numstack += 1;
        }
        else if ((operator == '+' || operator == '-') && (operator_r == '*' || operator_r == '/'))
        {
            char operator_temp = operator;
            temp = a;
            while (operator_r != '+' && operator_r != '-')
            {
                switch (operator_r)
                {
                case '*':
                    temp = temp * b;
                    break;
                case '/':
                    temp = temp / b;
                    break;
                default:
                    break;
                }
                input += len;
                operator_r = 'p';
                sscanf(input, "%c %lf %n %c %lf", &operator, &a, &len, &operator_r, &b);
                if (operator_r == 'p')
                {
                    break;
                }
            }
            switch (operator_temp)
            {
            case '+':
                a = temp;
                break;
            case '-':
                a = -temp;
                break;
            default:
                break;
            }
            numstack[p_numstack] = a;
            p_numstack += 1;
        }
        input += len;
        operator = 'g';
        operator_r = 'p';
        sscanf(input, "%c %lf %n %c %lf", &operator, &a, &len, &operator_r, &b);
    }

    p_numstack -= 1;
    result = numstack[p_numstack];
    p_numstack -= 1;
    while (p_numstack != -1)
    {
        result = result + numstack[p_numstack];
        p_numstack -= 1;
    }
    return result;
}

int main(int argc, char **argv) {
    char *buffer = NULL;
    if (argc == 2)
        buffer = argv[1]
    else {
        buffer = malloc(256 * sizeof(char));
        scanf("%255s", buffer);
    }
    double output = calculate(buffer);
    printf("%6f\n", output);
    return 0;
}
