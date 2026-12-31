
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

// Room class
class Room {
public:
    int number;
    string type;
    double pricePerNight;
    bool booked;

    Room(int n, string t, double p) {
        number = n;
        type = t;
        pricePerNight = p;
        booked = false;
    }
};

// Booking class
class Booking {
public:
    string guestName;
    string phone;
    int roomNumber;
    string checkInDate;
    int nights;

    Booking(string name, string ph, int room,
            string date, int n) {
        guestName = name;
        phone = ph;
        roomNumber = room;
        checkInDate = date;
        nights = n;
    }
};

vector<Room> rooms;
vector<Booking> bookings;

// Find a room using its number
int findRoom(int number) {
    for (int i = 0; i < (int)rooms.size(); i++) {
        if (rooms[i].number == number) {
            return i;
        }
    }
    return -1;
}

// Save rooms and bookings to files
void saveData() {
    ofstream roomFile("rooms.txt");
    ofstream bookingFile("bookings.txt");

    if (!roomFile || !bookingFile) {
        cout << "Error: Unable to save data!\n";
        return;
    }

    for (const Room& r : rooms) {
        roomFile << r.number << " "
                 << quoted(r.type) << " "
                 << r.pricePerNight << " "
                 << r.booked << "\n";
    }

    for (const Booking& b : bookings) {
        bookingFile << quoted(b.guestName) << " "
                    << quoted(b.phone) << " "
                    << b.roomNumber << " "
                    << quoted(b.checkInDate) << " "
                    << b.nights << "\n";
    }

    roomFile.close();
    bookingFile.close();
}

// Load data when program starts
void loadData() {
    ifstream roomFile("rooms.txt");

    if (roomFile) {
        int number;
        string type;
        double price;
        bool booked;

        while (roomFile >> number >> quoted(type)
                        >> price >> booked) {
            rooms.emplace_back(number, type, price);
            rooms.back().booked = booked;
        }

        roomFile.close();
    }

    // Create default rooms if no room data exists
    if (rooms.empty()) {
        rooms.emplace_back(101, "Standard", 1000);
        rooms.emplace_back(102, "Standard", 1000);
        rooms.emplace_back(103, "Standard", 1000);
        rooms.emplace_back(104, "Deluxe", 1800);
        rooms.emplace_back(105, "Deluxe", 1800);
        rooms.emplace_back(106, "Deluxe", 1800);
        rooms.emplace_back(107, "Suite", 3000);
        rooms.emplace_back(108, "Suite", 3000);
        rooms.emplace_back(109, "Suite", 3000);
        rooms.emplace_back(110, "Suite", 3000);
    }

    ifstream bookingFile("bookings.txt");

    if (bookingFile) {
        string name, phone, date;
        int roomNumber, nights;

        while (bookingFile >> quoted(name)
                           >> quoted(phone)
                           >> roomNumber
                           >> quoted(date)
                           >> nights) {
            if (findRoom(roomNumber) != -1 && nights > 0) {
                bookings.emplace_back(
                    name, phone, roomNumber, date, nights
                );
            }
        }

        bookingFile.close();
    }

    // Synchronize room availability with active bookings
    for (Room& r : rooms) {
        r.booked = false;

        for (const Booking& b : bookings) {
            if (b.roomNumber == r.number) {
                r.booked = true;
                break;
            }
        }
    }

    saveData();
}

// Safely read an integer
int readInteger(string message) {
    string input;
    int value;

    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);
        char extra;

        if (ss >> value && !(ss >> extra)) {
            return value;
        }

        cout << "Invalid input! Please enter a number.\n";
    }
}

// Display free rooms
void showFreeRooms() {
    cout << "\n========== AVAILABLE ROOMS ==========\n";

    bool found = false;

    cout << left
         << setw(12) << "Room No."
         << setw(15) << "Type"
         << "Price/Night\n";

    cout << "--------------------------------------\n";

    for (const Room& r : rooms) {
        if (!r.booked) {
            cout << left
                 << setw(12) << r.number
                 << setw(15) << r.type
                 << "Rs. " << fixed << setprecision(2)
                 << r.pricePerNight << "\n";

            found = true;
        }
    }

    if (!found) {
        cout << "No rooms are currently available.\n";
    }
}

// Book a room
void bookRoom() {
    showFreeRooms();

    int roomNumber = readInteger("\nEnter room number: ");

    int index = findRoom(roomNumber);

    if (index == -1) {
        cout << "Invalid room number!\n";
        return;
    }

    if (rooms[index].booked) {
        cout << "Sorry! This room is already booked.\n";
        return;
    }

    string name, phone, date;

    cout << "Enter guest name: ";
    getline(cin, name);

    cout << "Enter phone number: ";
    getline(cin, phone);

    cout << "Enter check-in date (DD-MM-YYYY): ";
    getline(cin, date);

    if (name.empty() || phone.empty() || date.empty()) {
        cout << "Guest details cannot be empty!\n";
        return;
    }

    int nights = readInteger("Enter number of nights: ");

    if (nights <= 0) {
        cout << "Number of nights must be greater than zero!\n";
        return;
    }

    bookings.emplace_back(
        name, phone, roomNumber, date, nights
    );

    rooms[index].booked = true;

    saveData();

    cout << "\nRoom booked successfully!\n";
    cout << "Guest Name: " << name << "\n";
    cout << "Room Number: " << roomNumber << "\n";
    cout << "Room Type: " << rooms[index].type << "\n";
}

// List current bookings
void listBookings() {
    cout << "\n========== CURRENT BOOKINGS ==========\n";

    if (bookings.empty()) {
        cout << "No current bookings.\n";
        return;
    }

    for (const Booking& b : bookings) {
        int index = findRoom(b.roomNumber);

        cout << "\nGuest Name : " << b.guestName;
        cout << "\nPhone      : " << b.phone;
        cout << "\nRoom Number: " << b.roomNumber;
        cout << "\nCheck-in   : " << b.checkInDate;
        cout << "\nNights     : " << b.nights;

        if (index != -1) {
            cout << "\nRoom Type  : " << rooms[index].type;
        }

        cout << "\n--------------------------------------\n";
    }
}

// Check out and print bill
void checkOut() {
    if (bookings.empty()) {
        cout << "\nNo bookings available for checkout.\n";
        return;
    }

    listBookings();

    int roomNumber = readInteger(
        "\nEnter room number for checkout: "
    );

    int bookingIndex = -1;

    for (int i = 0; i < (int)bookings.size(); i++) {
        if (bookings[i].roomNumber == roomNumber) {
            bookingIndex = i;
            break;
        }
    }

    if (bookingIndex == -1) {
        cout << "No active booking found for this room!\n";
        return;
    }

    Booking b = bookings[bookingIndex];

    int roomIndex = findRoom(roomNumber);

    if (roomIndex == -1) {
        cout << "Room information not found!\n";
        return;
    }

    double rate = rooms[roomIndex].pricePerNight;
    double total = b.nights * rate;

    cout << "\n========== HOTEL BILL ==========\n";
    cout << "Guest Name    : " << b.guestName << "\n";
    cout << "Phone Number  : " << b.phone << "\n";
    cout << "Room Number   : " << b.roomNumber << "\n";
    cout << "Room Type     : " << rooms[roomIndex].type << "\n";
    cout << "Check-in Date : " << b.checkInDate << "\n";
    cout << "Total Nights  : " << b.nights << "\n";
    cout << "Price/Night   : Rs. " << rate << "\n";
    cout << "--------------------------------\n";
    cout << "TOTAL BILL    : Rs. "
         << fixed << setprecision(2) << total << "\n";
    cout << "================================\n";

    // Release the room
    rooms[roomIndex].booked = false;

    // Remove completed booking
    bookings.erase(bookings.begin() + bookingIndex);

    saveData();

    cout << "Checkout completed successfully!\n";
    cout << "Room " << roomNumber << " is now available.\n";
}

// Main function
int main() {
    loadData();

    int choice;

    cout << "====================================\n";
    cout << "       HOTEL MANAGEMENT SYSTEM      \n";
    cout << "====================================\n";

    while (true) {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Show Available Rooms\n";
        cout << "2. Book a Room\n";
        cout << "3. Check Out and Print Bill\n";
        cout << "4. List Current Bookings\n";
        cout << "5. Exit\n";

        choice = readInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                showFreeRooms();
                break;

            case 2:
                bookRoom();
                break;

            case 3:
                checkOut();
                break;

            case 4:
                listBookings();
                break;

            case 5:
                saveData();
                cout << "\nThank you for using our hotel system!\n";
                return 0;

            default:
                cout << "Invalid menu choice! Select 1 to 5.\n";
        }
    }

    return 0;
}
