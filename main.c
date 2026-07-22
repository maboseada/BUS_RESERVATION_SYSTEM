#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <conio.h>

#define MAX_ATTEMPTS 3
#define BLOCK_DURATION 600 // 10 minutes in seconds

#define MAX_SEATS 30
#define MAX_NAME_LENGTH 50
#define BOOKING_FILE "bookings.txt"
#define ERROR_LOG "error_log.txt"

typedef struct Booking {
    char name[MAX_NAME_LENGTH];
    int seatNo;
    int paymentStatus; // 0 = Not Paid, 1 = Paid
} Booking;

Booking *bookings = NULL; // Dynamic array for bookings
int bookedSeats = 0;

// Function declarations
void buslist();
void bookSeat();
void viewReservations();
void cancelReservation();
void printTicket();
void saveBookingsToFile();
void loadBookingsFromFile();
void logError(const char *message);
int isSeatBooked(int seatNo);
int isValidSeat(int seatNo);
void displayAvailableSeats();
void login();
void makePayment(int seatNo);
int confirmPayment();

void buslist() {
    system("cls");
    printf(" ----------------------------------------------------------------------------------------------------------\n");
    printf("\nbus.No\tName\t\t\tdestination \t\t price \t\tTime\n");
    printf(" ----------------------------------------------------------------------------------------------------------\n");
    printf("\n1001\tDolah Elma7alah      \tElma7alah to ismaila     \tEg.200  \t\t9:00 AM");
    printf("\n1002\tElsayad Elbadawy     \ttanta to ismaila         \tEg.200  \t\t9:00 AM");
    printf("\n1003\tElsha3rah            \tDamietta to ismaila      \tEg.200  \t\t11:00 AM");
    printf("\n1004\tfaqous               \telsharqih to ismaila     \tEg.200  \t\t7:00 AM");
    printf("\n1005\tElbadary             \tAssiut to ismaila        \tEg.200  \t\t5:00 AM");
    printf("\n1006\tEl3arish             \tEl3arish  to ismaila     \tEg.200  \t\t5:00 AM\n");
}

int isSeatBooked(int seatNo) {
    for (int i = 0; i < bookedSeats; ++i) {
        if (bookings[i].seatNo == seatNo) {
            return 1;
        }
    }
    return 0;
}

int isValidSeat(int seatNo) {
    return seatNo > 0 && seatNo <= MAX_SEATS;
}

void displayAvailableSeats() {
    printf("\nAvailable seats:\n");
    for (int i = 1; i <= MAX_SEATS; ++i) {
        if (!isSeatBooked(i)) {
            printf("%d ", i);
        }
    }
    printf("\n");
}

void makePayment(int seatNo) {
    printf("\n------------------------- Payment Process -------------------------\n");
    printf("The cost for seat %d is 200 EGP.\n", seatNo);
    printf("Choose your payment method:\n");
    printf("1. Cash\n");
    printf("2. Credit Card\n");
    printf("3. Mobile Payment\n");
    printf("Enter your choice: ");
    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("You chose Cash. Please pay at the station.\n");
            break;
        case 2:
            printf("You chose Credit Card. Processing payment...\n");
            break;
        case 3:
            printf("You chose Mobile Payment. Processing payment...\n");
            break;
        default:
            printf("Invalid choice. Payment not processed.\n");
            return;
    }

    if (confirmPayment()) {
        for (int i = 0; i < bookedSeats; ++i) {
            if (bookings[i].seatNo == seatNo) {
                bookings[i].paymentStatus = 1; // Mark as paid
                saveBookingsToFile();
                printf("\nPayment successful! Your reservation is confirmed.\n");
                return;
            }
        }
    } else {
        printf("\nPayment failed or canceled.\n");
    }
}

int confirmPayment() {
    char confirmation;
    printf("\nConfirm payment? (Y/N): ");
    scanf(" %c", &confirmation);
    return (confirmation == 'Y' || confirmation == 'y');
}

void bookSeat() {
    printf("------------------------- Bus Reservation System -------------------------\n");
    buslist();

    if (bookedSeats >= MAX_SEATS) {
        printf("\nNo more seats available.\n");
        return;
    }

    Booking newBooking;
    printf("\nEnter bus number: ");
    scanf("%s", newBooking.name);

    int seatNo;
    do {
        displayAvailableSeats();
        printf("\nEnter seat number: ");
        scanf("%d", &seatNo);

        if (!isValidSeat(seatNo)) {
            printf("\nInvalid seat number. Please enter a number between 1 and %d.\n", MAX_SEATS);
        } else if (isSeatBooked(seatNo)) {
            printf("\nThis seat is already booked. Please choose another seat.\n");
        } else {
            newBooking.seatNo = seatNo;
            newBooking.paymentStatus = 0; // Not paid yet
            break;
        }
    } while (1);

    bookings = realloc(bookings, (bookedSeats + 1) * sizeof(Booking));
    if (!bookings) {
        logError("Memory allocation failed during booking.");
        printf("\nAn error occurred. Please try again later.\n");
        return;
    }

    bookings[bookedSeats++] = newBooking;
    saveBookingsToFile();
    printf("\n------------------------- Seat booked successfully -------------------------\n");
    printf("\nPlease proceed to payment to confirm your reservation.\n");
    makePayment(seatNo);
}

void viewReservations() {
    if (bookedSeats == 0) {
        printf("\nNo reservations made yet.\n");
        return;
    }

    printf("\nAll reservations:\n");
    printf("Seat No.\tBus Number\tPayment Status\n");
    for (int i = 0; i < bookedSeats; ++i) {
        printf("%d\t\t%s\t\t%s\n", bookings[i].seatNo, bookings[i].name,
               bookings[i].paymentStatus ? "Paid" : "Not Paid");
    }
}

void cancelReservation() {
    int seatNo;
    printf("\nEnter the seat number to cancel: ");
    scanf("%d", &seatNo);

    int found = 0;
    for (int i = 0; i < bookedSeats; ++i) {
        if (bookings[i].seatNo == seatNo) {
            for (int j = i; j < bookedSeats - 1; ++j) {
                bookings[j] = bookings[j + 1];
            }
            bookedSeats--;
            bookings = realloc(bookings, bookedSeats * sizeof(Booking));
            saveBookingsToFile();
            printf("\nReservation for seat %d has been canceled.\n", seatNo);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nReservation not found for the given seat number.\n");
    }
}

void printTicket() {
    int seatToPrint;
    printf("\nEnter seat number to print the ticket: ");
    scanf("%d", &seatToPrint);

    int found = 0;
    for (int i = 0; i < bookedSeats; ++i) {
        if (bookings[i].seatNo == seatToPrint) {
            printf("\n------------------------- MaDO & Fares Group Travels -------------------------\n");
            printf("Ticket for Seat No. %d\n", bookings[i].seatNo);
            printf("\tBus Number: %s\n", bookings[i].name);
            printf("\tThe cost is: 200 EGP\n");
            printf("\tPayment Status: %s\n", bookings[i].paymentStatus ? "Paid" : "Not Paid");
            printf("\tWe wish you a happy trip!\n");
            printf("-------------------------------------------------------------------------------\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nReservation not found.\n");
    }
}

void saveBookingsToFile() {
    FILE *file = fopen(BOOKING_FILE, "w");
    if (!file) {
        logError("Failed to open bookings file for writing.");
        return;
    }

    for (int i = 0; i < bookedSeats; ++i) {
        fprintf(file, "%d,%s,%d\n", bookings[i].seatNo, bookings[i].name, bookings[i].paymentStatus);
    }
    fclose(file);
}

void loadBookingsFromFile() {
    FILE *file = fopen(BOOKING_FILE, "r");
    if (!file) return;

    Booking temp;
    while (fscanf(file, "%d,%49[^,],%d", &temp.seatNo, temp.name, &temp.paymentStatus) == 3) {
        bookings = realloc(bookings, (bookedSeats + 1) * sizeof(Booking));
        if (!bookings) {
            logError("Memory allocation failed during loading.");
            fclose(file);
            return;
        }
        bookings[bookedSeats++] = temp;
    }
    fclose(file);
}

void logError(const char *message) {
    FILE *file = fopen(ERROR_LOG, "a");
    if (file) {
        fprintf(file, "Error: %s\n", message);
        fclose(file);
    }
}

void login() {
    char username[15];
    char password[10];
    int attempts = 0;
    time_t blockStartTime = 0;

    while (1) {
        // Check if account is locked
        if (blockStartTime != 0 && difftime(time(NULL), blockStartTime) < BLOCK_DURATION) {
            printf("\nAccount is locked. Please try again after 10 minutes.\n");
            getch(); // Wait for user input
            continue;
        }

        system("cls");
        printf("------------------------- Welcome to Our System -------------------------\n");

        // Reset lock if duration has passed
        if (blockStartTime != 0 && difftime(time(NULL), blockStartTime) >= BLOCK_DURATION) {
            attempts = 0;
            blockStartTime = 0;
        }

        printf("\nEnter Username: ");
        scanf("%s", username);
        printf("\nEnter Password: ");
        scanf("%s", password);

        // Verify credentials
        if (strcmp(username, "admin") == 0 && strcmp(password, "0000") == 0) {
            printf("\n\nWelcome to the system!\n");
            printf("\nPress any key to continue...");
            getch();
            break;
        } else {
            attempts++;
            printf("\nIncorrect username or password. Attempt %d of %d.\n", attempts, MAX_ATTEMPTS);

            if (attempts >= MAX_ATTEMPTS) {
                printf("\nAccount is locked for 10 minutes due to too many failed attempts.\n");
                blockStartTime = time(NULL); // Record lock start time
            }
            getch(); // Wait for user input
        }
    }
}

int main() {
    loadBookingsFromFile();
    login();

    int choice;
    do {
        system("cls");
        printf("\n\n================================ Bus Booking System ================================\n");
        printf("1. View Bus List\n");
        printf("2. Book a Seat\n");
        printf("3. View Reservations\n");
        printf("4. Cancel a Reservation\n");
        printf("5. Print a Ticket\n");
        printf("6. Exit\n");
        printf("=====================================================================================\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: buslist(); break;
            case 2: bookSeat(); break;
            case 3: viewReservations(); break;
            case 4: cancelReservation(); break;
            case 5: printTicket(); break;
            case 6: printf("\nExiting...\n"); break;
            default: printf("\nInvalid choice. Please try again.\n");
        }
        getch();
    } while (choice != 6);

    saveBookingsToFile();
    free(bookings); // Free allocated memory
    printf("\nThank you for using our system. Have a great day!\n");
    return 0;
}
