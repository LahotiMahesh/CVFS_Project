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

/////////////////////////////////////////////////////////////////////////////////
//
// User Defined Micros
//
/////////////////////////////////////////////////////////////////////////////////

#define MAXFILESIZE 100

#define MAXINODE 5

#define READ 1
#define WRITE 2
#define EXECUTE 4

#define REGULARFILE 1
#define SPECIALFILE 2

#define START 0
#define CURRENT 1
#define END 2

/////////////////////////////////////////////////////////////////////////////////
//
//   Structure Name : BootBlock
//   Description    : Holds Information to boot the Operating System
//
/////////////////////////////////////////////////////////////////////////////////

struct BootBlock
{ 
    char Information[100];
};

/////////////////////////////////////////////////////////////////////////////////
//
//   Structure Name : BootBlock
//   Description    : Holds Information to boot the Operating System
//
/////////////////////////////////////////////////////////////////////////////////

struct SuperBlock
{
   int TotalInodes;
   int FreeInodes;
};                 //Global Variable created

/////////////////////////////////////////////////////////////////////////////////
//
//   Structure Name : BootBlock
//   Description    : Holds Information to boot the Operating System
//
/////////////////////////////////////////////////////////////////////////////////

typedef struct Inode
{
    char FileName[50];
    int inodeNumber;
    int FileSize;
    int ActualFileSize;
    int FileType;
    int ReferenceCount;
    int LinkCount;
    int Permission;
    char *Buffer;
    struct Inode *next;
}INODE,*PINODE,**PPINODE;

/////////////////////////////////////////////////////////////////////////////////
//
//   Structure Name : FIleTable
//   Description    : Holds Information about opened file
//
/////////////////////////////////////////////////////////////////////////////////

typedef struct FileTable
{
    int ReadOffset;
    int WriteOffset;
    int Count;
    int Mode;
    PINODE ptrinode;
}FILETABLE,*PFILETABLE;

/////////////////////////////////////////////////////////////////////////////////
//
//   Structure Name : UAREA
//   Description    : Holds Information about the Process
//
/////////////////////////////////////////////////////////////////////////////////

struct UAREA
{
    char ProcessName[50];
    PFILETABLE UFDT[MAXINODE];
};

/////////////////////////////////////////////////////////////////////////////////
//
//   Global Variable used in the Project
//   
/////////////////////////////////////////////////////////////////////////////////

BootBlock bootobj;
SuperBlock superobj;
PINODE head = NULL;
UAREA uareaobj;

/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         InitialiseUAREA
// Description   :         It is used to intialise the content of UFDT
// Author        :         Mahesh Shashikant Lahoti
// Date          :         10/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

void InitialiseUAREA()
{
    strcpy(uareaobj.ProcessName,"Myexe");

    int i = 0;

    while(i < MAXINODE)
    {
        uareaobj.UFDT[i] = NULL;
        i++;
    }
    cout<<"Marvellous CVFS : UAREA Intialise Succussefully\n";

}

/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         InitialiseSuperBlock
// Description   :         It is used to intialise the content of super block
// Author        :         Mahesh Shashikant Lahoti
// Date          :         10/08/2025
//
/////////////////////////////////////////////////////////////////////////////////


void IntialiseSuperblock()  
{
    superobj.TotalInodes = MAXINODE;
    superobj.FreeInodes = MAXINODE;

    cout<<"Marvellous CVFS : Super Block Intialise Succussefully\n";

}

/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         CreateDILB
// Description   :         It is used to create LibkedList of Inodes
// Author        :         Mahesh Shashikant Lahoti
// Date          :         10/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

void CreateDILB()
{
    int i = 1;
    PINODE newn = NULL;
    PINODE temp = head;

    while(i <= MAXINODE)
    {
        newn = new INODE;

        newn -> inodeNumber = i;
        newn -> FileSize = 0;
        newn -> ActualFileSize = 0;
        newn -> LinkCount = 0;
        newn -> Permission = 0;
        newn -> Buffer = NULL;
        newn -> next = NULL;

        if(temp == NULL)
        {
           head = newn;
           temp = head;
        }
        else
        {
           temp -> next = newn;
           temp = temp -> next;
        }

        i++;
    }

    cout<<"Marvellous CVFS : DILB created Succussefully\n";
}


/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         StartAuxilaryDataInitialisation
// Description   :         It is used to intialise AuxilaryData
// Author        :         Mahesh Shashikant Lahoti
// Date          :         10/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

void StartAuxilaryDataInitialisation()
{
    strcpy(bootobj.Information,"Boot Process of Operating System Done"); 

    cout<<bootobj.Information<<"\n";

    IntialiseSuperblock();
    
    CreateDILB();

    InitialiseUAREA();

    cout<<"Marvellous CVFS : Auxilary Data Intialise Succussefully\n";

}

/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         DisplayHelp
// Description   :         It is used to Display the information of Command
// Author        :         Mahesh Shashikant Lahoti
// Date          :         11/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

void DisplayHelp()
{
    printf("--------------------------------------------------------------\n");
    printf("------------- Command Manual of Marvellous CVFS --------------\n");
    printf("--------------------------------------------------------------\n");

    printf("exit : It is used to Terminate the Shell of Marvellous CVFS\n");
    printf("exit : It is used to clear the console of Marvellous CVFS\n");

    printf("--------------------------------------------------------------\n");

}
   //Add more Option here


/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         ManPage
// Description   :         It is used to Display the Manual page of the Command
// Input         :         It Accept the Command Name 
// Output        :         Display the Manual Details of the Command
// Author        :         Mahesh Shashikant Lahoti
// Date          :         11/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

void ManPage(char *name)
{
   if(strcmp(name,"creat") == 0)
   {
      printf("Description : This command is used to create the new regular file on our file system\n ");
      printf("Usage : create File_name Permission\n");
      printf("File_name : The name of file you want to Createn\n");
      printf("Permission : \n1 : for Read,\n2 : for Write, \n3 : for Read + Write\n");
   }  
   else if(strcmp(name,"exit") == 0)
   {
     printf("Description : This command is used to create the new regular file on our file system\n ");
     printf("Usage : Exit\n ");
   }
   //Add more Option here
   else
   {
      printf("NO manual entry for %s\n",name);
   } 
}

/////////////////////////////////////////////////////////////////////////////////
//
// Entry Point Function of Project (main)
//
/////////////////////////////////////////////////////////////////////////////////

int main()
{
    char str[80] = {'\0'};
    int iCount = 0;
    char command[5][80];

    StartAuxilaryDataInitialisation();

    cout<<"--------------------------------------------------------------\n";
    cout<<"---------------Marvellous CVFS Started Succuessfully----------\n";
    cout<<"--------------------------------------------------------------\n";

    while(1)            //shell
    {
        fflush(stdin);

        printf("\nMarvellous CVFS > ");
        fgets(str,sizeof(str),stdin);

        iCount = sscanf(str,"%s %s %s %s",command[0],command[1],command[2],command[3]);
   

        if(iCount == 1)
        {
            //Marvellous CVFS > exit
           if(strcmp(command[0],"exit") == 0)         //stricmp
           {
               printf("Thank you for using marvellous CVFS\n");
               printf("Deaalocating all Resources\n");

               break;
           }
        } //End of if iCount == 1
        else if(strcmp(command[0],"Help") == 0)
        {
            DisplayHelp();
        } //Marvellous CVFS > help
        //Marvellous CVFS > cls
        else if(strcmp(command[0],"cls") == 0)
        {
            system("cls");
        }  //Marvellous CVFS > cls
        else if(iCount == 2)
        {
            //Marvellous CVFS > man creat
           if(strcmp(command[0],"man") == 0)
           {
              ManPage(command[1]);
           } 
        } //End of if iCount == 2
        else if(iCount == 3)
        {

        } //End of if iCount == 3
        else if(iCount == 4)
        {

        } //End of if iCount == 4
        else
        {
            printf("Command not found...\n");
            printf("Please refer Helf option or use man Command\n");
        } //End of Invalid Command Part
    }  //End of while (Custom shell)

    return 0;
}  //End of main