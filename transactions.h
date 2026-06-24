#ifndef TRANSACTIONS_H_INCLUDED
#define TRANSACTIONS_H_INCLUDED
#include "structs.h"

int Dailylimit(double amount,int index,accounts *acc);
void Withdraw(accounts*acc);
void DEPOSIT(accounts*acc);
void TRANSFER(accounts*acc);
date_open currentdate() ;


#endif // TRANSACTIONS_H_INCLUDED
