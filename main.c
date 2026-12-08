
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LEN 50

int main()
{
    char text[1000];
    char words[MAX_WORDS][MAX_LEN];
    int count[MAX_WORDS] = {0};
    int total = 0, found;

    printf("===== WORD CLOUD MAKER =====\n");

    printf("Enter a sentence:\n");
    fgets(text, sizeof(text), stdin);

    for (int i = 0; text[i]; i++)
        text[i] = tolower((unsigned char)text[i]);

    char *word = strtok(text, " ,.!?;:\n\t");

    while (word != NULL && total < MAX_WORDS)
    {
        found = 0;

        for (int i = 0; i < total; i++)
        {
            if (strcmp(words[i], word) == 0)
            {
                count[i]++;
                found = 1;
                break;
            }
        }

        if (!found)
        {
            strncpy(words[total], word, MAX_LEN - 1);
            words[total][MAX_LEN - 1] = '\0';
            count[total] = 1;
            total++;
        }

        word = strtok(NULL, " ,.!?;:\n\t");
    }

    printf("\n===== GENERATED WORD CLOUD =====\n\n");

    for (int i = 0; i < total; i++)
    {
        printf("%-15s ", words[i]);

        for (int j = 0; j < count[i]; j++)
            printf("*");

        printf("\n");
    }

    printf("\n===== WORD FREQUENCY =====\n");

    for (int i = 0; i < total; i++)
        printf("%s : %d\n", words[i], count[i]);

    return 0;
}
