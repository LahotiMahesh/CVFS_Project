/////////////////////////////////////////////////////////////////////////////////
//
// Header File Inclusion
//
/////////////////////////////////////////////////////////////////////////////////

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<stdbool.h>
#include<iostream>
using namespace std;

/////////////////////////////////////////////////////////////////////////////////
//
// User Defined Micros
//
/////////////////////////////////////////////////////////////////////////////////

//Max File size
#define MAXFILESIZE 100     

// Maximum number of file that we can opened
#define MAXOPENEDFILES 20        

// Maximum number of file that we can create
#define MAXINODE 5               

#define READ 1
#define WRITE 2
#define EXECUTE 4

#define REGULARFILE 1
#define SPECIALFILE 2

#define START 0
#define CURRENT 1
#define END 2

#define EXECUTE_SUCCESS 0

/////////////////////////////////////////////////////////////////////////////////
//
// User Defined Micros for error Handling
//
/////////////////////////////////////////////////////////////////////////////////

#define ERR_INVALID_PARAMETER -1
#define ERR_NO_INODES -2
#define ERR_FILE_ALREADY_EXIST -3
#define ERR_FILE_NOT_EXISTS -4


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
    PFILETABLE UFDT[MAXOPENEDFILES];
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

    while(i < MAXOPENEDFILES)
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
        newn -> FileType = 0;
        newn -> ReferenceCount = 0;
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

    printf("man : it is used to display specific man page of command\n");
    printf("exit : It is used to Terminate the Shell of Marvellous CVFS\n");
    printf("exit : It is used to clear the console of Marvellous CVFS\n");
    printf("creat : It is used to create new file\n");
    printf("unlink : it is used to delete the existing file\n");
    printf("stat : it is used to statical information about file\n");
    printf("ls : it is used to list out all file of directory\n");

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

void ManPage(
               char *name            //Name of file
            )
{
   if(strcmp(name,"creat") == 0)
   {
      printf("Description : This command is used to create the new regular file on our file system\n ");
      printf("Usage : create File_name Permission\n");
      printf("File_name : The name of file you want to Createn\n");
      printf("Permission : \n1 : for Read,\n2 : for Write, \n3 : for Read + Write\n");
   }  
   else if(strcmp(name,"unlink") == 0)
   {
      printf("Description : This command is used to delete the regular file on our file system\n ");
      printf("Usage : unlink File_name \n");
      printf("File_name : The name of file you want to Createn\n");     
   } 
   else if(strcmp(name,"exit") == 0)
   {
     printf("Description : This command is used to create the new regular file on our file system\n ");
     printf("Usage : Exit\n ");
   }
    else if(strcmp(name,"stat") == 0)
   {
      printf("Description : This command is used to display te statistical information about the File\n ");
      printf("Usage : unlink File_name \n");
      printf("File_name : the name of file whose information you want to display\n");  
   } 
    else if(strcmp(name,"ls") == 0)
   {
      printf("Description : This command is used to list all file name with Directory\n ");
      printf("Usage : ls \n"); 
   } 
   //Add more Option here
   else
   {
      printf("NO manual entry for %s\n",name);
   } 
}


/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         IsFileExists
// Description   :         It is used to check whether the give file name is exists or not
// Input         :         It Accept the File name 
// Output        :         It return boolean value(True : if present False : if not present)
// Author        :         Mahesh Shashikant Lahoti
// Date          :         11/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

bool IsFileExists(
                  char *name     //Name of File that we want to Check
                )
{
   PINODE temp = head;
   bool bFlag = false;

   while(temp != NULL)
   {
      if((strcmp(name,temp->FileName) == 0) && (temp -> FileType == REGULARFILE))
      {
        bFlag = true;
        break;
      }

      temp = temp -> next;
   }
   return bFlag;
}

/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         CreateFile
// Description   :         It is used to create a new regular file
// Input         :         It Accept the File name and permission
// Output        :         It return the file descripter
// Author        :         Mahesh Shashikant Lahoti
// Date          :         11/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

int CreateFile(char *name,             //Name of File
               int permission          //Permission of craete file
            )
{

    PINODE temp = head;
    int i = 0;

    printf("Current Inode remaining : %d\n",superobj.FreeInodes);

    //Filters

    //if file name is Missing
    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }
    
    //if Entered Permission is Invalid
    if(permission < 1 || permission > 3)
    {
        return ERR_INVALID_PARAMETER;       
    }

    // Checked Whether Empty iNode is Empty is not
    if(superobj.FreeInodes == 0)
    {
        return ERR_NO_INODES;
    }

    // Checked Whether File is Already exists or not
    if(IsFileExists(name) == true)
    {
       return ERR_FILE_ALREADY_EXIST; 
    }

    //Loop to search free INODE

    while(temp != NULL)
    {
        if(temp -> FileType == 0)
        {
            break;
        }
        temp = temp -> next;
    }

    //Inode not found
    if(temp == NULL)
    {
        printf("Inode not Found");
        return ERR_NO_INODES;
    }

    //Search first none null value from UFDT
    for(i = 0; i < MAXINODE; i++)
    {
        if(uareaobj.UFDT[i] == NULL)
        {
            break;
        }
    }

    if(i == MAXINODE)
    {
        printf("Unable to craete File as Max Opened File Limit Reached");
        return -1;
    }

    //Allocate Memory for File table
    uareaobj.UFDT[i] = (PFILETABLE)malloc(sizeof(FILETABLE));

    //Initial element of FIle Table
    uareaobj.UFDT[i] -> ReadOffset = 0;
    uareaobj.UFDT[i] -> WriteOffset = 0;
    uareaobj.UFDT[i] -> Count = 1;
    uareaobj.UFDT[i] -> Mode = permission;

    // Connect File Table with IIT
    uareaobj.UFDT[i] -> ptrinode = temp;

    strcpy(uareaobj.UFDT[i] -> ptrinode->FileName,name);
    uareaobj.UFDT[i] -> ptrinode->FileSize = MAXFILESIZE;
    uareaobj.UFDT[i] -> ptrinode->ActualFileSize = 0;
    uareaobj.UFDT[i] -> ptrinode->FileType = REGULARFILE;
    uareaobj.UFDT[i] -> ptrinode->ReferenceCount = 1;
    uareaobj.UFDT[i] -> ptrinode->LinkCount = 1;
    uareaobj.UFDT[i] -> ptrinode->Permission = permission;

    //Allocate memory for Buffer

    uareaobj.UFDT[i]->ptrinode->Buffer = (char *)malloc(MAXFILESIZE);
    
    //Decrement the number of free inode by 1
    superobj.FreeInodes --;
    return i ;

}

/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         UnlinkFile
// Description   :         It is used to delete a regular file
// Input         :         It Accept the File name 
// Output        :         It return nothing
// Author        :         Mahesh Shashikant Lahoti
// Date          :         15/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

//Marvellous CVFS > unlink demo.txt
int UnlinkFile(
                char * name         //Name of File
            )
{
    int i = 0;

    if(name == NULL)
    {
       return ERR_INVALID_PARAMETER;
    }

    if(IsFileExists(name) == false)
    {
        return ERR_FILE_NOT_EXISTS;
    }

    for(i = 0 ; i < MAXINODE; i++)
    {
        if(uareaobj.UFDT[i] != NULL)
        {
            if(strcmp(uareaobj.UFDT[i] ->ptrinode ->FileName,name) == 0)
            {
                //Deallocate the memory of Buffer
                free(uareaobj.UFDT[i]->ptrinode->Buffer);

                //Reset all value of INODE

                uareaobj.UFDT[i]->ptrinode -> FileSize = 0;
                uareaobj.UFDT[i]->ptrinode -> ActualFileSize = 0;
                uareaobj.UFDT[i]->ptrinode -> LinkCount = 0;
                uareaobj.UFDT[i]->ptrinode -> Permission = 0;
                uareaobj.UFDT[i]->ptrinode -> FileType = 0;
                uareaobj.UFDT[i]->ptrinode -> ReferenceCount = 0;

                //Deallocate memory of File table
                free(uareaobj.UFDT[i]);

                //set NULL to UFDT member
                uareaobj.UFDT[i] = NULL;

                //Increment the value of free inode Count
                superobj.FreeInodes++;

                break;
            }  //end of if
        }    //end of if
    }  //End of for
       return EXECUTE_SUCCESS;
}

/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         ls_file
// Description   :         It is used to display the information about all file in directory
// Input         :         Nothing 
// Output        :         Nothing
// Author        :         Mahesh Shashikant Lahoti
// Date          :         15/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

//Marvellous CVFS > ls

void ls_file()
{
    PINODE temp = head;

    while(temp != NULL)
    {
        if(temp -> FileType != 0)
        {
            printf("%s\n",temp->FileName);
        }
        temp = temp -> next;
    }
}


/////////////////////////////////////////////////////////////////////////////////
//
// Function Name :         stat_file
// Description   :         It is used to display the information about the given
// Input         :         Nothing 
// Output        :         Nothing
// Author        :         Mahesh Shashikant Lahoti
// Date          :         15/08/2025
//
/////////////////////////////////////////////////////////////////////////////////

//Marvellous CVFS > stat Demo.txt

int stat_file(
                char * name         //Name of File
            )
{
    PINODE temp = head;

    if(name == NULL)
    {
       return ERR_INVALID_PARAMETER;
    }

    if(IsFileExists(name) == false)
    {
        return ERR_FILE_NOT_EXISTS;
    }

    while(temp != NULL)
    {
        if((strcmp(name,temp -> FileName) == 0) && (temp -> FileType != 0))
        {
           printf("---------- Statistical information of File ---------------------\n");
           printf("File name : %s\n",temp -> FileName);
           printf("File size : %d\n",temp -> FileSize);
           printf("Actual File size : %d\n",temp -> ActualFileSize);
           printf("LinkCount : %d\n",temp -> LinkCount);
           printf("File permission : ");

           if(temp -> Permission == READ)
           {
             printf("Read\n");
           }
           else if(temp -> Permission == WRITE)
           {
             printf("Write\n");
           }
           else if(temp -> Permission == READ + WRITE)
           {
              printf("READ + Write\n");
           }
           printf("File Type :");
           if(temp->FileType == REGULARFILE)
           {
              printf("Regular File\n");
           }
           else if(temp->FileType == SPECIALFILE)
           {
              printf("Special File\n");
           }

           printf("----------------------------------------------------------------\n");
        }
        temp = temp -> next;
    }
    
       return EXECUTE_SUCCESS;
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
    int iRet = 0;
    char command[5][80];

    StartAuxilaryDataInitialisation();

    cout<<"--------------------------------------------------------------\n";
    cout<<"---------------Marvellous CVFS Started Succuessfully----------\n";
    cout<<"--------------------------------------------------------------\n";

    while(1)            //shell
    {
        fflush(stdin);

        strcpy(str,"");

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
           else if(strcmp(command[0],"Help") == 0)
           {
               DisplayHelp();
            } //Marvellous CVFS > help
            //Marvellous CVFS > cls
            else if(strcmp(command[0],"cls") == 0)
            {
                system("cls");
            }  //Marvellous CVFS > cls
            //Marvellous CVFS > ls
            else if(strcmp(command[0],"ls") == 0)
            {
                ls_file();
            }  //Marvellous CVFS > ls
            else
            {
                printf("Command not found...\n");
                printf("Please refer Helf option or use man Command\n");
            }
        } //End of if iCount == 1
        else if(iCount == 2)
        {
            //Marvellous CVFS > man creat
           if(strcmp(command[0],"man") == 0)
           {
              ManPage(command[1]);
           } 
           else if(strcmp(command[0],"unlink") == 0)
           {
              iRet = UnlinkFile(command[1]);

              if(iRet == EXECUTE_SUCCESS)
              {
                 printf("Unlink Operation if successfully performed\n");
              }
              else if(iRet == ERR_FILE_NOT_EXISTS)
              {
                printf("Error : Unable to do unlink activity as file is not present");
              }
              else if(iRet == ERR_INVALID_PARAMETER)
              {
                printf("Command not found...\n");
                printf("Please refer Helf option or use man Command\n");
              }
           }
           else if(strcmp(command[0],"stat")== 0)
           {
              iRet = stat_file(command[1]);

             if(iRet == ERR_FILE_NOT_EXISTS)
              {
                printf("Error : Unable to do statistic as file is not present");
              }
              else if(iRet == ERR_INVALID_PARAMETER)
              {
                printf("Command not found...\n");
                printf("Please refer Helf option or use man Command\n");
              }
           }
           else
           {
               printf("Command not found...\n");
               printf("Please refer Helf option or use man Command\n");
           }
        } //End of if iCount == 2
        else if(iCount == 3)
        {
            // Marvellous CVFS > creat Ganesh.txt 3
           if(strcmp(command[0],"creat") == 0)
           {
               iRet = CreateFile(command[1],atoi(command[2]));
                             
               if(iRet == ERR_INVALID_PARAMETER)
               {
                  printf("Error : Invalid Parameter for the Functions\n");
                  printf("Please Check Man page for more Details\n");
               }
               else if(iRet == ERR_NO_INODES)
               {
                  printf("Unable to Create File as there is no Inode\n");
               }
               else if(iRet == ERR_FILE_ALREADY_EXIST)
               {
                   printf("Error : Unable to create file as file is already exists");
               }
               else
               {
                   printf("File is Successfully created with FD :%d",iRet);
               }
           }
           else
           {
               printf("Command not found...\n");
               printf("Please refer Helf option or use man Command\n");
           }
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