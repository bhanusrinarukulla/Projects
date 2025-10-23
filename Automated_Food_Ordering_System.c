#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5   // maximum number of customers in queue

// Structure to store menu item details
struct MenuItem {
    int id;
    char name[30];
    float price;
};

// Structure to store each order
struct Order {
    int orderId;
    char itemName[30];
    int quantity;
    float total;
};

// Queue to store multiple customer orders
struct Order queue[MAX];
int front = -1, rear = -1;

// Menu data
struct MenuItem menu[] = {
    {1, "Pizza", 120.0},
    {2, "Burger", 80.0},
    {3, "Fries", 50.0},
    {4, "Coke", 40.0},
    {5, "Ice Cream", 60.0}
};

int menuSize = sizeof(menu) / sizeof(menu[0]);

// Function to display menu
void displayMenu() {
    printf("\n--------- MENU ---------\n");
    int i;
    for (i = 0; i < menuSize; i++) {
        printf("%d. %-15s Rs. %.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
    printf("------------------------\n");
}

// Queue functions
int isFull() {
    return (rear == MAX - 1);
}

int isEmpty() {
    return (front == -1 || front > rear);
}

void enqueue(struct Order order) {
    if (isFull()) {
        printf("\n?? Queue is full! Cannot add more orders.\n");
        return;
    }
    if (front == -1) front = 0;
    rear++;
    queue[rear] = order;
    printf("\n? Order added to queue successfully!\n");
}

void dequeue() {
    if (isEmpty()) {
        printf("\n?? No pending orders.\n");
        return;
    }
    printf("\nOrder ID %d served successfully!\n", queue[front].orderId);
    front++;
}

void viewOrders() {
    if (isEmpty()) {
        printf("\nNo pending orders.\n");
        return;
    }
    printf("\n--- Pending Orders ---\n");
    int i;
    for (i = front; i <= rear; i++) {
        printf("Order ID: %d | Item: %s | Qty: %d | Total: Rs. %.2f\n",
               queue[i].orderId, queue[i].itemName, queue[i].quantity, queue[i].total);
    }
}

// Function to place an order
void placeOrder() {
    int choice, qty;
    displayMenu();
    printf("Enter item number to order: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > menuSize) {
        printf("\nInvalid choice!\n");
        return;
    }

    printf("Enter quantity: ");
    scanf("%d", &qty);

    struct Order newOrder;
    newOrder.orderId = rand() % 10000;
    strcpy(newOrder.itemName, menu[choice - 1].name);
    newOrder.quantity = qty;
    newOrder.total = qty * menu[choice - 1].price;

    printf("\n--- BILL ---\n");
    printf("Item: %s\nQuantity: %d\nPrice: Rs. %.2f\nTotal: Rs. %.2f\n",
           newOrder.itemName, qty, menu[choice - 1].price, newOrder.total);

    enqueue(newOrder);
}

int main() {
    int option;

    printf("====== AUTOMATED FOOD ORDERING SYSTEM ======\n");

    while (1) {
        printf("\n1. View Menu");
        printf("\n2. Place Order");
        printf("\n3. View Pending Orders");
        printf("\n4. Serve Next Order");
        printf("\n5. Exit");
        printf("\n\nEnter your choice: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                displayMenu();
                break;
            case 2:
                placeOrder();
                break;
            case 3:
                viewOrders();
                break;
            case 4:
                dequeue();
                break;
            case 5:
                printf("\nThank you! Visit again!\n");
                exit(0);
            default:
                printf("\nInvalid choice. Try again!\n");
        }
    }
    return 0;
}

