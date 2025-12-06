#include <stdio.h>
#include <stdlib.h>

#define TOTAL_SEATS 30
#define BUSINESS_SEATS 10   // 1-10
#define ECONOMY_SEATS (TOTAL_SEATS - BUSINESS_SEATS) // 11-30

void initSeats(int seats[], int n) {
    for (int i = 0; i < n; i++)
        seats[i] = 0; // 0 = empty, 1 = booked
}

void displaySeats(int seats[]) {
    printf("\nSeat Map (0 = Empty, 1 = Booked)\n");
    
    printf("\nBusiness Class (Seats 1-%d):\n", BUSINESS_SEATS);
    for (int i = 0; i < BUSINESS_SEATS; i++) {
        printf("Seat %2d: %d\t", i + 1, seats[i]);
        if ((i + 1) % 5 == 0) printf("\n");
    }

    printf("\nEconomy Class (Seats %d-%d):\n", BUSINESS_SEATS + 1, TOTAL_SEATS);
    for (int i = BUSINESS_SEATS; i < TOTAL_SEATS; i++) {
        printf("Seat %2d: %d\t", i + 1, seats[i]);
        if ((i + 1) % 5 == 0) printf("\n");
    }
}

void bookSpecificSeat(int seats[]) {
    int seatNo;
    printf("Enter seat number to book (1-%d): ", TOTAL_SEATS);
    scanf("%d", &seatNo);

    if (seatNo < 1 || seatNo > TOTAL_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    if (seats[seatNo - 1] == 1) {
        printf("Seat %d is already booked.\n", seatNo);
    } else {
        seats[seatNo - 1] = 1;
        printf("Seat %d booked successfully.\n", seatNo);
    }
}

void autoBookClass(int seats[]) {
    int choice;
    printf("Choose class to book:\n");
    printf("1. Business Class (1-%d)\n", BUSINESS_SEATS);
    printf("2. Economy Class (%d-%d)\n", BUSINESS_SEATS + 1, TOTAL_SEATS);
    printf("Enter choice: ");
    scanf("%d", &choice);

    int start, end;
    if (choice == 1) {
        start = 0;
        end = BUSINESS_SEATS;
    } else if (choice == 2) {
        start = BUSINESS_SEATS;
        end = TOTAL_SEATS;
    } else {
        printf("Invalid class choice!\n");
        return;
    }

    for (int i = start; i < end; i++) {
        if (seats[i] == 0) {
            seats[i] = 1;
            printf("Seat %d booked in ", i + 1);
            if (choice == 1) printf("Business Class.\n");
            else printf("Economy Class.\n");
            return;
        }
    }

    printf("No available seats in the selected class.\n");
}

void cancelSeat(int seats[]) {
    int seatNo;
    printf("Enter seat number to cancel (1-%d): ", TOTAL_SEATS);
    scanf("%d", &seatNo);

    if (seatNo < 1 || seatNo > TOTAL_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    if (seats[seatNo - 1] == 0) {
        printf("Seat %d is already empty.\n", seatNo);
    } else {
        seats[seatNo - 1] = 0;
        printf("Seat %d cancelled successfully.\n", seatNo);
    }
}

void summary(int seats[]) {
    int totalBooked = 0, totalEmpty = 0;
    int businessBooked = 0, economyBooked = 0;

    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i] == 1) {
            totalBooked++;
            if (i < BUSINESS_SEATS) businessBooked++;
            else economyBooked++;
        } else {
            totalEmpty++;
        }
    }

    printf("\n--- Flight Summary ---\n");
    printf("Total seats       : %d\n", TOTAL_SEATS);
    printf("Booked seats      : %d\n", totalBooked);
    printf("Empty seats       : %d\n", totalEmpty);
    printf("Business booked   : %d / %d\n", businessBooked, BUSINESS_SEATS);
    printf("Economy booked    : %d / %d\n", economyBooked, ECONOMY_SEATS);
}

int main() {
    int seats[TOTAL_SEATS];
    int choice;

    initSeats(seats, TOTAL_SEATS);

    while (1) {
        printf("\n===== FLIGHT SEAT ALLOCATION SIMULATION =====\n");
        printf("1. Display seat map\n");
        printf("2. Auto-book seat in a class\n");
        printf("3. Book specific seat\n");
        printf("4. Cancel seat\n");
        printf("5. Show summary\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displaySeats(seats);
                break;
            case 2:
                autoBookClass(seats);
                break;
            case 3:
                bookSpecificSeat(seats);
                break;
            case 4:
                cancelSeat(seats);
                break;
            case 5:
                summary(seats);
                break;
            case 0:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
