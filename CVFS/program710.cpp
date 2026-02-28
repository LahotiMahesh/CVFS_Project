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

        iCount = sscanf(str,"%s %s %s %s",command[0],command[2],command[3],command[4]);

        printf("Number of token are :%d",iCount);
     
    }  //End of while (Custom shell)

    return 0;
}  //End of main