#include <string.h>
#include<ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include"structs.h"
#include"global.h"
#include"save.h"
#include"validation.h"
#include<windows.h>
#define BG_WHITE (BACKGROUND_RED | BACKGROUND_GREEN |BACKGROUND_BLUE|BACKGROUND_INTENSITY)//white background
#define FG_PURPLE (FOREGROUND_BLUE )// text color
#include<time.h>
#include"transactions.h"
void setcolor(int txt,int background)
{
    // Set text + background color
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), txt | background);
}

void clear_screen(void)
{
    system("cls");
}
void addaccount(accounts **acc)
{
    accounts newacc;
    char filename[20];
    int j,duplicate,check;
     printf("Enter the account number you want: \n");
   do
    {
        duplicate = 0;
         fgets(newacc.acc_num, sizeof(newacc.acc_num), stdin);
        newacc.acc_num[strcspn(newacc.acc_num, "\n")] = '\0';


        check=check_acc_num1(newacc.acc_num);
        if(check==0){
                printf("Enter the account number you want: \n");
            continue;
        }
        for (j = 0; j < num_lines; j++)
        {
            if (strcmp((*acc)[j].acc_num, newacc.acc_num) == 0)
            {
                printf("This is a duplicate account!\n");
                printf("Enter the account number you want: \n");
                duplicate = 1;
                break;
            }
        }

    } while (duplicate||check==0);

     while(1){
    printf("Enter the name of the owner of the account: ");
    fgets(newacc.name, sizeof(newacc.name), stdin);
        newacc.name[strcspn(newacc.name, "\n")] = '\0';

    if(!validatename(newacc.name)){
        printf(" Account name must contain only letters\n");
        continue;
    }
    break;
}
    while(1)
    {
        printf("Enter email address: ");
        fgets(newacc.email_add, sizeof(newacc.email_add), stdin);
        newacc.email_add[strcspn(newacc.email_add, "\n")] = '\0';

        if(!validateemail(newacc.email_add))
        {
            continue;
        }
        break;
    }

    char balancestr[50];

    while(1)
    {
        printf("Enter balance: ");
        fgets(balancestr,sizeof(balancestr),stdin);
        balancestr[strcspn(balancestr,"\n")]='\0';
        if(!validatebalance(balancestr,&newacc.balance))
        {
            printf("Balance must contain only digits\n");
            continue;
        }
        if(validatebalance(balancestr,&newacc.balance)==-1)
        {
            printf("Balance must have at most one decmail point\n");
            continue;
        }
        break;
    }

    while(1)
    {
        printf("Enter Mobile: ");
        fgets(newacc.mobile, sizeof(newacc.mobile), stdin);
        newacc.mobile[strcspn(newacc.mobile, "\n")] = '\0';

        if(!validatemobile(newacc.mobile))
        {
            printf("Phone number must be exactly 11 digits\n");
            continue;
        }
        if(validatemobile(newacc.mobile)==-1)
        {
            printf("Phone number must be ALL digits\n");
            continue;
        }
        break;
    }
    if (ASK_To_SAVE())
    {
        clear_screen();
        setcolor( FG_PURPLE,BG_WHITE);
        *acc = realloc(*acc, sizeof(accounts) * (num_lines+1));
        if(*acc==NULL)
        {
            printf("Memory Error!");
            exit(1);
        }
        newacc.d = currentdate();
        strcpy(newacc.status, "active");
        (*acc)[num_lines] = newacc;
        if(strcmp(newacc.d.month_name,"January")==0)
            (*acc)[num_lines].d.month=1;
        else if(strcmp(newacc.d.month_name,"February")==0)
            (*acc)[num_lines].d.month=2;
        else if(strcmp(newacc.d.month_name,"March")==0)
            (*acc)[num_lines].d.month=3;
        else if(strcmp(newacc.d.month_name,"April")==0)
            (*acc)[num_lines].d.month=4;
        else if(strcmp(newacc.d.month_name,"May")==0)
            (*acc)[num_lines].d.month=5;
        else if(strcmp(newacc.d.month_name,"June")==0)
            (*acc)[num_lines].d.month=6;
        else if(strcmp(newacc.d.month_name,"July")==0)
            (*acc)[num_lines].d.month=7;
        else if(strcmp(newacc.d.month_name,"August")==0)
            (*acc)[num_lines].d.month=8;
        else if(strcmp(newacc.d.month_name,"September")==0)
            (*acc)[num_lines].d.month=9;
        else if(strcmp(newacc.d.month_name,"October")==0)
            (*acc)[num_lines].d.month=10;
        else if(strcmp(newacc.d.month_name,"November")==0)
            (*acc)[num_lines].d.month=11;
        else if(strcmp(newacc.d.month_name,"December")==0)
            (*acc)[num_lines].d.month=12;
        (*acc)[num_lines].withdrawn_today = 0.0;
        (*acc)[num_lines].last_withdraw_day = 0;
        (*acc)[num_lines].last_withdraw_month = 0;
        (*acc)[num_lines].last_withdraw_year = 0;
        snprintf(filename, sizeof(filename), "%s.txt", newacc.acc_num);
        FILE * afp = fopen(filename,"w");
        if(afp==NULL)
            printf("Failed to open the file");
        fclose(afp);
        num_lines++;
        SAVE(*acc);
        printf("Data saved successfully");
    }
    else
    {
        printf("Discarding changes..");
    }

}
void Deleteacc(accounts **acc)
{
    char accnum[20];
    int i,found=0;
    printf("Enter account number you want to delete:");
    do
    {
        fgets(accnum, sizeof(accnum), stdin);
        accnum[strcspn(accnum, "\n")] = '\0';
    }
    while (!check_acc_num(accnum));

    for ( i= 0; i < num_lines; i++)
    {
        if (strcmp((*acc)[i].acc_num, accnum) == 0)
        {
            found++;
            break;
        }
    }
    int index=i;  //exits the loop at i=index to be deleted
    if(found==0)
    {
        printf("Error account number not found!\n");
        return;
    }
    else if(found==1&& ASK_To_SAVE())
    {
        for(index; index<num_lines-1; index++) //shifting from the position of the account to be deleted
            (*acc)[index]=(*acc)[index+1];

        *acc = realloc(*acc, sizeof(accounts) * (num_lines-1));  //resize of the array
        if (*acc == NULL&&num_lines > 1)
        {
            printf("Memory error!\n");
            exit(1);
        }
        num_lines--;
        SAVE(*acc);
        printf("Account deleted successfully!\n");
    }
    else
        printf("Discarding changes...");

    }

void changestatus( accounts acc[])
{
char accnum[12];
int i,found=0;
char choicestr[10];
int choice;

printf("Enter the account number of the account you want to change the status of: ");
do{
    fgets(accnum,sizeof(accnum),stdin);
    accnum[strcspn(accnum,"\n")]='\0';
}
while(!check_acc_num(accnum));

for(i=0;i<num_lines;i++){
    if(strcmp(acc[i].acc_num,accnum)==0){
        found=1;
        break;
    }
}
if(!found){
   printf("Account doesn't exist!\n");
    return;
   }

printf("Account found!");
printf("Current status of that account is %s\n",acc[i].status);
printf("1.Activate.\n");
printf("2.Deactivate.\n");
printf("Enter the number of your choice: \n");

do{
    fgets(choicestr,sizeof(choicestr),stdin);
    choicestr[strcspn(choicestr,"\n")]='\0';
    if(strlen(choicestr)!=1 || (choicestr[0]!='1'&& choicestr[0]!='2')){
        printf("Invalid input! Please enter 1 or 2.");
        continue;
    }
    choice=atoi(choicestr);
    break;
}
while(1);

if((choice==1 && strcmp(acc[i].status , "active")==0)||(choice==2 && strcmp(acc[i].status , "inactive")==0)){
    printf("Status is the same. No changes occured!\n");
    return;
}
if(ASK_To_SAVE())
{
    if(choice==1)
        strcpy(acc[i].status,"active");
    else
        strcpy(acc[i].status,"inactive");
    SAVE(acc);
    printf("Status is updated and save successfully!\n");
}
else
    printf("Changes are discarded!\n");
}

void MODIFY(accounts *acc)
{
    char new_Name[100];
    char new_Email[100];
    char new_Mobile[20];
    char accnum[20];

    int i,found=0,choice;
    printf("Enter account number you want to modify: ");
    do
    {
        fgets(accnum, sizeof(accnum), stdin);
        accnum[strcspn(accnum, "\n")] = '\0';
    }
    while (!check_acc_num(accnum));

    for ( i= 0; i < num_lines; i++)
    {
        if (strcmp((acc)[i].acc_num, accnum) == 0)
        {
            found++;
            break;
        }
    }
    if(!found)
    {
        printf("Account not found!");
        return;
    }
    else
        printf("Account is found!\n");
    print_information(acc,i);
    strcpy(new_Name, acc[i].name);  // initiallize them in case user said no
    strcpy(new_Email, acc[i].email_add);
    strcpy(new_Mobile, acc[i].mobile);

    char test[10];

    printf("Do you want to change the name?\n");
    printf("1.Yes\n2.No\n");
    printf("Enter choice: ");

    do
    {
        fgets(test,sizeof(test),stdin);
        test[strcspn(test,"\n")]='\0';

        if(strlen(test)!=1 || (test[0]!='1'&&test[0]!='2'))
        {
            printf("Invalid input! Enter only 1 or 2: ");
            continue;

        }

        choice=atoi(test);
        break;

    }
    while(1);

    if(choice==1)
    {
        while(1)
        {
            printf("Enter the new name: ");
            fgets(new_Name,sizeof(new_Name),stdin);
            new_Name[strcspn(new_Name,"\n")]='\0';
            if(!validatename((new_Name)))
            {
                printf("Name must contain only letters.\n");
                continue;

            }
            break;
        }

    }
    printf("Do you want to change the email?\n");
    printf("1.Yes\n2.No\n");
    printf("Enter choice: ");

    do
    {
        fgets(test,sizeof(test),stdin);
        test[strcspn(test,"\n")]='\0';

        if(strlen(test)!=1 || (test[0]!='1'&&test[0]!='2'))
        {
            printf("Invalid input! Enter only 1 or 2: ");
            continue;

        }

        choice=atoi(test);
        break;

    }
    while(1);


    if(choice==1)
    {
        while(1)
        {
            printf("Enter the new email: ");
            fgets(new_Email,sizeof(new_Email),stdin);
            new_Email[strcspn(new_Email,"\n")]='\0';

            if(!validateemail(new_Email))
            {
                continue;

            }
            break;
        }

    }
    printf("Do you want to change the phone number?\n");
    printf("1.Yes\n2.No\n");
    printf("Enter choice: ");

    do
    {
        fgets(test,sizeof(test),stdin);
        test[strcspn(test,"\n")]='\0';

        if(strlen(test)!=1 || (test[0]!='1'&&test[0]!='2'))
        {
            printf("Invalid input! Enter only 1 or 2: ");
            continue;

        }

        choice=atoi(test);
        break;

    }
    while(1);

    if(choice==1)
    {
        while(1)
        {
            printf("Enter the phone number: ");

            fgets(new_Mobile,sizeof(new_Mobile),stdin);
            new_Mobile[strcspn(new_Mobile,"\n")]='\0';

            int valid=validatemobile(new_Mobile);

            if(!valid)
            {
                printf("Phone number must be exactly 11 digits.\n");
                continue;

            }

            if(valid==-1)
            {
                printf("Phone number must be all digits.\n");
                continue;
            }

            break;
        }

    }

    if(ASK_To_SAVE())
    {
        printf("Account modified successfully!\n");
        strcpy((acc)[i].name,new_Name);
        strcpy((acc)[i].email_add,new_Email);
        strcpy((acc)[i].mobile,new_Mobile);
        SAVE(acc);
        printf("Data Saved successfully...");

    }
    else
        printf("Discarding changes....");

}

void DELETE_INDEX(accounts**acc,int index)
{
    for(index; index<num_lines-1; index++) //shifting from the position of the account to be deleted
            (*acc)[index]=(*acc)[index+1];

        *acc = realloc(*acc, sizeof(accounts) * (num_lines-1));  //resize of the array
        if (*acc == NULL&&num_lines > 1)
        {
            printf("Memory error!\n");
            exit(1);
        }
        num_lines--;
}

int MONTHS_BETWEEN(date_open accountdate)
{
    int diff=0;
    date_open today_date = currentdate();
    int year_diff = today_date.year - accountdate.year;
    if(year_diff == 0)
    {
        diff = (today_date.month) - (accountdate.month);
        return diff;
    }
    else if(year_diff==1)
    {
        diff = (today_date.month + 12) - accountdate.month;
        return diff;
    }
    else
        return 4;

}
void DELETE_BY_DATE(accounts*acc)
{
    char input[20];
    int s_month,s_year;
    int j,k;
    printf("Enter the date you want to delete the accounts created in(YYYY-MM):");
    while(1)
    {
        while(1)
        {
            fgets(input,sizeof(input),stdin);
            input[strcspn(input, "\n")] = '\0';
            for(j=0;j<input[j]!='\0';j++)
            {
                if(input[j]==' ')
                {
                    for(k=j;k<input[k]!='\0';k++)
                    {
                        input[k]=input[k+1];
                    }
                    j--;
                }
            }
            if(strlen(input)!=7)
            {
                printf("Enter a valid format(YYYY-MM): ");
                continue;
            }

            if(input[4]!='-')
                {
                    printf("Enter a valid format(YYYY-MM):");
                    continue;
                }
            for(j=0;j<strlen(input);j++)
            {
                if(!isdigit(input[j])&& j!=4)
                {
                    printf("NO letters or symbols allowed!!");
                    continue;
                }
            }
            break;
        }
    char*token= strtok(input,"-");
    char yea[6];
    strcpy(yea,token);
    char mont[4];
    token = strtok(NULL," ");
    strcpy(mont,token);
    s_month = atoi(mont);
    s_year = atoi(yea);
    if(s_year<1990 || s_year> 2025)
    {
        printf("Enter a valid date(1900-2025): \n");
        continue;
    }
    if(s_month<1 || s_month>12)
    {
          printf("Enter a valid date: \n");
          continue;
    }
    break;
}
int found = 0;
for(j=0;j<num_lines;j++)
{
    if(acc[j].d.year==s_year &&acc[j].d.month==s_month && acc[j].balance==0)
    {
        found = 1;
        continue;
    }
}
if(found==0)
{
    printf("No account was opened on such date and their balance equal zero");
}
else
{
    int count =0;
    int save = ASK_To_SAVE();
    if(save)
    {
        for(j=0;j<num_lines;j++)
        {
             if(acc[j].d.year==s_year &&acc[j].d.month==s_month &&acc[j].balance==0 )
            {
                DELETE_INDEX(&acc,j);
                count++;
                j--;
            }
        }
        printf("%d account/accounts deleted successfully",count);
        SAVE(acc);
    }
    else
    {
        printf("Discarding changes...");
    }

}

}
 void DELETE_INACTIVE(accounts*acc)
 {
     int j,count =0;
     printf("Checking inactive accounts with balance = 0\n");
     for(j=0;j<num_lines;j++)
     {
         if(strcmp(acc[j].status,"inactive")==0 && acc[j].balance == 0 && MONTHS_BETWEEN(acc[j].d)>3)
         {
            count++;
         }
     }
     if(count ==0)
     {
         printf("No accounts found that are inactive for more than 3 months and their balance equals zero");
     }
     else
     {
        if(ASK_To_SAVE())
        {
            for(j=0;j<num_lines;j++)
            {
             if(strcmp(acc[j].status,"inactive")==0 && acc[j].balance == 0 && MONTHS_BETWEEN(acc[j].d)>3)
             {
                 DELETE_INDEX(&acc,j);
                 j--;
             }
            }
            printf("%d account/accounts deleted sucessfully",count);
            SAVE(acc);
        }
        else
            {
                printf("Discarding changes....");

            }

     }


 }

void DELETEMULTIPLE(accounts*acc)
{
    int choice;
    char ch;
    printf("Do you want to delete by date or inactive accounts??\n");
    printf("1-By Date\n");
    printf("2-Inactive accounts\n");
    printf("Enter 1 or 2:\n");
    choice = getchoice(1,2);
        switch(choice)
        {
        case 1:
            DELETE_BY_DATE(acc);
            break;
        case 2:
            DELETE_INACTIVE(acc);
            break;
        default:
            break;

        }
}
