
#include <stdio.h>
#include <string.h>

#define MAX 300

void divide(char data[], char gen[], char remainder[])
{
    char temp[MAX];
    int i, j;
    int len = strlen(data);
    int n = strlen(gen);

    strcpy(temp, data);

    for (i = 0; i <= len - n; i++)
    {
        if (temp[i] == '1')
        {
            for (j = 0; j < n; j++)
            {
                temp[i + j] =
                    (temp[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }

    for (i = 0; i < n - 1; i++)
        remainder[i] = temp[len - n + 1 + i];

    remainder[n - 1] = '\0';
}

int validBinary(char str[])
{
    int i;

    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] != '0' && str[i] != '1')
            return 0;
    }

    return 1;
}

int main()
{
    char data[MAX], gen[MAX];
    char padded[MAX], check_value[MAX];
    char final_data[MAX], received[MAX];
    char remainder[MAX];

    int i;
    int data_length, n;
    int error = 0;

    printf("\nEnter data to be transmitted: ");
    scanf("%200s", data);

    printf("\nEnter the Generating polynomial: ");
    scanf("%31s", gen);

    data_length = strlen(data);
    n = strlen(gen);

    if (!validBinary(data) || !validBinary(gen) ||
        n < 2 || gen[0] != '1' || gen[n - 1] != '1')
    {
        printf("\nInvalid binary input or polynomial!\n");
        return 1;
    }

    if (data_length + n >= MAX)
    {
        printf("\nInput too long!\n");
        return 1;
    }

    // Append n-1 zeros
    strcpy(padded, data);

    for (i = 0; i < n - 1; i++)
        padded[data_length + i] = '0';

    padded[data_length + n - 1] = '\0';

    printf("\nData padded with zeros: %s", padded);

    // Calculate CRC
    divide(padded, gen, check_value);

    printf("\nCRC or Check value is: %s", check_value);

    // Append CRC to original data
    strcpy(final_data, data);
    strcat(final_data, check_value);

    printf("\nFinal data to be sent: %s", final_data);

    // Receiver side
    printf("\n\nEnter the received data: ");
    scanf("%299s", received);

    if (!validBinary(received) ||
        strlen(received) != strlen(final_data))
    {
        printf("\nInvalid received data!\n");
        return 1;
    }

    // Check received data
    divide(received, gen, remainder);

    printf("\nRemainder at receiver: %s", remainder);

    for (i = 0; i < n - 1; i++)
    {
        if (remainder[i] == '1')
        {
            error = 1;
            break;
        }
    }

    if (error)
        printf("\n\nError detected!\n");
    else
        printf("\n\nNo error detected!\n");

    return 0;
}
