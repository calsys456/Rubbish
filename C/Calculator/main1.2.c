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
    char operator = 'g';
    char operator_r = 'p';
    int len;
    int input_reset = 0;

    sscanf(input, "%f %c %n", &a, &operator, &len);
    switch (operator)
    {
    case '+':
    case '-':
        numstack[p_numstack] = a;
        p_numstack += 1;
        break;
    default:
        break;
    }
    input = input + len - 1;
    input_reset = input_reset + len - 1;
    operator = 'g';

    for (int i = 0; i < 2; i++)
    {
        sscanf(input, "%c %f %n %c", &operator, &a, &len, &operator_r);
        while (operator != 'g')
        {
            if (i == 0)
            {
                // switch (operator)
                // {
                // case '+':
                //     numstack[p_numstack] = a;
                //     p_numstack += 1;
                //     break;
                // case '-':
                //     numstack[p_numstack] = -a;
                //     p_numstack += 1;
                // default:
                //     break;
                // }
                if (operator == '+' && operator_r != '*' && operator_r != '/')
                {
                    numstack[p_numstack] = a;
                    p_numstack += 1;
                    opstack[p_opstack] = '+';
                    p_opstack += 1;
                }
                else if (operator == '-' && operator_r != '*' && operator_r != '/')
                {
                    numstack[p_numstack] = -a;
                    p_numstack += 1;
                    opstack[p_opstack] = '+';
                    p_opstack += 1;
                } else if (operator == '+' && (operator_r == '*' || operator_r == '/')) {
                    opstack[p_opstack] = '+';
                } 
            }
            else if (i == 1)
            {
                switch (operator)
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
            input += len;
            input_reset += len;
            operator = 'g';
            sscanf(input, "%c %f %n %c", &operator, &a, &len, &operator_r);
        }
        input -= input_reset;
    }

    p_numstack -= 1;
    p_opstack -= 1;
    result = numstack[p_numstack];
    p_numstack -= 1;
    while (p_numstack != -1)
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