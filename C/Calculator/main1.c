#include <stdio.h>
#include <stdlib.h>

float calculate(char* input) {
    float a;
    char operator = 'g';
    int len;
    sscanf(input, "%f %n", &a, &len);
    float result = a;
    input += len;
    sscanf(input, "%c %f %n", &operator, &a, &len);
    while (operator != 'g')
    {
        switch (operator)
        {
        case '+':
            result += a;
            break;
        case '-':
            result -= a;
            break;
        default:
            break;
        }
        input += len;
        operator = 'g';
        sscanf(input, "%c %f %n", &operator, &a, &len);
    }
    return result;
}

int main() {
    char buffer[256];
    scanf("%255s", buffer);
    float output = calculate(buffer);
    printf("%f\n", output);
    return 0;
}