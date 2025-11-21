# include<stdio.h>
# include<stdlib.h>

typedef struct node
{
    int data;
    struct node *next;
}node;

void display(node **head);
void Insert_front(node **head);
void Delete_front(node **head);
void Insert_end(node **head);
void Delete_end(node **head);
void Insert_any(node **head,int pos, int ele);
void Delete_pos(node **head,int pos);
void Delete_one(node **head, int x);
void Delete_all(node **head);
int Return_front(node *head);
int Return_pos(node *head,int ele);
int Insert_after(node ** head, int ele,int pos);
int Insert_before(node ** head, int ele,int pos);
void Delete_after(node ** head,int pos);
void Delete_before(node ** head,int pos);
void Reverse(node **head);

int main()
{
    node *head = NULL;
    int n,f=1,ele,pos;
    int val;
    
    do
    {
        printf("Enter \n1(Insert_front),   2(Insert_end),   3(Insert_any),   4(Delete_front),\n5(Delete_end),   6(Delete_pos),   7(Delete_any),   8(Delete_all),\n9(Return_front),   10(Return_pos),   11(Insert_after),   12(Insert_before),\n13(Delete_after),   14(Delete_before),   15(Reverse),   16(exit):");
        scanf("%d",&n);
    switch(n)
    {
        case 1:
            Insert_front(&head);
            display(&head);
            printf("\n");
            break;
        case 2:
            Insert_end(&head);
            display(&head);
            printf("\n");
            break;

        case 3:
            printf("Enter the element and pos:");
            scanf("%d %d",&ele,&pos);
            Insert_any(&head,pos,ele);
            display(&head);
            printf("\n");
            break;
        case 4:
            Delete_front(&head);
            display(&head);
            printf("\n");
            break;

        case 5:
            Delete_end(&head);
            display(&head);
            printf("\n");
            break;
        case 6:
            printf("Enter the pos of element to be deleted:");
            scanf("%d",&pos);
            Delete_pos(&head,pos);
            display(&head);
            printf("\n");
            break;

        case 7:
            printf("Enter the element to be deleted:");
            scanf("%d",&ele);
            Delete_one(&head,ele);
            display(&head);
            printf("\n");
            break;
        case 8:
            Delete_all(&head);
            display(&head);
            printf("\n");
            break;

        case 9:
            val= Return_front(head);
            if(val ==-1)
                break;
            printf("The element at front is %d\n ",val);
            break;
        case 10:
            printf("Enter the elment to be searched:");
            scanf("%d",&ele);
            pos= Return_pos(head,ele);
            if(pos == -1)
                printf("Value not found");
            else
                printf("Value present at %d th pos\n",pos);
            break;

        case 11:
            printf("Enter the element and pos to be inserted after:");
            scanf("%d %d",&ele, &pos);
            val=Insert_after(&head,ele,pos);
            if(val==-1)
            {
            printf("Pos no found");
                break;
            }
            else if(val==1)
            {
            printf("Error creating new node");
                break;
            }
            display(&head);
            printf("\n");
            break;
        case 12:
            printf("Enter the element and pos to be inserted before:");
            scanf("%d %d",&ele, &pos);
            val=Insert_before(&head,ele,pos);
            if(val==-1)
            {
            printf("Pos no found");
                break;
            }
            else if(val==1)
            {
            printf("Error creating new node");
                break;
            }
            display(&head);
            printf("\n");
            break;

        case 13:
            printf("Enter the  pos to be deleted after:");
            scanf("%d", &pos);
            Delete_after(&head,pos);

            display(&head);
            printf("\n");
            break;
        case 14:
            printf("Enter the  pos to be deleted before:");
            scanf("%d", &pos);
            Delete_before(&head,pos);

            display(&head);
            printf("\n");
            break;

        case 15:
            Reverse(&head);
            display(&head);
            printf("\n");
            break;

            
        case 16:
            printf("Thank you\n");
            f=0;
            break;

        default:
            printf("Wrong entry\n");
            break;
    }
    }while(f!=0);
    return 0;
}

void display(node **head)
{
    if(*head == NULL)
    {
        printf("Nothing present");
        return;
    }
    node *curr = *head;
    while(curr != NULL)
    {
        printf("%5d",curr->data);
        curr =curr->next;
    }
}

void Insert_front(node **head)
{
    int n,i,ele;
    printf("Enter the no. of elements :");
    scanf("%d",&n);
    printf("Enter %d elements:\n",n);
    for(i=0;i<n;i++)
    {
        node *new_node = (node*)malloc(sizeof(node));
        if(new_node == NULL)
        {
            printf("Error!!");
            break;
        }
        else
        {
            scanf("%d",&ele);
            new_node->data = ele;
            new_node->next = NULL;
            
            new_node->next = *head;
            *head = new_node;
        }

    }

}

void Insert_end(node **head)
{
    int n,i;
    printf("enter the element:");
    scanf("%d",&n);
    node *new_node = (node*)malloc(sizeof(node));
    if(new_node==NULL)
    {
        printf("Error!!");
        return ;
    }
    new_node->data = n;
    new_node->next = NULL;
    if(*head == NULL)
    {
        *head = new_node;
    }
    else
    {
        node* curr = *head;
        while(curr->next != NULL)
        {
            curr = curr->next;
        }
        curr->next = new_node;
    }
}

void Insert_any(node **head,int pos, int ele)
{
    int count =1,f=0;
    node* new_node = (node*)malloc(sizeof(node));
    if(new_node==NULL)
    {
        printf("Error!!");
        return;
    }
    new_node->data = ele;
    new_node->next = NULL;

    node* curr= *head;
    if(pos==1)
    {
        new_node->next= *head;
        *head= new_node;
        return;
    }
    else
    {
        while(curr != NULL)
        {
            if(count=pos-1)
            {
                f=1;
                break;
            }
            curr = curr->next;
            count++;
        }
    }

    if(f==0)
        printf("pos not found");
    else{
        new_node->next = curr->next;
        curr->next = new_node;
    }
}

void Delete_front(node** head)
{
    if(*head == NULL)
    {
        printf("Underflow condition!!");
        return;
    }
    node * temp = *head;
    *head = temp->next;
    free(temp);
}

void Delete_end(node **head)
{
    if(*head == NULL)
    {
        printf("Underflow Condition !!");
        return;
    }
    if((*head)->next == NULL)
    {
        *head = NULL;
        return;
    }
    node* curr= *head;
    node *prev;
    while(curr->next!=NULL)
    {
        prev = curr;      
        curr = curr->next;
    }
    prev->next = NULL;
    free(curr);
  
}

void Delete_pos(node **head, int pos)
{
    node *curr= *head;
    node *prev=NULL;
    int count=1,f=0;
    if(pos==1)
    {
        node *temp = *head;
        *head= temp->next;
        free(temp);
        return ;
    }
    while(curr!=NULL&& count<pos)
    {
        count ++;
        prev = curr;
        curr= curr->next;
    }
    
    if(curr!= NULL)
    {
        prev->next = curr->next;
        free(curr);
    }
    else
        printf("Position not found\n");
}

void Delete_one(node** head, int x)
{
    node *curr= *head;
    node *prev;
    if((*head)->data==x)
    {
        node *temp = *head;
        *head = temp->next;
        free(temp);
    }
    else
    {

        while( curr != NULL)
        {
            if(curr->data == x)
            break;
            prev=curr;
            curr = curr->next;
        }
        if(curr==NULL)
            printf("Element not present");
        else
        {
            prev->next = curr->next;
            free(curr);
        }
    }
}

void Delete_all(node** head)
{
    node* curr= *head;
    while(curr->next != NULL)
    {
        node * temp= curr;
        curr = temp->next;
        free(temp);
    }
    *head = NULL;
}

int Return_front(node *head)
{
    if(head ==NULL)
    {
        printf("No value present\n");
        return -1;

    }
    else
    {
        node *curr = head;
        return curr->data;
    }
}

int Return_pos(node *head, int ele)
{
    node *curr= head;
    int count=1;
    while(curr != NULL)
    {
        if(curr->data==ele)
        {
            return count;
            break;
        }
        curr= curr->next;
        count++;
    }
    if(curr== NULL)
        return -1;
}

int Insert_after(node ** head, int ele, int pos)
{
    int count=1;
    node *new_node= (node*)malloc(sizeof(node));
    if(new_node==NULL)
    {
        printf("ERROR !!");
        return 1;
    }
    else{
        new_node->data= ele;
        node *curr=*head;
        while(curr != NULL)
        {
            if(count==pos)
                break;
            count++;
            curr= curr->next;
        }
        if(curr==NULL)
            return -1;
        else{
            new_node->next = curr->next;
            curr->next = new_node;
        }
    }
}

int Insert_before(node ** head, int ele, int pos)
{
    int count=1;
    node *new_node= (node*)malloc(sizeof(node));
    if(new_node==NULL)
    {
        printf("ERROR !!");
        return 1;
    }
    new_node->data= ele;
    if(pos==1)
    {
        new_node->next = *head;
        *head = new_node;
    }
    else{
        node *curr=*head;
        node *prev=NULL;
        while(curr != NULL)
        {
            prev= curr;
            curr= curr->next;
            if(count==pos-1)
                break;
            count++;
        }
        if(curr==NULL)
            return -1;
        else{
            new_node->next = curr;
            prev->next = new_node;

        }
    }
}

void Delete_after(node ** head, int pos)
{
    int count=0;

        node *curr=*head;
        node *prev = NULL;
        while(curr != NULL)
        {
            if(count==pos)
                break;
            prev=curr;
            curr= curr->next;
            count++;
        }
        if(curr==NULL)
        {
            printf("pos not found\n");
            return ;
        }
        else{
            prev->next= curr->next;
            free(curr);
        }
    
}

void Delete_before(node **head, int pos)
{
    node *curr=*head;
    node *prev=NULL;
    int count=1;
    if(pos==1)
        printf("Nothing present before 1st position\n");
    else if(pos==2)
    {
        node *temp= *head;
        *head = temp->next;
        free(temp);
    }
    else
    {
        while(curr!=NULL)
        {
            if(count == pos-1)
                break;
            prev=curr;
            curr=curr->next;
            count++;
        }
        if(curr == NULL)
        {
            printf("Position not found\n");
            return;
        }
        prev->next = curr->next;
        free(curr);

    }
}

void Reverse(node **head)
{
    node *prev= NULL;
    node *curr=*head;
    node *next = NULL;
    while(curr!=NULL)
    {
        next= curr->next;
        curr->next=prev;
        prev = curr;
        curr=next;
    }
    *head= prev;
}
