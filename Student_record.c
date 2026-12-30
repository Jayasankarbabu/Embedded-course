#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Student
{
    int roll;
    char name[50];
    float percentage;
};

struct Student s[100];

int count = 0;
int roll = 101;

// Function declarations
void add_student();
void display_student();
void modify_student();
void delete_student();
void sort_student();
void reverse_student();
void save_student();
void load_student();

int main()
{
    char choice;

    load_student();

    while(1)
    {
        printf("\n========================================\n");
        printf("       STUDENT RECORD MANAGEMENT\n");
        printf("========================================\n");

        printf("A. Add Student\n");
        printf("D. Delete Student\n");
        printf("M. Modify Student\n");
        printf("S. Display Students\n");
        printf("T. Sort Students\n");
        printf("R. Reverse Students\n");
        printf("V. Save Records\n");
        printf("E. Exit\n");

        printf("========================================\n");

        printf("Enter your choice: ");
        scanf(" %c",&choice);

        switch(toupper(choice))
        {
            case 'A':
                add_student();
                break;

            case 'D':
                delete_student();
                break;

            case 'M':
                modify_student();
                break;

            case 'S':
                display_student();
                break;

            case 'T':
                sort_student();
                break;

            case 'R':
                reverse_student();
                break;

            case 'V':
                save_student();
                break;

            case 'E':
                printf("\n1. Save and Exit\n");
                printf("2. Exit Without Saving\n");
                printf("3. Cancel\n");

                printf("Enter choice: ");
                scanf(" %c",&choice);

                if(choice=='1')
                {
                    save_student();
                    printf("Thank you!\n");
                    return 0;
                }
                else if(choice=='2')
                {
                    printf("Exiting without saving...\n");
                    return 0;
                }
                break;

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}

// Function to add student
void add_student()
{
    char ch;

    do
    {
        if(count>=100)
        {
            printf("Student limit reached!\n");
            return;
        }

        s[count].roll=roll;

        printf("\nRoll Number: %d\n",roll);

        printf("Enter student name: ");
        scanf("%s",s[count].name);
        while(getchar()!='\n');

        printf("Enter percentage: ");
        scanf("%f",&s[count].percentage);

        if(s[count].percentage<0 || s[count].percentage>100)
        {
            printf("Invalid Percentage!\n");
            continue;
        }

        count++;
        roll++;

        printf("Student added successfully!\n");

        printf("Do you want to add more (y/n)? ");
        scanf(" %c",&ch);

    }while(ch=='y' || ch=='Y');
}

// Function to display student records
void display_student()
{
    int i;

    if(count==0)
    {
        printf("\nNo Records Available!\n");
        return;
    }

    printf("\n------------------------------------------------\n");
    printf("Roll No\t\tName\t\tPercentage\n");
    printf("------------------------------------------------\n");

    for(i=0;i<count;i++)
    {
        printf("%d\t\t%s\t\t%.2f%%\n",
        s[i].roll,s[i].name,s[i].percentage);
    }

    printf("------------------------------------------------\n");
    printf("Total Records: %d\n",count);
}

// Function to modify student
void modify_student()
{
    int i,r,found=0;
    char name[50],choice;

    printf("\n1. Search by Roll Number\n");
    printf("2. Search by Name\n");

    printf("Enter choice: ");
    scanf("%d",&r);

    if(r==1)
    {
        printf("Enter roll number: ");
        scanf("%d",&r);

        for(i=0;i<count;i++)
        {
            if(s[i].roll==r)
            {
                found=1;
                break;
            }
        }
    }
    else if(r==2)
    {
        printf("Enter student name: ");
        scanf("%s",name);

        for(i=0;i<count;i++)
        {
            if(strcasecmp(s[i].name,name)==0)
            {
                found=1;
                break;
            }
        }
    }

    if(found==0)
    {
        printf("Student Not Found!\n");
        return;
    }

    printf("\nStudent Details:\n");
    printf("Roll: %d\n",s[i].roll);
    printf("Name: %s\n",s[i].name);
    printf("Percentage: %.2f\n",s[i].percentage);

    printf("\n1. Modify Name\n");
    printf("2. Modify Percentage\n");

    printf("Enter choice: ");
    scanf(" %c",&choice);

    if(choice=='1')
    {
        printf("Enter new name: ");
        scanf("%s",s[i].name);

        printf("Name Modified Successfully!\n");
    }
    else if(choice=='2')
    {
        printf("Enter new percentage: ");
        scanf("%f",&s[i].percentage);

        if(s[i].percentage<0 || s[i].percentage>100)
        {
            printf("Invalid Percentage!\n");
            return;
        }

        printf("Percentage Modified Successfully!\n");
    }
    else
    {
        printf("Invalid Choice!\n");
    }
}

// Function to delete student
void delete_student()
{
    int i,j,r,found=0;
    char name[50],choice;

    printf("\n1. Delete by Roll Number\n");
    printf("2. Delete by Name\n");

    printf("Enter choice: ");
    scanf("%d",&r);

    if(r==1)
    {
        printf("Enter roll number: ");
        scanf("%d",&r);

        for(i=0;i<count;i++)
        {
            if(s[i].roll==r)
            {
                found=1;
                break;
            }
        }
    }
    else if(r==2)
    {
        printf("Enter student name: ");
        scanf("%s",name);

        for(i=0;i<count;i++)
        {
            if(strcasecmp(s[i].name,name)==0)
            {
                found=1;
                break;
            }
        }
    }

    if(found==0)
    {
        printf("Student Not Found!\n");
        return;
    }

    printf("\nRoll: %d\n",s[i].roll);
    printf("Name: %s\n",s[i].name);

    printf("Delete this record? (Y/N): ");
    scanf(" %c",&choice);

    if(choice=='Y' || choice=='y')
    {
        for(j=i;j<count-1;j++)
        {
            s[j]=s[j+1];
        }

        count--;

        printf("Record Deleted Successfully!\n");
    }
    else
    {
        printf("Deletion Cancelled!\n");
    }
}

// Function to sort student records
void sort_student()
{
    int i,j;
    struct Student temp;
    char choice;

    printf("\n1. Sort by Name\n");
    printf("2. Sort by Percentage\n");

    printf("Enter choice: ");
    scanf(" %c",&choice);

    // Create temporary array
    struct Student a[100];

    for(i=0;i<count;i++)
    {
        a[i]=s[i];
    }

    for(i=0;i<count-1;i++)
    {
        for(j=0;j<count-1-i;j++)
        {
            if(choice=='1' &&
            strcasecmp(a[j].name,a[j+1].name)>0)
            {
                temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }

            else if(choice=='2' &&
            a[j].percentage<a[j+1].percentage)
            {
                temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }
        }
    }

    printf("\nSorted Student Records:\n");

    printf("\nRoll\tName\t\tPercentage\n");

    for(i=0;i<count;i++)
    {
        printf("%d\t%s\t\t%.2f%%\n",
        a[i].roll,a[i].name,a[i].percentage);
    }
}

// Function to reverse student records
void reverse_student()
{
    int i;

    printf("\nReverse Student Records:\n");

    for(i=count-1;i>=0;i--)
    {
        printf("%d\t%s\t%.2f%%\n",
        s[i].roll,s[i].name,s[i].percentage);
    }
}

// Function to save records in file
void save_student()
{
    int i;

    FILE *fp;

    fp=fopen("student.txt","w");

    if(fp==NULL)
    {
        printf("File Cannot Be Opened!\n");
        return;
    }

    for(i=0;i<count;i++)
    {
        fprintf(fp,"%d %s %.2f\n",
        s[i].roll,s[i].name,s[i].percentage);
    }

    fclose(fp);

    printf("Records Saved Successfully!\n");
}

// Function to load records from file
void load_student()
{
    FILE *fp;

    fp=fopen("student.txt","r");

    if(fp==NULL)
    {
        printf("New Student Database Created!\n");
        return;
    }

    while(count<100 &&
    fscanf(fp,"%d %s %f",
    &s[count].roll,
    s[count].name,
    &s[count].percentage)==3)
    {
        if(s[count].roll>=roll)
            roll=s[count].roll+1;

        count++;
    }

    fclose(fp);

    printf("Student Records Loaded Successfully!\n");
}
