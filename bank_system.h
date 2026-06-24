#ifndef BANK_SYSTEM_H_INCLUDED
#define BANK_SYSTEM_H_INCLUDED
#include"structs.h"
void setcolor(int txt,int background);
void clear_screen(void);
void addaccount(accounts **acc);
void Deleteacc(accounts **acc);
void changestatus( accounts acc[]);
void MODIFY(accounts *acc);
void DELETE_INDEX(accounts**acc,int index);
int MONTHS_BETWEEN(date_open accountdate);
void DELETE_BY_DATE(accounts*acc);
 void DELETE_INACTIVE(accounts*acc);
 void DELETEMULTIPLE(accounts*acc);
#endif // BANK_SYSTEM_H_INCLUDED
