#include <stdio.h>
#include <stdlib.h>

float calculate(char *input)
{
    float numstack[256];
    char opstack[256];
    int p_numstack = 0;
    int p_opstack = 0;
    float result = 0;
    float a;
    char operator_l = 'g';
    char operator_r = 'h';
    char operator;
    int len;
    int input_reset = 0;
    // sscanf(input, "%f %n", &a, &len);
    // numstack[p_numstack] = a;
    // p_numstack += 1;
    // input += len;
    // input_reset += len;
    sscanf(input, "%f %c %n", &a, &operator_r, &len);
    for (int i = 0; i < 2; i++)
    {
        while (operator_l != 'g')
        {
            if (i == 0)
            {
                if (operator_l == '+' && operator_r != '*' && operator_r != '/')
                // if (operator_l == '+')
                {
                    numstack[p_numstack] = a;
                    p_numstack += 1;
                    opstack[p_opstack] = '+';
                    p_opstack += 1;
                }
                else if (operator_l == '-' && operator_r != '*' && operator_r != '/')
                {
                    numstack[p_numstack] = a;
                    p_numstack += 1;
                    opstack[p_opstack] = '-';
                    p_opstack += 1;
                }
            }
            else if (i == 1)
            {
                switch (operator_l)
                {
                case '*':
                    numstack[p_numstack] = a;
                    p_numstack += 1;
                    opstack[p_opstack] = '*';
                    p_opstack += 1;
                    break;
                case '/':
                    numstack[p_numstack] = a;
                    p_numstack += 1;
                    opstack[p_opstack] = '/';
                    p_opstack += 1;
                    break;
                default:
                    break;
                }
            }
            input = input + len - 1;
            input_reset += len - 1;
            operator_l = 'g';
            operator_r = 'h';
            sscanf(input, "%c %f %c %n", &operator_l, &a, &operator_r, &len);
        }
        input -= input_reset;
    }
    p_numstack -= 1;
    p_opstack -= 1;
    result = numstack[p_numstack];
    p_numstack -= 1;
    while (p_numstack != 0)
    {
        operator = opstack[p_opstack];
        p_opstack -= 1;
        switch (operator)
        {
        case '*':
            result = result * numstack[p_numstack];
            p_numstack -= 1;
            break;
        case '/':
            result = numstack[p_numstack] / result;
            p_numstack -= 1;
        case '+':
            result = result + numstack[p_numstack];
            p_numstack -= 1;
        case '-':
            result = result - numstack[p_numstack];
            p_numstack -= 1;
        default:
            break;
        }
    }
    return result;
}

int main()
{
    char buffer[256];
    scanf("%255s", buffer);
    float output = calculate(buffer);
    printf("%f\n", output);
    return 0;
}