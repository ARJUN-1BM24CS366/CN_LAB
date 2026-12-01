
#include <stdio.h>
#include <string.h>

void crcDivision(char data[], char generator[], int dataLen, int genLen)
{
    int i, j;

    for (i = 0; i <= dataLen - genLen; i++)
    {
        if (data[i] == '1')
        {
            for (j = 0; j < genLen; j++)
            {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }
}

int main()
{
    char generator[50], message[100];
    char temp[150], received[150], transmitted[150];
    int msgLen, genLen, recvLen, i, error = 0;

    printf("Enter the generation polynomial:\n");
    scanf("%49s", generator);

    genLen = strlen(generator);

    if (genLen < 2 || generator[0] != '1')
    {
        printf("Invalid generator polynomial\n");
        return 1;
    }

    printf("Enter the message:\n");
    scanf("%99s", message);

    msgLen = strlen(message);

    // Append zeros
    strcpy(temp, message);

    for (i = 0; i < genLen - 1; i++)
        temp[msgLen + i] = '0';

    temp[msgLen + genLen - 1] = '\0';

    printf("\nMessage polynomial appended with zeros:\n");
    printf("%s\n", temp);

    // Perform CRC division
    crcDivision(temp, generator, strlen(temp), genLen);

    // Display checksum
    printf("Checksum (remainder):\n");

    for (i = msgLen; i < msgLen + genLen - 1; i++)
        printf("%c", temp[i]);

    // Append checksum
    strcpy(transmitted, message);

    for (i = 0; i < genLen - 1; i++)
        transmitted[msgLen + i] = temp[msgLen + i];

    transmitted[msgLen + genLen - 1] = '\0';

    printf("\n\nMessage with checksum appended:\n");
    printf("%s\n", transmitted);

    // Receive transmitted message
    printf("Enter the received message:\n");
    scanf("%149s", received);

    recvLen = strlen(received);

    if (recvLen < genLen)
    {
        printf("Invalid received message\n");
        return 1;
    }

    // Copy received message into temporary array
    strcpy(temp, received);

    // Perform CRC checking
    crcDivision(temp, generator, recvLen, genLen);

    // Check remainder
    for (i = recvLen - genLen + 1; i < recvLen; i++)
    {
        if (temp[i] != '0')
        {
            error = 1;
            break;
        }
    }

    if (error == 0)
        printf("Received polynomial is error-free\n");
    else
        printf("Received polynomial contains error\n");

    return 0;
}
