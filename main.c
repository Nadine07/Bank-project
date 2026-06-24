#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#define BG_WHITE (BACKGROUND_RED | BACKGROUND_GREEN |BACKGROUND_BLUE|BACKGROUND_INTENSITY)//white background
#define FG_PURPLE (FOREGROUND_BLUE )// text color
#include "validation.h"
#include "global.h"
#include "transactions.h"
#include "save.h"
#include "structs.h"
#include"bank_system.h"

typedef struct  //struct of users.txt file
{
    char username[100];
    char password[100];

} Users;

int END()
{
        int choice;
        printf("\nDo you want to go back to the menu or exit?\n");
        printf("1-MENU\n");
        printf("2-EXIT\n");
        choice = getchoice(1,2);
        switch(choice)
        {
        case 1:
            printf("going back to the menu...\n");
            return 1;
            break;
        case 2:
            printf("Exiting....");
            return 0;
            break;
        default:
            printf("Invalid choice");
            break;

        }
}

void Report(accounts*acc)
{
    char filename[20];
    char accnum[20];
    int skip=0,found=0,j=0;
    char ch;
    int count=0;
    printf("Enter your account number:");
    do
    {
        fgets(accnum, sizeof(accnum), stdin);
        accnum[strcspn(accnum, "\n")] = '\0';

    }
    while (!check_acc_num(accnum));
    for (j = 0; j < num_lines; j++)
    {
        if (strcmp(acc[j].acc_num, accnum) == 0)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Account not found!\n");
        return;
    }
    if(strcmp(acc[j].status,"active")!=0)
    {
        printf("Error! your account is inactive\n");
        return;
    }
    snprintf(filename, sizeof(filename), "%s.txt", acc[j].acc_num);
    FILE *ptr = fopen(filename,"r");
    if (!ptr||fgetc(ptr) == EOF)
    {
        printf("File is not found! or You have not done any transactions yet.\n");
        return;
    }

    printf("your last five transactions:\n");
    while ((ch=fgetc(ptr)) != EOF)
    {
        if(ch=='\n')
            count++;// count is number of newlines and the number of lines in the file
    }
    skip=count-5; // number of lines to skip
    fseek(ptr,0,SEEK_SET);
    if(count>5)
    {
        while((ch=fgetc(ptr) )!= EOF )
        {
            if(skip<=0)
                printf("%c",ch); //starts writing at the first non skipped line
            if(ch=='\n')
                skip--;

        }

    }
    else if(count<=5) //lines less than or equal 5
    {
        // we will write them all
        while((ch=fgetc(ptr) )!=EOF )
        {
            printf("%c",ch);

        }
    }

    fclose(ptr);
}

char*month(int month1)//returns month
{
    char*month = malloc(sizeof(char)*10);
    switch(month1)
    {
    case 1:
        strcpy(month, "January");
        break;
    case 2:
        strcpy(month, "February");
        break;
    case 3:
        strcpy(month, "March");
        break;
    case 4:
        strcpy(month, "April");
        break;
    case 5:
        strcpy(month, "May");
        break;
    case 6:
        strcpy(month, "June");
        break;
    case 7:
        strcpy(month, "July");
        break;
    case 8:
        strcpy(month, "August");
        break;
    case 9:
        strcpy(month, "September");
        break;
    case 10:
        strcpy(month, "October");
        break;
    case 11:
        strcpy(month, "November");
        break;
    case 12:
        strcpy(month, "December");
        break;
    }
    return month;
}
void print_information(accounts*acc,int j)//prints user information using index
{
    char*monthh = NULL;
    monthh = month(acc[j].d.month);
    printf("Account number : %s\n",acc[j].acc_num);
    printf("Name           : %s\n",acc[j].name);
    printf("Email address  : %s\n",acc[j].email_add);
    printf("Balance        : %.2f $\n",acc[j].balance);
    printf("Mobile         : %s\n",acc[j].mobile);
    printf("Date opened    : %s-%d\n",monthh,acc[j].d.year);
    printf("Status         : %s\n",acc[j].status);
    free(monthh);
}

int LOGIN()
{
    Users u[100];
    int found=0;
    int i=0;
    char enterUsername[100], enterPassword[100];

    FILE *ptr;
    ptr=fopen("users.txt", "r"); //pointer to read from file

    if(ptr==NULL)
    {
        printf("File users is not found.\n");
        exit(1);
    }

    printf("Please enter your username: ");
    fgets(enterUsername, sizeof(enterUsername), stdin);
    enterUsername[strcspn(enterUsername, "\n")] = '\0';

    printf("Please enter your password: ");
    fgets(enterPassword, sizeof(enterPassword), stdin);
    enterPassword[strcspn(enterPassword, "\n")] = '\0';

    while(!feof(ptr))
    {
        fscanf(ptr, "%s %s",u[i].username,u[i].password);

        if ((strcmp(u[i].username,enterUsername))== 0 && (strcmp(u[i].password,enterPassword)) == 0) //if username entered matches the file names 0 is returned by string compare
        {
            found=1;
            printf("Access granted.\n");
            return 1;
        }
        else
            i++;
    }
    if(found==0)
    {
        printf("Invalid username or password, please enter again.\n");
        LOGIN();
        return 1;
    }
    fclose(ptr);
}

accounts*LOAD( )
{
    num_lines=0;
    char str[500][500];
    int i=0;
    FILE *ptr;
    ptr=fopen("accounts.txt","r"); //read from accounts file

    if(ptr==NULL)
    {
        printf("Error while opening accounts file!");
        exit(1);
    }

    while(fgets(str[num_lines], 500, ptr))
    {
        str[num_lines][strcspn(str[num_lines],"\n")]='\0';
        num_lines++;
    }
    accounts *acc=(accounts *)malloc(sizeof(accounts)*num_lines); //since we do not know the size of array of struct
    if( acc==NULL)
    {
        printf("Error! Allocation Failure");
        exit(1);
    }

    i=0;
    int count;
    for(i=0; i<num_lines; i++)
    {
        count=0;
        char str_cpy[500];
        strcpy(str_cpy,str[i]);
        char *tokens[10]; //array of pointers
        char *token=strtok(str_cpy,",-");
        while(token != NULL && count<8)
        {
            tokens[count]=token;
            count++;
            token=strtok(NULL,",-");
        }
        if(count==8)
        {
            strcpy(acc[i].acc_num,tokens[0]);
            strcpy(acc[i].name,tokens[1]);
            strcpy(acc[i].email_add,tokens[2]);
            acc[i].balance=atof(tokens[3]); //conversion to long int
            strcpy(acc[i].mobile,tokens[4]);
            acc[i].d.month= atoi(tokens[5]);
            acc[i].d.year=atoi(tokens[6]);
            while (*tokens[7] == ' ')
              tokens[7]++;
             strcpy(acc[i].status, tokens[7]); //to remove leading spaces in status
            acc[i].withdrawn_today = 0.0;
            acc[i].last_withdraw_day = 0;
            acc[i].last_withdraw_month = 0;
            acc[i].last_withdraw_year = 0;

        }
    }
    fclose(ptr);
    return acc;
}


void MENU(accounts*acc)
{
    sleep(1);
    clear_screen();
     setcolor( FG_PURPLE,BG_WHITE);
    char ch;
    int option;
    printf("WELCOME!!\n");
    printf("Choose from the following menu:\n");
    printf("1-ADD             \n");
    printf("2-DELETE          \n");
    printf("3-MODIFY          \n");
    printf("4-SEARCH          \n");
    printf("5-ADVANCED SEARCH \n");
    printf("6-CHANGE_STATUS   \n");
    printf("7-WITHDRAW        \n");
    printf("8-DEPOSIT         \n");
    printf("9-TRANSFER        \n");
    printf("10-REPORT         \n");
    printf("11-PRINT(SORT)    \n");
    printf("12-DELETE MULTIPLE\n");
    printf("13-QUIT           \n");
    printf("Enter the number of the option.\n");
    option = getchoice(1,13);

    clear_screen();
    setcolor( FG_PURPLE,BG_WHITE);
    int end =0;
    switch(option)
    {
    case 1:
        end =0;
        printf("Adding is activated\n");
        addaccount(&acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 2:
        printf("Deleting is activated\n");
      Deleteacc(&acc);
        end = END();
        if (end == 1)
            MENU(acc);
        else
           QUIT2(acc);
        break;
    case 3:
        printf("Modifying is activated\n");
        MODIFY(acc);
        end = END();
        if (end == 1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 4:
        end =0;
        printf("Searching is activated\n");
        Search(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 5:
        end=0;
        printf("Advanced Searching is activated\n");
        ADVANCED_SEARCH(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 6:
        printf("Changing status is activated\n");
         changestatus(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 7:
        printf("Withdraw is activated\n");
        Withdraw(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 8:
        printf("Deposit is activated\n");
        DEPOSIT(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 9:
        printf("Transfer is activated\n");
        TRANSFER(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 10:
        printf("Report is activated\n");
        Report(acc);
         end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
    case 11:
        printf("Print(sort) is activated\n");
        printsort(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;
   case 12:
        printf("Deleting Multiple is activated\n");
        DELETEMULTIPLE(acc);
        end = END();
        if (end==1)
            MENU(acc);
        else
            QUIT2(acc);
        break;

    case 13:
       QUIT2(acc);
        break;

    default:
        printf("Invalid input\n");
        break;
    }

}

void ADVANCED_SEARCH(accounts*acc)
{
    int check =1;
    char keyword[40];
    int found =0;
    int j,k;
    printf("Enter keyword: ");
     fgets(keyword, sizeof(keyword), stdin);
     keyword[strcspn(keyword, "\n")] = '\0';
    do
    {
        check = 1;
        for(j=0; keyword[j]!='\0'; j++)
        {
            if(isalpha(keyword[j]))
            {
                continue;
            }
            check = 0;
            printf("Search key can't contain letters or symbols\n");
            printf("Enter keyword: ");

        }
    }
    while(check==0);
    char *pos = NULL;
    for(j=0; keyword[j]!='\0'; j++)
    {
        keyword[j]= tolower(keyword[j]);
    }
    for(j=0; j<num_lines; j++)
    {
        char compare[30];
        strcpy(compare,acc[j].name);
        for(k=0; compare[k]!='\0'; k++)
            compare[k]=tolower(compare[k]);
        pos = strstr(compare,keyword);
        if (pos==NULL)
        {
            continue;
        }
        found =1;
        print_information(acc,j);
        printf("\n\n");
    }
    if(found==0)
    {
        printf("Keyword not found");
    }
}

void QUIT2(accounts*acc)
{
    sleep(1);
    clear_screen();
    setcolor( FG_PURPLE,BG_WHITE);
    printf("You have just logged out\n");
    printf("Going back to the login page....\n");
    MENU1(acc);

}
void QUIT1()
{
    printf("Program terminated succesfully...\n");
    exit(0);
}

void Search(accounts *acc)//function takes account number and returns information.
{
    int j;
    int check=0;
    char accnum[20];
    int found =0;
    printf("Enter account number for the account you want to search for:");
    do
    {
        fgets(accnum, sizeof(accnum), stdin);
        accnum[strcspn(accnum, "\n")] = '\0';
        check = check_acc_num(accnum);
    }
    while(check==0);
    for(j=0; j<num_lines; j++)
    {
        if(strcmp(accnum,(acc)[j].acc_num)==0)
        {
            printf("Account found\n");
            printf("******************************************\n");
            found = 1;
            print_information(acc,j);
            break;
        }
    }
    if(found==0)
    {
        printf("Account number not found.\n");
    }
}

void sortbyname( accounts acc[] )
{
    int i,j;
    accounts temp;
    for(i=0; i<num_lines-1; i++)
    {
        for(j=i+1; j<num_lines; j++)
        {
            if(strcmp(acc[i].name,acc[j].name)>0)
            {
                temp=acc[i];
                acc[i]=acc[j];
                acc[j]=temp;
            }
        }
    }
}

void sortbydate(accounts acc[])
{
    int i,j;
    accounts temp;
    for(i=0; i<num_lines; i++)
    {
        for(j=i+1; j<num_lines; j++)
        {
            if(acc[i].d.year>acc[j].d.year||(acc[i].d.year==acc[j].d.year && (acc[i].d.month>acc[j].d.month)))
            {
                temp=acc[i];
                acc[i]=acc[j];
                acc[j]=temp;
            }
        }
    }

}

void sortbybalance(accounts acc[])
{

    int i,j;
    accounts temp;
    for(i=0; i<num_lines-1; i++)
    {
        for(j=i+1; j<num_lines; j++)
        {
            if(acc[i].balance>acc[j].balance)
            {
                temp=acc[i];
                acc[i]=acc[j];
                acc[j]=temp;
            }
        }
    }

}
void sortbystatus(accounts acc[])
{

    int i,j;
    accounts temp;
    for(i=0; i<num_lines-1; i++)
    {
        for(j=i+1; j<num_lines; j++)
        {
            if(strcmp(acc[i].status,acc[j].status)>0)
            {
                temp=acc[i];
                acc[i]=acc[j];
                acc[j]=temp;
            }
        }
    }

}

void printsort(accounts acc[])
{

    char input[100];
    int choice;

    printf("SORT BY:\n");
    printf("1.Name\n");
    printf("2.Balance\n");
    printf("3.Date Opened\n");
    printf("4.Status\n");

    choice=getchoice(1,4);

    switch(choice)
    {

    case 1:
        sortbyname(acc);
        break;
    case 2:
        sortbybalance(acc);
        break;
    case 3:
        sortbydate(acc);
        break;
    case 4:
        sortbystatus(acc);
        break;

    }
    print(acc);

}

void print(accounts acc[])
{
    int i;
    for(i=0; i<num_lines; i++)
    {
        printf("Account number: %s\n",acc[i].acc_num);
        printf("Name: %s\n",acc[i].name);
        printf("Balance: %.2f $\n",acc[i].balance);
        printf("Date Opened: %d-%d\n",acc[i].d.month,acc[i].d.year);
        printf("Status: %s\n",acc[i].status);
    }

}
MENU1(accounts*acc)
{
    int choice;
    printf("Welcome to the login page!!\n");
    printf("1-LOGIN\n");
    printf("2-EXIT\n");
    choice = getchoice(1,2);
    if(choice==1)
    {
        clear_screen();
        setcolor( FG_PURPLE,BG_WHITE);
        if( LOGIN()==1)
        {
            acc = LOAD();
            MENU(acc);
        }
    }
    else
        QUIT1();
}

int main()
{   setcolor(FG_PURPLE, BG_WHITE);
     clear_screen();
    accounts*acc=NULL;
    MENU1(acc);
    free(acc);
    return 0;
}

