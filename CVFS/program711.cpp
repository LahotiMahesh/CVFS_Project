/////////////////////////////////////////////////////////////////////////////////
//
// Header File Inclusion
//
/////////////////////////////////////////////////////////////////////////////////

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>

#include<iostream>
using namespace std;


int main()
{
    char str[80] = {'\0'};
    int iCount = 0;
    char command[4][80];

    cout<<"--------------------------------------------------------------\n";
    cout<<"---------------Marvellous CVFS Started Succuessfully----------\n";
    cout<<"--------------------------------------------------------------\n";

    while(1)            //shell
    {
        printf("\nMarvellous CVFS > ");
        fgets(str,sizeof(str),stdin);

        iCount = sscanf(str,"%s %s %s %s",command[0],command[1],command[2],command[3]);

        printf("Number of token are :%d\n",iCount);

        printf("Token Number 1 :%s\n",command[0]);
        printf("Token Number 2 :%s\n",command[1]);
        printf("Token Number 3 :%s\n",command[2]);
        printf("Token Number 4 :%s\n",command[3]);
     
    }  //End of while (Custom shell)

    return 0;
}  //End of main