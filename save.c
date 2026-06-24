#include <string.h>
#include<ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include"save.h"
#include "structs.h"
#include "global.h"

void SAVE(accounts*acc)
{
    int k;
    FILE*ptr=fopen("accounts.txt","w");
    if(ptr==NULL)
    {
        printf("Failed to open the file!!");
    }
    else
    {
        for(k=0; k<num_lines; k++)
        {
            fprintf(ptr,"%s,%s,%s,%.2f,%s,%d-%d, %s\n",
                    acc[k].acc_num,
                    acc[k].name,
                    acc[k].email_add,
                    acc[k].balance,
                    acc[k].mobile,
                    acc[k].d.month,
                    acc[k].d.year,
                    acc[k].status);
        }

    }
    fclose(ptr);
}

int ASK_To_SAVE()
{
    int choice;
    printf("Do you want to save changes and confirm transactions or discard changes?\n");
    printf("1-SAVE   \n");
    printf("2-DISCARD\n");
    printf("Choose 1 or 2.");
    choice = getchoice(1,2);
    if(choice==1)
        return 1;
    else
        return 0;

}

int getchoice( int min, int max)
{
    char input[100];
    int i;
    while(1)
    {
        printf("Enter your choice: ");
        if(!fgets(input,sizeof(input),stdin))
        {
            printf("Invalid input.\n");
            continue;
        }

        input[strcspn(input,"\n")]='\0';
        int digitc=1;
        for(i=0; input[i]!='\0'; i++)
        {
            if(!isdigit((unsigned char)input[i]))
            {
                digitc=0;
                break;
            }
        }
        if(!digitc)
        {
            printf("Invalid input. ONLY digits allowed!\n");
            continue;
        }

        int choice=atoi(input);
        if(choice<min|| choice>max)
        {
            printf("Invalid input. Enter a number between %d and %d\n",min,max);
            continue;
        }
        return choice;
    }
}

