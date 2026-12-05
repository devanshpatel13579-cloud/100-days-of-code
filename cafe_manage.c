#include <stdio.h>
#include <string.h>

#define TABLES 10
#define ITEMS 12
#define MAX_BOOKINGS 100

char cafeName[] = "Royal Cafe";
char adminName[] = "Devansh";
char adminPassword[] = "admin123";

char foodName[ITEMS][30] = {
    "Paneer Butter Masala",
    "Veg Biryani",
    "Masala Dosa",
    "Chole Bhature",
    "Dal Makhani", 
    "Veg Manchurian",
    "Hakka Noodles",
    "Veg Fried Rice",
    "Spring Rolls",
    "Chilli Paneer",
    "Hot and Sour Soup",
    "Schezwan Noodles"
};

float foodPrice[ITEMS] = {
    220, 180, 100, 120, 160,
    170, 150, 140, 120, 200, 90, 180
};

struct Booking {
    int bookingID;
    char customerName[50];
    char mobile[15];
    int table;
    int qty[ITEMS];
    float total;
    int active;
};

struct Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;
int tableStatus[TABLES] = {0};

// Display menu
void displayMenu()
{
    int i;

    printf("\n========== INDIAN MENU ==========\n");

    for (i = 0; i < 5; i++)
        printf("%d. %-25s Rs. %.2f\n",
               i + 1, foodName[i], foodPrice[i]);

    printf("\n========== CHINESE MENU ==========\n");

    for (i = 5; i < ITEMS; i++)
        printf("%d. %-25s Rs. %.2f\n",
               i + 1, foodName[i], foodPrice[i]);

    printf("0. Finish ordering\n");
}

// Display available tables
void displayTables()
{
    int i;

    printf("\n========== TABLE STATUS ==========\n");

    for (i = 0; i < TABLES; i++)
    {
        printf("Table %d: %s\n", i + 1,
               tableStatus[i] ? "Occupied" : "Available");
    }
}

// Customer booking
void customerBooking()
{
    int i, choice, quantity, table;
    float subtotal = 0, discount, gst, total;

    if (bookingCount >= MAX_BOOKINGS)
    {
        printf("\nBooking limit reached!\n");
        return;
    }

    displayTables();

    printf("\nEnter your name: ");
    scanf(" %49[^\n]", bookings[bookingCount].customerName);

    printf("Enter mobile number: ");
    scanf("%14s", bookings[bookingCount].mobile);

    printf("Select table number: ");
    scanf("%d", &table);

    if (table < 1 || table > TABLES ||
        tableStatus[table - 1] == 1)
    {
        printf("\nInvalid or occupied table!\n");
        return;
    }

    bookings[bookingCount].table = table;

    for (i = 0; i < ITEMS; i++)
        bookings[bookingCount].qty[i] = 0;

    displayMenu();

    while (1)
    {
        printf("\nEnter food item number (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0)
            break;

        if (choice < 1 || choice > ITEMS)
        {
            printf("Invalid item!\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        if (quantity <= 0)
        {
            printf("Invalid quantity!\n");
            continue;
        }

        bookings[bookingCount].qty[choice - 1] += quantity;

    }

    for (i = 0; i < ITEMS; i++)
    {
        subtotal += bookings[bookingCount].qty[i]
                    * foodPrice[i];
    }

    if (subtotal == 0)
    {
        printf("\nNo food selected. Booking cancelled.\n");
        return;
    }

    discount = (subtotal >= 1000) ? subtotal * 0.10 : 0;

    gst = (subtotal - discount) * 0.05;

    total = subtotal - discount + gst;

    bookings[bookingCount].total = total;
    bookings[bookingCount].bookingID = bookingCount + 1;
    bookings[bookingCount].active = 1;

    tableStatus[table - 1] = 1;

    // Print customer bill
    printf("\n========== ROYAL CAFE BILL ==========\n");

    printf("Booking ID: %d\n",
           bookings[bookingCount].bookingID);

    printf("Customer: %s\n",
           bookings[bookingCount].customerName);

    printf("Mobile: %s\n",
           bookings[bookingCount].mobile);

    printf("Table: %d\n", table);

    printf("\nFood Item                  Qty     Amount\n");

    for (i = 0; i < ITEMS; i++)
    {
        if (bookings[bookingCount].qty[i] > 0)
        {
            printf("%-25s %3d %10.2f\n",
                   foodName[i],
                   bookings[bookingCount].qty[i],
                   bookings[bookingCount].qty[i]
                   * foodPrice[i]);
        }
    }

    printf("-------------------------------------\n");
    printf("Subtotal: Rs. %.2f\n", subtotal);
    printf("Discount: Rs. %.2f\n", discount);
    printf("GST (5%%): Rs. %.2f\n", gst);
    printf("Final Bill: Rs. %.2f\n", total);

    printf("\nBooking successful!\n");

    bookingCount++;
}

// Admin: View all customer bookings
void viewBookings()
{
    int i;

    printf("\n========== CUSTOMER BOOKINGS ==========\n");

    if (bookingCount == 0)
    {
        printf("No bookings available.\n");
        return;
    }

    for (i = 0; i < bookingCount; i++)
    {
        printf("\nBooking ID: %d\n", bookings[i].bookingID);
        printf("Customer: %s\n", bookings[i].customerName);
        printf("Mobile: %s\n", bookings[i].mobile);
        printf("Table: %d\n", bookings[i].table);
        printf("Bill: Rs. %.2f\n", bookings[i].total);
        printf("Status: %s\n",
               bookings[i].active ? "Active" : "Completed");
    }
}

// Admin: Release table
void releaseTable()
{
    int table, i, found = 0;

    displayTables();

    printf("\nEnter table number: ");
    scanf("%d", &table);

    if (table < 1 || table > TABLES)
    {
        printf("Invalid table number!\n");
        return;
    }

    if (tableStatus[table - 1] == 0)
    {
        printf("Table already available.\n");
        return;
    }

    for (i = 0; i < bookingCount; i++)
    {
        if (bookings[i].table == table &&
            bookings[i].active == 1)
        {
            bookings[i].active = 0;
            found = 1;
        }
    }

    tableStatus[table - 1] = 0;

    printf("Table %d released successfully.\n", table);

    if (found)
        printf("Booking marked as completed.\n");
}

// Admin panel
void adminPanel()
{
    char username[30], password[30];
    int choice;

    printf("\nEnter admin username: ");
    scanf("%29s", username);

    printf("Enter admin password: ");
    scanf("%29s", password);

    if (strcmp(username, adminName) != 0 ||
        strcmp(password, adminPassword) != 0)
    {
        printf("Access denied!\n");
        return;
    }

    printf("\nWelcome Admin!\n");

    do
    {
        printf("\n========== ADMIN PANEL ==========\n");
        printf("1. View Food Menu\n");
        printf("2. View Table Status\n");
        printf("3. View All Customer Bookings\n");
        printf("4. Release Table\n");
        printf("5. Logout\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                displayMenu();
                break;

            case 2:
                displayTables();
                break;

            case 3:
                viewBookings();
                break;

            case 4:
                releaseTable();
                break;

            case 5:
                printf("Admin logged out.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);
}

// Main function
int main()
{
    int choice;

    printf("\n====================================\n");
    printf("       WELCOME TO ROYAL CAFE\n");
    printf("====================================\n");

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Customer Food Booking\n");
        printf("2. Admin Login\n");
        printf("3. View Food Menu\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                customerBooking();
                break;

            case 2:
                adminPanel();
                break;

            case 3:
                displayMenu();
                break;

            case 4:
                printf("\nThank you for visiting Royal Cafe!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}