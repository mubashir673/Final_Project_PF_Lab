#include <stdio.h>
#include <string.h>

#define MAX_BOOKINGS 50
#define NUM_PACKAGES 4

// Structure to store a tour package
struct Package {
    int id;
    char destination[40];
    int days;
    float pricePerPerson;
};

// Structure to store a customer booking
struct Booking {
    int bookingId;
    char touristName[50];
    int packageId;
    int travelers;
    float totalCost;
};

void displayPackages(struct Package pkgs[], int count) {
    printf("\n--- Available Tour Packages ---\n");
    printf("%-5s %-22s %-6s %-12s\n", "ID", "Destination", "Days", "Price/Person");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-22s %-6d $%-11.2f\n",
               pkgs[i].id,
               pkgs[i].destination,
               pkgs[i].days,
               pkgs[i].pricePerPerson);
    }
}

int main() {
    struct Package packages[NUM_PACKAGES] = {
        {1, "Hunza Valley", 5, 350.0},
        {2, "Skardu & Shangrila", 6, 450.0},
        {3, "Swat & Malam Jabba", 4, 250.0},
        {4, "Murree & Patriata", 3, 180.0}
    };

    struct Booking bookings[MAX_BOOKINGS];
    int bookingCount = 0;
    int choice;

    do {
        printf("\n==============================\n");
        printf("  TOURISM MANAGEMENT SYSTEM\n");
        printf("==============================\n");
        printf("1. View Tour Packages\n");
        printf("2. Book a Tour\n");
        printf("3. View All Bookings\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayPackages(packages, NUM_PACKAGES);
                break;

            case 2: {
                if (bookingCount >= MAX_BOOKINGS) {
                    printf("Booking limit reached!\n");
                    break;
                }

                displayPackages(packages, NUM_PACKAGES);

                struct Booking b;
                b.bookingId = bookingCount + 101;

                printf("\nEnter tourist name: ");
                scanf(" %[^\n]", b.touristName); // Reads full name including spaces

                printf("Enter Package ID to book: ");
                scanf("%d", &b.packageId);

                // Find the selected package
                int foundIndex = -1;
                for (int i = 0; i < NUM_PACKAGES; i++) {
                    if (packages[i].id == b.packageId) {
                        foundIndex = i;
                        break;
                    }
                }

                if (foundIndex == -1) {
                    printf("Invalid Package ID!\n");
                    break;
                }

                printf("Enter number of travelers: ");
                scanf("%d", &b.travelers);

                if (b.travelers <= 0) {
                    printf("Number of travelers must be at least 1.\n");
                    break;
                }

                b.totalCost = packages[foundIndex].pricePerPerson * b.travelers;
                bookings[bookingCount] = b;
                bookingCount++;

                printf("\nBooking confirmed! Booking ID: %d | Total Cost: $%.2f\n",
                       b.bookingId, b.totalCost);
                break;
            }

            case 3:
                if (bookingCount == 0) {
                    printf("\nNo bookings made yet.\n");
                } else {
                    printf("\n--- All Bookings ---\n");
                    printf("%-10s %-20s %-10s %-10s %-12s\n",
                           "Book ID", "Tourist Name", "Pkg ID", "Travelers", "Total Cost");
                    printf("--------------------------------------------------------------------\n");
                    for (int i = 0; i < bookingCount; i++) {
                        printf("%-10d %-20s %-10d %-10d $%-11.2f\n",
                               bookings[i].bookingId,
                               bookings[i].touristName,
                               bookings[i].packageId,
                               bookings[i].travelers,
                               bookings[i].totalCost);
                    }
                }
                break;

            case 4:
                printf("\nExiting program. Safe travels!\n");
                break;

            default:
                printf("\nInvalid choice! Please select 1 to 4.\n");
        }
    } while (choice != 4);

    return 0;
}