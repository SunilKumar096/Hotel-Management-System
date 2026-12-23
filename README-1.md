# Hotel Management System

A console-based Hotel Management System written in C++ using core Object-Oriented Programming concepts without STL containers.

## Features
- **Room Management:** Add Standard or Deluxe rooms, view all rooms, search by room number, update room prices, and delete unoccupied rooms.
- **Availability & Booking:** View currently available rooms and book rooms for guests.
- **Check-In & Check-Out:** View active bookings, search by booking ID or room number, check guests in, and release rooms upon check-out.
- **Billing & Payments:** Calculate itemized bills with 12% tax and optional extra charges, track payment status (`Paid` / `Pending`), print receipts, and view total revenue.

## OOP Concepts Used
- Classes and objects (`Room`, `DeluxeRoom`, `Booking`)
- Encapsulation with private attributes, getters, setters, and the `this` pointer
- Single inheritance and runtime polymorphism (`DeluxeRoom` overriding `virtual void display()` in `Room`)
- Constructors and virtual destructors
- Static data members and static functions to track active object counts
- Friend functions (`showRoomSummary` and `printBillReceipt`)
- Dynamic memory management using fixed-size pointer arrays (`new` and `delete`)

## Compile and Run

Linux / macOS:
```bash
g++ hotel_management.cpp -o hotel_management
./hotel_management
```

Windows (MinGW):
```bash
g++ hotel_management.cpp -o hotel_management.exe
hotel_management.exe
```