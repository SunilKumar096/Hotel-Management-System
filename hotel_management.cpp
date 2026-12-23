#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;
const float TAX = 0.12f;   // 12% tax on room charges

// ===================== CLASS: Room =====================
class Room {
private:
    int roomNo;
    string type;
    float price;
    bool available;
    static int count;

public:
    Room() {
        roomNo = 0;
        type = "Standard";
        price = 0;
        available = true;
        count++;
    }

    void input() {
        cout << "Enter Room No: ";
        cin >> roomNo;
        cout << "Enter Price per Night: ";
        cin >> price;

        if (roomNo <= 0 || price <= 0) {
            cout << "Invalid room number or price!\n";
            roomNo = 0;
        }
    }

    void setType(string type) { this->type = type; }
    void setAvailable(bool available) { this->available = available; }

    void setPrice(float price) {
        if (price > 0)
            this->price = price;
        else
            cout << "Invalid price!\n";
    }

    int getRoomNo() { return roomNo; }
    float getPrice() { return price; }
    bool isAvailable() { return available; }

    static void showCount() { cout << "Total room objects: " << count << endl; }

    friend void showRoomSummary(const Room& r);

    virtual void display() {
        cout << "Room " << roomNo << " | " << type << " | Rs. " << price
             << "/night | " << (available ? "Available" : "Booked") << endl;
    }

    virtual ~Room() { count--; }
};

int Room::count = 0;

void showRoomSummary(const Room& r) {
    cout << "Room " << r.roomNo << " (" << r.type << ") - Rs. " << r.price << "/night\n";
}

// ================= CLASS: DeluxeRoom (derived) =================
class DeluxeRoom : public Room {
public:
    DeluxeRoom() { setType("Deluxe"); }

    void display() override {
        Room::display();
        cout << "   Amenities: Free Breakfast, AC, Mini Bar\n";
    }
};

// ===================== CLASS: Booking =====================
class Booking {
private:
    int bookingId;
    string guestName;
    string phone;
    int roomNo;
    int nights;
    float rate;
    float total;
    string status;    // Booked / Checked-In / Checked-Out
    string payment;   // Pending / Paid
    static int count;

public:
    Booking() {
        bookingId = roomNo = nights = 0;
        rate = total = 0;
        guestName = phone = "";
        status = "Booked";
        payment = "Pending";
        count++;
    }

    void input() {
        cout << "Enter Booking ID: ";
        cin >> bookingId;
        cout << "Enter Guest Name: ";
        cin >> ws;
        getline(cin, guestName);
        cout << "Enter Phone (10 digits): ";
        cin >> phone;
        cout << "Enter Room No: ";
        cin >> roomNo;
        cout << "Enter Number of Nights: ";
        cin >> nights;

        if (bookingId <= 0 || phone.length() != 10 || nights <= 0) {
            cout << "Invalid booking details!\n";
            bookingId = 0;
        }
    }

    void setRate(float rate) { this->rate = rate; }
    void setStatus(string status) { this->status = status; }

    void setPayment(string payment) {
        if (payment == "Paid" && total == 0)
            cout << "Calculate the bill first!\n";
        else
            this->payment = payment;
    }

    void calculateBill(float extra) {
        if (extra < 0) extra = 0;
        total = rate * nights * (1 + TAX) + extra;
    }

    int getBookingId() { return bookingId; }
    int getRoomNo() { return roomNo; }
    float getTotal() { return total; }
    string getStatus() { return status; }
    string getPayment() { return payment; }

    static void showCount() { cout << "Total booking objects: " << count << endl; }

    friend void printBillReceipt(const Booking& b);

    void display() {
        cout << "Booking " << bookingId << " | " << guestName << " (" << phone << ") | Room "
             << roomNo << " | " << nights << " nights | " << status << " | " << payment << endl;
    }

    ~Booking() { count--; }
};

int Booking::count = 0;

void printBillReceipt(const Booking& b) {
    cout << "\n======== HOTEL RECEIPT ========\n";
    cout << "Booking ID : " << b.bookingId << endl;
    cout << "Guest      : " << b.guestName << endl;
    cout << "Room No    : " << b.roomNo << endl;
    cout << "Charges    : " << b.rate << " x " << b.nights << " nights + " << TAX * 100 << "% tax\n";
    cout << "TOTAL BILL : " << b.total << endl;
    cout << "Payment    : " << b.payment << endl;
    cout << "===============================\n";
}

// ---------- Search helpers ----------
int findRoom(Room* rooms[], int rc, int roomNo) {
    for (int i = 0; i < rc; i++)
        if (rooms[i]->getRoomNo() == roomNo)
            return i;
    return -1;
}

int findBooking(Booking* bookings[], int bc, int id) {
    for (int i = 0; i < bc; i++)
        if (bookings[i]->getBookingId() == id)
            return i;
    return -1;
}

// =====================================================
// MODULE 1: MANAGE ROOM DETAILS
// =====================================================
void manageRoomDetails(Room* rooms[], int& rc, Booking* bookings[], int bc) {
    int ch, roomNo, found;
    cout << "\n1. Add Room\n2. Display Rooms\n3. Search Room\n4. Update Price\n5. Delete Room\nEnter choice: ";
    cin >> ch;

    switch (ch) {
        case 1: {
            int t;
            cout << "Room Type (1. Standard  2. Deluxe): ";
            cin >> t;
            if (rc == MAX || (t != 1 && t != 2)) {
                cout << "Cannot add room (list full or invalid type)!\n";
                break;
            }

            Room* r;
            if (t == 2) r = new DeluxeRoom();
            else r = new Room();
            r->input();

            if (r->getRoomNo() == 0 || findRoom(rooms, rc, r->getRoomNo()) != -1) {
                cout << "Room not added (invalid or duplicate room number)!\n";
                delete r;
            } else {
                rooms[rc++] = r;
                cout << "Room added successfully!\n";
            }
            break;
        }

        case 2:
            if (rc == 0) cout << "No room records found!\n";
            for (int i = 0; i < rc; i++)
                rooms[i]->display();   // runtime polymorphism
            break;

        case 3:
            cout << "Enter Room No: ";
            cin >> roomNo;
            found = findRoom(rooms, rc, roomNo);
            if (found == -1) cout << "Room not found!\n";
            else rooms[found]->display();
            break;

        case 4: {
            float price;
            cout << "Enter Room No and new price: ";
            cin >> roomNo >> price;
            found = findRoom(rooms, rc, roomNo);
            if (found == -1) cout << "Room not found!\n";
            else rooms[found]->setPrice(price);
            break;
        }

        case 5:
            cout << "Enter Room No to delete: ";
            cin >> roomNo;
            found = findRoom(rooms, rc, roomNo);
            if (found == -1) {
                cout << "Room not found!\n";
                break;
            }
            for (int i = 0; i < bc; i++) {
                if (bookings[i]->getRoomNo() == roomNo && bookings[i]->getStatus() != "Checked-Out") {
                    cout << "Cannot delete! Room has an active booking.\n";
                    return;
                }
            }
            delete rooms[found];
            for (int i = found; i < rc - 1; i++)
                rooms[i] = rooms[i + 1];
            rc--;
            cout << "Room object deleted successfully!\n";
            break;

        default:
            cout << "Invalid choice!\n";
    }
}

// =====================================================
// MODULE 2: CHECK ROOM AVAILABILITY AND BOOK ROOMS
// =====================================================
void manageBookings(Room* rooms[], int rc, Booking* bookings[], int& bc) {
    int ch;
    cout << "\n1. Show Available Rooms\n2. Book a Room\nEnter choice: ";
    cin >> ch;

    if (ch == 1) {
        int shown = 0;
        for (int i = 0; i < rc; i++) {
            if (rooms[i]->isAvailable()) {
                showRoomSummary(*rooms[i]);   // friend function
                shown++;
            }
        }
        if (shown == 0) cout << "No rooms are available!\n";
    } else if (ch == 2) {
        if (bc == MAX) {
            cout << "Booking list is full!\n";
            return;
        }

        Booking* b = new Booking();
        b->input();
        int r = findRoom(rooms, rc, b->getRoomNo());

        if (b->getBookingId() == 0 || findBooking(bookings, bc, b->getBookingId()) != -1) {
            cout << "Booking cancelled (invalid or duplicate Booking ID)!\n";
            delete b;
        } else if (r == -1 || !rooms[r]->isAvailable()) {
            cout << "Room not found or not available!\n";
            delete b;
        } else {
            b->setRate(rooms[r]->getPrice());
            rooms[r]->setAvailable(false);   // mark room as booked
            bookings[bc++] = b;
            cout << "Room booked successfully!\n";
        }
    } else {
        cout << "Invalid choice!\n";
    }
}

// =====================================================
// MODULE 3: MANAGE GUEST CHECK-IN AND CHECK-OUT
// =====================================================
void manageCheckInOut(Room* rooms[], int rc, Booking* bookings[], int bc) {
    int ch, key, found;
    cout << "\n1. View All Bookings\n2. Search Booking\n3. Check-In\n4. Check-Out\nEnter choice: ";
    cin >> ch;

    if (ch == 1) {
        if (bc == 0) cout << "No booking records found!\n";
        for (int i = 0; i < bc; i++)
            bookings[i]->display();
    } else if (ch == 2) {
        int opt, matches = 0;
        cout << "Search by (1. Booking ID  2. Room No), then value: ";
        cin >> opt >> key;

        for (int i = 0; i < bc; i++) {
            int value = (opt == 1) ? bookings[i]->getBookingId() : bookings[i]->getRoomNo();
            if (value == key) {
                bookings[i]->display();
                matches++;
            }
        }
        if (matches == 0) cout << "Booking not found!\n";
    } else if (ch == 3 || ch == 4) {
        cout << "Enter Booking ID: ";
        cin >> key;
        found = findBooking(bookings, bc, key);

        if (found == -1) {
            cout << "Booking not found!\n";
        } else if (ch == 3 && bookings[found]->getStatus() == "Booked") {
            bookings[found]->setStatus("Checked-In");
            cout << "Guest checked in successfully!\n";
        } else if (ch == 4 && bookings[found]->getStatus() == "Checked-In") {
            bookings[found]->setStatus("Checked-Out");
            rooms[findRoom(rooms, rc, bookings[found]->getRoomNo())]->setAvailable(true);
            cout << "Guest checked out! Room is now Available.\n";
        } else {
            cout << "Not allowed! Current status: " << bookings[found]->getStatus() << endl;
        }
    } else {
        cout << "Invalid choice!\n";
    }
}

// =====================================================
// MODULE 4: CALCULATE BILLS AND PAYMENTS
// =====================================================
void manageBillingPayments(Booking* bookings[], int bc) {
    int ch, id, found;
    cout << "\n1. Calculate Bill\n2. Update Payment Status\n3. Display Receipt\n4. Total Revenue\nEnter choice: ";
    cin >> ch;

    if (ch == 4) {
        float revenue = 0;
        for (int i = 0; i < bc; i++)
            if (bookings[i]->getPayment() == "Paid")
                revenue += bookings[i]->getTotal();
        cout << "Total revenue collected: Rs. " << revenue << endl;
        return;
    }
    if (ch < 1 || ch > 3) {
        cout << "Invalid choice!\n";
        return;
    }

    cout << "Enter Booking ID: ";
    cin >> id;
    found = findBooking(bookings, bc, id);

    if (found == -1) {
        cout << "Booking not found!\n";
    } else if (ch == 1) {
        float extra;
        cout << "Enter extra charges (0 if none): ";
        cin >> extra;
        if (bookings[found]->getPayment() == "Paid") {
            cout << "Bill already paid!\n";
        } else {
            bookings[found]->calculateBill(extra);
            cout << "Total bill: " << bookings[found]->getTotal() << endl;
        }
    } else if (ch == 2) {
        int p;
        cout << "Payment Status (1. Paid  2. Pending): ";
        cin >> p;
        bookings[found]->setPayment(p == 1 ? "Paid" : "Pending");
    } else {
        if (bookings[found]->getTotal() == 0) cout << "Bill not calculated yet!\n";
        else printBillReceipt(*bookings[found]);   // friend function
    }
}

// =====================================================
// MAIN
// =====================================================
int main() {
    Room* rooms[MAX];
    Booking* bookings[MAX];
    int rc = 0, bc = 0;
    int choice;

    do {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
        cout << "1. Manage Room Details\n";
        cout << "2. Check Availability & Book Rooms\n";
        cout << "3. Guest Check-In / Check-Out\n";
        cout << "4. Bills & Payments\n";
        cout << "5. Show Total Objects\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: manageRoomDetails(rooms, rc, bookings, bc); break;
            case 2: manageBookings(rooms, rc, bookings, bc); break;
            case 3: manageCheckInOut(rooms, rc, bookings, bc); break;
            case 4: manageBillingPayments(bookings, bc); break;
            case 5:
                Room::showCount();
                Booking::showCount();
                break;
            case 0: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0 && cin);

    for (int i = 0; i < rc; i++)
        delete rooms[i];

    for (int i = 0; i < bc; i++)
        delete bookings[i];

    return 0;
}
