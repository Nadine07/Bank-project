#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "transactions.h"
#include "structs.h"
#include "global.h"
#include "save.h"
#include <time.h>

date_open currentdate()       //current date insertion
{
     date_open d;
    time_t t = time(NULL);
    struct tm now = *localtime(&t);
    const char* months[12] = {"January","February","March","April","May","June",
                              "July","August","September","October","November","December"
                             };
    strcpy(d.month_name, months[now.tm_mon]);
    d.year = now.tm_year + 1900;
    d.day = now.tm_mday;
    d.month = now.tm_mon + 1;

    return d;
}


int Dailylimit(double amount,int index,accounts *acc)
{
    date_open today=currentdate();
    /* new day → reset counter */
    if (acc[index].last_withdraw_day!= today.day ||
            acc[index].last_withdraw_month != today.month ||
            acc[index].last_withdraw_year != today.year)
    {
        acc[index].withdrawn_today = 0.0;
        acc[index].last_withdraw_day = today.day;
        acc[index].last_withdraw_month =today.month ;
        acc[index].last_withdraw_year =today.year ;
    }
    if (acc[index].withdrawn_today + amount > 50000)
    {
        printf("Daily withdrawal limit exceeded!\n");
        printf("Remaining today: %.5f\n",50000- acc[index].withdrawn_today);
        return 0; //returns zero if the dailylimit exceeded
    }

    return 1;  //returns one if successed
}

void Withdraw(accounts*acc)
{
    char filename[20];
    char accnum[20];
    char amount[100];
    int j, found = 0;
    printf("Enter account number: ");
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
    double temp;
    int valid;
    printf("Enter amount to withdraw:");
    do
    {
        fgets(amount, sizeof(amount), stdin);
        amount[strcspn(amount, "\n")] = '\0';
         valid = validatebalance(amount, &temp);
    if (valid == 0)
        printf("Amount must contain only digits\n");
    else if (valid == -1)
        printf("Amount must have at most one decimal point\n");
    }while (valid!=1);

   double amount_float=temp;
    if (amount_float > acc[j].balance)
    {
        printf("Insufficient balance!\n");
        return;
    }
    else if(amount_float>10000)
    {
        printf("You exceeded the maximum limit of withdrawal at once operation!\n");
        return;
    }

    if (!Dailylimit(amount_float, j, acc))
        return;
    if(strcmp(acc[j].status,"active")!=0)//in case there was newline or not
    {
        printf("Error! your account is inactive\n");
        return;
    }
    else if(ASK_To_SAVE())
    {
        acc[j].balance -= amount_float;
        acc[j].withdrawn_today += amount_float;
        SAVE(acc);
        printf("Withdrawal successful!\n");
        printf("Remaining balance: %.2f\n", acc[j].balance);
        snprintf(filename, sizeof(filename), "%s.txt", acc[j].acc_num);
        FILE * newfp = fopen(filename,"a");
        if(newfp==NULL)
            printf("Failed to open the file..\n");
        fseek(newfp,0, SEEK_END);
        fprintf(newfp,"User withdrew %.2f\n",acc[j].withdrawn_today);
        fclose(newfp);
    }

}

void DEPOSIT(accounts*acc)
{
    char filename[20];
    char accnum[20];
    char amount[100];
    int j, found = 0;
    printf("Enter account number: ");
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
    double temp;
    int valid;
    printf("Enter amount to deposit:");
    do
    {
        fgets(amount, sizeof(amount), stdin);
        amount[strcspn(amount, "\n")] = '\0';
         valid = validatebalance(amount, &temp);
    if (valid == 0)
        printf("Amount must contain only digits\n");
    else if (valid == -1)
        printf("Amount must have at most one decimal point\n");
    }while (valid!=1);

   double amount_float=temp;
    if(amount_float>10000)
    {
        printf("You exceeded the maximum limit of depositing at once operation!\n");
        return;
    }
    if(strcmp(acc[j].status,"active")!=0)
    {
        printf("Error! your account is inactive\n");
        return;
    }
    else if(ASK_To_SAVE())
    {
        acc[j].balance += amount_float;
        SAVE(acc);
        printf("Depositing successful!\n");
        printf("New balance: %.2f\n", acc[j].balance);
        snprintf(filename, sizeof(filename), "%s.txt", acc[j].acc_num);
        FILE * newfp = fopen(filename,"a");
        if(newfp==NULL)
            printf("Failed to open the file..\n");
        fseek(newfp,0, SEEK_END);
        fprintf(newfp,"User deposited %.2f\n",amount_float);
        fclose(newfp);
    }

}

void TRANSFER(accounts*acc)
{
    char send_acc[20];
    char receive_acc[20];
    char amount[200];
    int i,valid;
    int receive_count=-1,send_count=-1;
    double amount_number;

    printf("Enter the sender's account number: ");
    do
    {
        fgets(send_acc, sizeof(send_acc), stdin);
        send_acc[strcspn(send_acc, "\n")] = '\0';

    }
    while (!check_acc_num(send_acc));

    printf("Enter the receiver's account number: ");
    do
    {
        fgets(receive_acc, sizeof(receive_acc), stdin);
        receive_acc[strcspn(receive_acc, "\n")] = '\0';

    }
    while (!check_acc_num(receive_acc));

    if(strcmp(receive_acc,send_acc)==0)
    {
        printf("ERROR!! Reciever and Sender are the same account");
        return ;
    }

    for(i=0;i<num_lines;i++)
    {
        if(strcmp(acc[i].acc_num,send_acc)==0)
            send_count=i;
        if(strcmp(acc[i].acc_num,receive_acc)==0)
            receive_count=i;
    }

    if(send_count==-1 && receive_count==-1)
    {
        printf("ERROR!! Sender's account not found.\n");
        printf("ERROR!! Receiver's account not found.\n");
        return;
    }
    else if(send_count==-1)
    {
        printf("ERROR!! Sender's account not found.");
        return;
    }
    else if(receive_count==-1)
    {
        printf("ERROR!! Receiver's account not found.");
        return;
    }

    if(strcmp(acc[send_count].status,"active")!=0 && strcmp(acc[receive_count].status,"active")!=0)
    {
        printf("Sender's account is INACTIVE.\n");
        printf("Receiver's account is INACTIVE\n");
        return;
    }
    else if(strcmp(acc[send_count].status,"active")!=0)
    {
        printf("Sender's account is INACTIVE.\n");
        return;
    }
    else if(strcmp(acc[receive_count].status,"active")!=0)
    {
        printf("Receiver's account is INACTIVE\n");
        return;
    }

    printf("Enter amount you want to transfer: ");
    do
    {
        fgets(amount,sizeof(amount),stdin);
        amount[strcspn(amount, "\n")] = '\0';
        valid=validatebalance(amount,&amount_number);

        if(valid==0)
            printf("Amount MUST contain only digits!");
        if(valid==-1)
            printf("Amount MUST have only one decimal place!");

    }while(valid!=1);

    if(amount_number<=0)
    {
        printf("Invalid amount to transfer.");
        return;
    }

    if(amount_number > acc[send_count].balance)
    {
        printf("Sender has insufficient funds to transfer.");
        return;
    }

    if(ASK_To_SAVE())
    {
        acc[send_count].balance -= amount_number;
        acc[receive_count].balance += amount_number;

        SAVE(acc);

        printf("\nTransfer successful!\n");
        printf("Sender's new balance is: %.2f\n",acc[send_count].balance);
        printf("Receiver's new balance is: %.2f\n",acc[receive_count].balance);

        char filename[20];

        snprintf(filename,sizeof(filename),"%s.txt",acc[send_count].acc_num);

        FILE *fp=fopen(filename,"a");

        if(fp==NULL)
        {
            printf("Failed to open the file.\n");
            exit(1);
        }

        if(fp)
        {
            fprintf(fp,"Transferred %.2f to account %s\n",amount_number,receive_acc);
            fclose(fp);
        }

        snprintf(filename,sizeof(filename),"%s.txt",acc[receive_count].acc_num);
        fp=fopen(filename,"a");

        if(fp==NULL)
        {
            printf("Failed to open the file.\n");
            exit(1);
        }

        if(fp)
        {
            fprintf(fp,"Received %.2f from account %s\n",amount_number,send_acc);
            fclose(fp);
        }
    }
    else
    {
        printf("Transfer is cancelled!");
    }

}
