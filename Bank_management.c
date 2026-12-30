#include <stdio.h>
#include <string.h>

#define MAX 100
#define MAX_TRANS 100

struct Transaction
{
    int id;
    char type[20];
    double amount;
    double balance;
};

struct Account
{
    long long acc_no;
    int pin;

    char name[50];
    char address[100];
    char phone[15];
    char email[50];
    char dob[15];
    char opening_date[15];
    char type[20];

    double balance;

    struct Transaction t[MAX_TRANS];
    int trans_count;
};

struct Account a[MAX];

int count = 0;
long long next_acc = 1000000000000001LL;
int trans_id = 1;

// Function declarations

void create_account();
void update_account();
void delete_account();
void view_account();
void deposit_money();
void withdraw_money();
void view_all_accounts();
void transaction_history();
void save_data();
void load_data();

int search_account(long long acc);
int authenticate(int index);


// MAIN FUNCTION

int main()
{
    int choice;

    load_data();

    while(1)
    {
        printf("\n========================================\n");
        printf("       BANKING MANAGEMENT SYSTEM\n");
        printf("========================================\n");

        printf("1. Create New Account\n");
        printf("2. Update Account Details\n");
        printf("3. Delete Account\n");
        printf("4. View Account Details\n");
        printf("5. Deposit Money\n");
        printf("6. Withdraw Money\n");
        printf("7. View All Account Details\n");
        printf("8. Transaction History\n");
        printf("9. Save Account Details\n");
        printf("0. Exit\n");

        printf("========================================\n");

        printf("Enter your choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                create_account();
                break;

            case 2:
                update_account();
                break;

            case 3:
                delete_account();
                break;

            case 4:
                view_account();
                break;

            case 5:
                deposit_money();
                break;

            case 6:
                withdraw_money();
                break;

            case 7:
                view_all_accounts();
                break;

            case 8:
                transaction_history();
                break;

            case 9:
                save_data();
                break;

            case 0:
                save_data();
                printf("\nThank you for using our banking system!\n");
                return 0;

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}


// SEARCH ACCOUNT

int search_account(long long acc)
{
    int i;

    for(i=0;i<count;i++)
    {
        if(a[i].acc_no==acc)
            return i;
    }

    return -1;
}


// ACCOUNT AUTHENTICATION

int authenticate(int index)
{
    int pin;

    printf("Enter your PIN: ");
    scanf("%d",&pin);

    if(a[index].pin==pin)
        return 1;

    printf("Incorrect PIN!\n");

    return 0;
}


// CREATE NEW ACCOUNT

void create_account()
{
    int choice;

    if(count>=MAX)
    {
        printf("Account limit reached!\n");
        return;
    }

    a[count].acc_no=next_acc;

    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]",a[count].name);

    printf("Enter Address: ");
    scanf(" %[^\n]",a[count].address);

    printf("Enter Phone Number: ");
    scanf("%s",a[count].phone);

    printf("Enter Email: ");
    scanf("%s",a[count].email);

    printf("Enter Date of Birth (DD/MM/YYYY): ");
    scanf("%s",a[count].dob);

    printf("\nSelect Account Type\n");
    printf("1. Savings Account\n");
    printf("2. Current Account\n");

    printf("Enter choice: ");
    scanf("%d",&choice);

    if(choice==1)
        strcpy(a[count].type,"Savings");
    else if(choice==2)
        strcpy(a[count].type,"Current");
    else
    {
        printf("Invalid Account Type!\n");
        return;
    }

    printf("Enter Account Opening Date (DD/MM/YYYY): ");
    scanf("%s",a[count].opening_date);

    printf("Create a four-digit PIN: ");
    scanf("%d",&a[count].pin);

    if(a[count].pin<1000 || a[count].pin>9999)
    {
        printf("Invalid PIN! Enter four digits.\n");
        return;
    }

    printf("Enter Initial Deposit (Minimum 2000): ");
    scanf("%lf",&a[count].balance);

    if(a[count].balance<2000)
    {
        printf("Minimum balance should be 2000!\n");
        return;
    }

    a[count].trans_count=0;

    // Initial deposit transaction

    a[count].t[0].id=trans_id++;
    strcpy(a[count].t[0].type,"Deposit");

    a[count].t[0].amount=a[count].balance;
    a[count].t[0].balance=a[count].balance;

    a[count].trans_count++;

    printf("\nAccount Created Successfully!\n");

    printf("Account Number: %lld\n",a[count].acc_no);

    printf("Your PIN: %d\n",a[count].pin);

    count++;
    next_acc++;
}


// UPDATE ACCOUNT DETAILS

void update_account()
{
    long long acc;
    int index,choice;

    printf("\nEnter Account Number: ");
    scanf("%lld",&acc);

    index=search_account(acc);

    if(index==-1)
    {
        printf("Account Not Found!\n");
        return;
    }

    if(authenticate(index)==0)
        return;

    while(1)
    {
        printf("\n===== UPDATE ACCOUNT =====\n");

        printf("1. Update Name\n");
        printf("2. Update Address\n");
        printf("3. Update Phone Number\n");
        printf("4. Update Email\n");
        printf("5. Update Date of Birth\n");
        printf("6. Update Account Type\n");
        printf("0. Back to Main Menu\n");

        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("Enter New Name: ");
                scanf(" %[^\n]",a[index].name);
                printf("Name Updated!\n");
                break;

            case 2:
                printf("Enter New Address: ");
                scanf(" %[^\n]",a[index].address);
                printf("Address Updated!\n");
                break;

            case 3:
                printf("Enter New Phone: ");
                scanf("%s",a[index].phone);
                printf("Phone Updated!\n");
                break;

            case 4:
                printf("Enter New Email: ");
                scanf("%s",a[index].email);
                printf("Email Updated!\n");
                break;

            case 5:
                printf("Enter New DOB: ");
                scanf("%s",a[index].dob);
                printf("DOB Updated!\n");
                break;

            case 6:
                printf("1. Savings Account\n");
                printf("2. Current Account\n");

                printf("Enter choice: ");
                scanf("%d",&choice);

                if(choice==1)
                {
                    strcpy(a[index].type,"Savings");
                    printf("Account Type Updated!\n");
                }
                else if(choice==2)
                {
                    strcpy(a[index].type,"Current");
                    printf("Account Type Updated!\n");
                }
                else
                    printf("Invalid Choice!\n");

                break;

            case 0:
                return;

            default:
                printf("Invalid Choice!\n");
        }
    }
}


// DELETE ACCOUNT

void delete_account()
{
    long long acc;
    int index,i;
    char choice;

    printf("\nEnter Account Number: ");
    scanf("%lld",&acc);

    index=search_account(acc);

    if(index==-1)
    {
        printf("Account Not Found!\n");
        return;
    }

    if(authenticate(index)==0)
        return;

    printf("\nCustomer Name: %s\n",a[index].name);
    printf("Account Number: %lld\n",a[index].acc_no);
    printf("Balance: %.2f\n",a[index].balance);

    printf("\nDelete this account? (Y/N): ");
    scanf(" %c",&choice);

    if(choice=='Y' || choice=='y')
    {
        // Move every later account one place back
        for(i=index;i<count-1;i++)
        {
            a[i]=a[i+1];
        }

        count--;

        printf("Account Deleted Successfully!\n");
    }
    else
    {
        printf("Deletion Cancelled!\n");
    }
}


// VIEW ACCOUNT DETAILS

void view_account()
{
    long long acc;
    int index;

    printf("\nEnter Account Number: ");
    scanf("%lld",&acc);

    index=search_account(acc);

    if(index==-1)
    {
        printf("Account Not Found!\n");
        return;
    }

    if(authenticate(index)==0)
        return;

    printf("\n========== ACCOUNT DETAILS ==========\n");

    printf("Account Number : %016lld\n",a[index].acc_no);
    printf("Customer Name  : %s\n",a[index].name);
    printf("Address        : %s\n",a[index].address);
    printf("Phone          : %s\n",a[index].phone);
    printf("Email          : %s\n",a[index].email);
    printf("DOB            : %s\n",a[index].dob);
    printf("Account Type   : %s\n",a[index].type);
    printf("Balance        : %.2f\n",a[index].balance);
    printf("Opening Date   : %s\n",a[index].opening_date);
    printf("PIN            : ****\n");

    printf("=====================================\n");
}


// ADD TRANSACTION

void add_transaction(int index,char type[],double amount)
{
    int n;

    if(a[index].trans_count>=MAX_TRANS)
    {
        printf("Transaction History Full!\n");
        return;
    }

    n=a[index].trans_count;

    a[index].t[n].id=trans_id++;

    strcpy(a[index].t[n].type,type);

    a[index].t[n].amount=amount;

    a[index].t[n].balance=a[index].balance;

    a[index].trans_count++;
}


// DEPOSIT MONEY

void deposit_money()
{
    long long acc;
    int index;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%lld",&acc);

    index=search_account(acc);

    if(index==-1)
    {
        printf("Account Not Found!\n");
        return;
    }

    if(authenticate(index)==0)
        return;

    printf("Enter Deposit Amount: ");
    scanf("%lf",&amount);

    if(amount<=0)
    {
        printf("Invalid Amount!\n");
        return;
    }

    if(a[index].trans_count>=MAX_TRANS)
    {
        printf("Transaction History Full!\n");
        return;
    }

    a[index].balance=a[index].balance+amount;

    add_transaction(index,"Deposit",amount);

    printf("\nMoney Deposited Successfully!\n");

    printf("Updated Balance: %.2f\n",a[index].balance);
}


// WITHDRAW MONEY

void withdraw_money()
{
    long long acc;
    int index;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%lld",&acc);

    index=search_account(acc);

    if(index==-1)
    {
        printf("Account Not Found!\n");
        return;
    }

    if(authenticate(index)==0)
        return;

    printf("Enter Withdrawal Amount: ");
    scanf("%lf",&amount);

    if(amount<=0)
    {
        printf("Invalid Amount!\n");
        return;
    }

    if(amount>a[index].balance)
    {
        printf("Insufficient Balance!\n");
        return;
    }

    if(a[index].trans_count>=MAX_TRANS)
    {
        printf("Transaction History Full!\n");
        return;
    }

    a[index].balance=a[index].balance-amount;

    add_transaction(index,"Withdrawal",amount);

    printf("\nWithdrawal Successful!\n");

    printf("Remaining Balance: %.2f\n",a[index].balance);
}


// VIEW ALL ACCOUNTS

void view_all_accounts()
{
    int i;

    if(count==0)
    {
        printf("No Accounts Available!\n");
        return;
    }

    printf("\n============================================================\n");

    printf("Account Number\t\tName\t\tType\t\tBalance\n");

    printf("============================================================\n");

    for(i=0;i<count;i++)
    {
        printf("%016lld\t%-15s\t%-10s\t%.2f\n",
        a[i].acc_no,
        a[i].name,
        a[i].type,
        a[i].balance);
    }

    printf("============================================================\n");

    printf("Total Accounts: %d\n",count);
}


// TRANSACTION HISTORY

void transaction_history()
{
    long long acc;
    int index,i;

    printf("\nEnter Account Number: ");
    scanf("%lld",&acc);

    index=search_account(acc);

    if(index==-1)
    {
        printf("Account Not Found!\n");
        return;
    }

    if(authenticate(index)==0)
        return;

    printf("\n========== TRANSACTION HISTORY ==========\n");

    printf("ID\tType\t\tAmount\t\tBalance\n");

    for(i=0;i<a[index].trans_count;i++)
    {
        printf("%d\t%-12s\t%.2f\t\t%.2f\n",
        a[index].t[i].id,
        a[index].t[i].type,
        a[index].t[i].amount,
        a[index].t[i].balance);
    }

    printf("=========================================\n");
}


// SAVE DATA

void save_data()
{
    FILE *fp;

    fp=fopen("customersDetails.dat","wb");

    if(fp==NULL)
    {
        printf("File Cannot Be Opened!\n");
        return;
    }

    fwrite(&count,sizeof(int),1,fp);

    fwrite(&next_acc,sizeof(long long),1,fp);

    fwrite(&trans_id,sizeof(int),1,fp);

    fwrite(a,sizeof(struct Account),count,fp);

    fclose(fp);

    printf("Account Details Saved Successfully!\n");
}


// LOAD DATA

void load_data()
{
    FILE *fp;

    fp=fopen("customersDetails.dat","rb");

    if(fp==NULL)
    {
        printf("New Banking Database Created!\n");
        return;
    }

    fread(&count,sizeof(int),1,fp);

    fread(&next_acc,sizeof(long long),1,fp);

    fread(&trans_id,sizeof(int),1,fp);

    if(count<0 || count>MAX)
    {
        count=0;
        next_acc=1000000000000001LL;
        trans_id=1;
        fclose(fp);
        printf("Invalid Database!\n");
        return;
    }

    fread(a,sizeof(struct Account),count,fp);

    fclose(fp);

    printf("Banking Data Loaded Successfully!\n");
}
