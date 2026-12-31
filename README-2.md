
# Hotel Management System

## Project Description
A console-based Hotel Management System developed using C++.

This project helps manage hotel rooms, guest bookings, checkout and billing.

## Features
- Display available rooms
- Book hotel rooms
- Prevent double booking
- Store guest information
- Check out guests
- Calculate bills automatically
- Display current bookings
- Save and load data using file handling
- Maintain booking information after restarting the program

## Technologies Used
- C++
- C++17
- Object-Oriented Programming
- File Handling (fstream)

## Classes Used
1. Room
2. Booking

## Room Details

| Room Numbers | Room Type | Price Per Night |
|---|---|---|
| 101-103 | Standard | Rs. 1000 |
| 104-106 | Deluxe | Rs. 1800 |
| 107-110 | Suite | Rs. 3000 |

## How to Compile

g++ -std=c++17 -Wall hotel.cpp -o hotel

## How to Run

Windows:
hotel.exe

Linux:
./hotel

## Data Files
- rooms.txt - Stores room information.
- bookings.txt - Stores active booking information.

## Author
Arunprasanth
