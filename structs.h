#ifndef STRUCTS_H_INCLUDED
#define STRUCTS_H_INCLUDED
typedef struct  //separate struct of date_opened
{

    int day;
    int year;
    int month;
    char month_name[30];

} date_open;
typedef struct  // struct of accounts.txt
{
    char acc_num[50];
    char name[100];
    char email_add[100];
    double balance;
    char mobile[20];
    date_open d;
    char status[20];
    double withdrawn_today;   // how much withdrawn today
    int last_withdraw_day;    // day number (1–31)
    int last_withdraw_month;
    int last_withdraw_year;
} accounts;


#endif // STRUCTS_H_INCLUDED
