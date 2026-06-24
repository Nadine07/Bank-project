#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "validation.h"

int check_acc_num(char*num)//function that validates the acc_num
{
    int check,j;
    check=1;
    int length = strlen(num);
    if(length!=10)
    {
        check =0;
        printf("Error!\nLength must be 10 chars exactly\n");
        printf("Enter account number you want:\n");
        return check;
    }
    for(j=0; j<length; j++)
    {
        if (isspace((unsigned char)num[j]))
        {
            printf("Error!\nSpaces are not allowed in account number\n");
            printf("Enter account number you want:\n");
            return 0;
        }
        if(!isdigit((unsigned char)num[j]))
        {
            check=0;
            printf("Error!\nNo letters or symbols allowed\n");
            printf("Enter account number you want:\n");
            break;
        }
    }
    return check;
}
int check_acc_num1(char*num)//function that validates the acc_num
{
    int check,j;
    check=1;
    int length = strlen(num);
    if(length!=10)
    {
        check =0;
        printf("Error!\nLength must be 10 chars exactly\n");
        return check;
    }
    for(j=0; j<length; j++)
    {
        if (isspace((unsigned char)num[j]))
        {
            printf("Error!\nSpaces are not allowed in account number\n");
            return 0;
        }
        if(!isdigit((unsigned char)num[j]))
        {
            check=0;
            printf("Error!\nNo letters or symbols allowed\n");
            break;
        }
    }
    return check;
}
int validatename(char name[])
{
    int i;

    if(strlen(name)==0) return 0;
    for(i=0; name[i]!='\0'; i++)
    {
        if(!((name[i] >= 'A' &&name[i] <= 'Z')||(name[i] >= 'a' && name[i] <= 'z')|| name[i]==' '))
        {
            return 0;
        }
    }
    return 1;
}

int validateemail(char email[])
{

    int i,count=0;
    if(strlen(email)==0)return 0;
    if(email[0]=='.') {
            printf("Dot at the start of the email!\n");
            return 0;}
     for (i = 0; email[i] != '\0'; i++)
    {
        if (isspace((unsigned char)email[i]))
        {
            printf("Email must not contain spaces\n");
            return 0;
        }
    }
    for(i=0 ; email[i]!='\0'; i++)
    {
        if(isdigit((unsigned char)email[i]))
            count++;
    }
    if(count==strlen(email))
    {
        printf("Email address can not be all numbers\n");
        return 0;
    }

    char *ptr1=strstr(email,"@");
    if(ptr1==NULL)
    {
        printf("Error!Email address does not include @\n");
        return 0;
    }
    if(ptr1==email )
    {
        printf("Error! @ can not be at the beginning of the email address\n");
        return 0;
    }
    if(*(ptr1+1)=='\0')
    {
        printf("Error! @ can not be at the end of the email address\n");
        return 0;
    }
    if(strchr(ptr1+ 1, '@') != NULL)
    {
        printf("Error! multiple @ in the email address\n");
        return 0;
    }
    char *dot = strchr(ptr1+ 1, '.');
    if (dot==NULL || *(dot + 1) == '\0' || *(ptr1+ 1) == '.'||*(ptr1-1)=='.')
    {
        printf("Invalid email format\n");
        return 0;
    }
    for (i = 0; email[i] != '\0'; i++)
    {
        if (email[i]=='/'||email[i]=='!'||email[i]=='#'||
                    email[i]=='$'||email[i]=='&'||email[i]=='*'||email[i]=='%')
        {
            printf("Email must not contain special characters\n");
            return 0;
        }
    }


    return 1;

}

int validatemobile(char mobile[])
{
    int i;
    for (i = 0; mobile[i] != '\0'; i++)
    {
        if (isspace((unsigned char)mobile[i]))
        {
            printf("phone number must not contain spaces\n");
            return 0;
        }
    }
    if(strlen(mobile)!=11) return 0;
    for(i=0; i<11; i++)
    {
        if(mobile[i]<'0' || mobile[i]>'9') return -1;
    }
    return 1;
}

int validatebalance(char balancestr[],double *balance)
{
    int i, dotcount=0;

    if(strlen(balancestr)==0) return 0;
    for (i = 0; balancestr[i] != '\0'; i++)
    {
        if (isspace((unsigned char)balancestr[i]))
        {
            printf("Balance must not contain spaces\n");
            return 0;
        }
    }
    for(i=0; balancestr[i]!='\0'; i++)
    {

        if(balancestr[i]=='.')
        {
            dotcount++;
            if(dotcount>1) return -1;
        }
        else if(balancestr[i]<'0'|| balancestr[i]>'9')
        {
            return 0;
        }
    }
    *balance=atof(balancestr);
    return 1;
}
