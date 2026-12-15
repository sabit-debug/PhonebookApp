#include <stdio.h>
#include <string.h>
#define MAX 100
struct Contact {
    char name[30];
    char phone[15];
};
struct Contact list[MAX];
int count = 0;
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin)==NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf,"\n")] ='\0';
}
void addContact() {
   
    char name[30],phone[15];
    if (count >= MAX) {
        printf("Phonebook is full!\n");
        return;
    }
    printf("Enter name: ");
    readLine(name,sizeof(name));
    printf("Enter phone: ");
    readLine(phone,sizeof(phone));
    if (name[0]=='\0' || phone[0]=='\0') {
        printf("Name or phone cannot be empty!\n");
        return;
    }
    for (int i = 0;i < count;i++) {
        if (strcmp(list[i].phone,phone) == 0) {
            printf("This phone number already exists!\n");
            return;
        }
    }
    strcpy(list[count].name,name);
    strcpy(list[count].phone,phone);
    count++;
    printf("Contact added successfully!\n");
}
void showContacts() {
   
    if (count==0) {
        printf("Phonebook is empty!\n");
        return;
    }
    printf("\nContacts:\n");
    for (int i = 0;i<count; i++) {
        printf("%d.Name: %s,Phone: %s\n",i + 1, list[i].name,list[i].phone);
    }
}
// Bubble sort (A-Z) by name
void sortContacts() {
    struct Contact temp;
    for (int i=0; i<count- 1;i++) {
        for (int j = 0; j<count-i-1; j++) {
            if (strcmp(list[j].name,list[j+1].name) > 0) {
                temp = list[j];
                list[j]=list[j+1];
                list[j+1]=temp;
            }
        }
    }
}
void searchContact() {
    char key[30];
    int low,high, mid, cmp;
    int linearcount=0,binarycount=0,binarypos=-1;
    if (count==0) {
        printf("Phonebook is empty!\n");
        return;
    }
    printf("Enter name to search: ");
    readLine(key,sizeof(key));
    // Linear Search
    for (int i = 0;i<count;i++) {
        linearcount++;
        if (strcmp(list[i].name,key) == 0)
            break;
    }
    // Binary Search
    sortContacts();   
    low =0;
    high =count-1;
    while (low<=high) {
        mid = (low + high) / 2;
        binarycount++;
        cmp = strcmp(list[mid].name,key);
        if (cmp==0) {
            binarypos=mid;
            break;
        }
        if (cmp<0)
            low=mid+1;
        else
            high=mid-1;
    }
    if (binarypos==-1) {
        printf("Contact not found!\n");
    } else {
        printf("\nContact found:\n");
        printf("Name: %s\nPhone: %s\n", list[binarypos].name, list[binarypos].phone);
    }
    printf("\nSearch Comparison:\n");
    printf("Linear Search: %d comparisons\n", linearcount);
    printf("Binary Search: %d comparisons\n", binarycount);
}
void deleteContact() {
    char phone[15];
    int pos =-1;
    if (count==0) {
        printf("Phonebook is empty!\n");
        return;
    }
    printf("Enter phone number to delete: ");
    readLine(phone,sizeof(phone));
    for(int i=0;i<count && pos==-1;i++)
        if (strcmp(list[i].phone, phone) == 0)
            pos = i;
    if(pos == -1) {
        printf("Contact not found!\n");
        return;
    }
    for(int i = pos;i<count-1;i++)
        list[i]=list[i+1];
    count--;
    printf("Contact deleted successfully!\n");
}
int main(){
    int choice;
    char line[20];
    while(1){
        printf("\n --||Phonebook App||-- \n");
        printf("1.Add Contact\n");
        printf("2.Show Contacts\n");
        printf("3.Sort Contacts\n");
        printf("4.Search Contact\n");
        printf("5.Delete Contact\n");
        printf("6.Exit\n");
        printf("Enter your choice: ");
        readLine(line,sizeof(line));    
        if(sscanf(line,"%d",&choice)!=1){
            printf("Invalid input! Please enter a number between 1 and 6.\n");
            continue;
        }
        switch(choice){
            case 1:
            addContact();
            break;
            case 2:
            showContacts();
            break;
            case 3:
            if(count==0){
                printf("Phonebook is empty!\n");
            } else {
                sortContacts();
                printf("Contacts sorted successfully!\n");
            }
            break;
            case 4:
            searchContact();
            break;
            case 5:
            deleteContact();
            break;
            case 6:
            printf("Exiting the program.Thank You\n");
            default:
            printf("Invalid choice! Please enter a number between 1 and 6.\n");
        }
     }
}