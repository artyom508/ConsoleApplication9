
#include <iostream>
#include <fstream>
using namespace std;

enum ComfortLevel { LUXURY = 0, SEMI_LUX = 1, STANDARD = 2, ECONOMY = 3 };

struct HouseholdOptions {
    bool hasTV;
    bool hasWiFi;
    bool hasBalcony;
    bool hasBathroom;
    bool hasFridge;
    bool hasAirCond;
};

struct HotelRoom {
    char hotelName[50];
    int roomNumber;
    ComfortLevel comfort;
    int capacity;
    double price;
    HouseholdOptions options;
};

int string_length(const char* str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

bool string_equal(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return false;
        }
        i++;
    }
    return (str1[i] == '\0' && str2[i] == '\0');
}

void copy_string(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

const char* get_comfort_name(ComfortLevel level) {
    switch (level) {
    case LUXURY: return "Luxury";
    case SEMI_LUX: return "Semi-lux";
    case STANDARD: return "Standard";
    case ECONOMY: return "Economy";
    default: return "Unknown";
    }
}

bool ends_with_hotel(const char* name) {
    int len = 0;
    while (name[len] != '\0') {
        len++;
    }

    if (len < 5) return false;

    char c1 = name[len - 5];
    char c2 = name[len - 4];
    char c3 = name[len - 3];
    char c4 = name[len - 2];
    char c5 = name[len - 1];

    if (c1 >= 'a' && c1 <= 'z') c1 = c1 - 'a' + 'A';
    if (c2 >= 'a' && c2 <= 'z') c2 = c2 - 'a' + 'A';
    if (c3 >= 'a' && c3 <= 'z') c3 = c3 - 'a' + 'A';
    if (c4 >= 'a' && c4 <= 'z') c4 = c4 - 'a' + 'A';
    if (c5 >= 'a' && c5 <= 'z') c5 = c5 - 'a' + 'A';

    return (c1 == 'H' && c2 == 'O' && c3 == 'T' && c4 == 'E' && c5 == 'L');
}

void copy_room(HotelRoom& dest, const HotelRoom& src) {
    copy_string(dest.hotelName, src.hotelName);
    dest.roomNumber = src.roomNumber;
    dest.comfort = src.comfort;
    dest.capacity = src.capacity;
    dest.price = src.price;
    dest.options = src.options;
}

int filter_by_hotel_name(const HotelRoom* source, int sourceSize, HotelRoom* dest) {
    int count = 0;
    for (int i = 0; i < sourceSize; i++) {
        if (ends_with_hotel(source[i].hotelName)) {
            copy_room(dest[count], source[i]);
            count++;
        }
    }
    return count;
}

void bubble_sort_by_price(HotelRoom* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].price > arr[j + 1].price) {
                HotelRoom temp;
                copy_room(temp, arr[j]);
                copy_room(arr[j], arr[j + 1]);
                copy_room(arr[j + 1], temp);
            }
        }
    }
}

int find_room_by_number(const HotelRoom* arr, int size, int roomNumber) {
    for (int i = 0; i < size; i++) {
        if (arr[i].roomNumber == roomNumber) {
            return i;
        }
    }
    return -1;
}

ComfortLevel get_comfort_from_int(int value) {
    switch (value) {
    case 0: return LUXURY;
    case 1: return SEMI_LUX;
    case 2: return STANDARD;
    case 3: return ECONOMY;
    default: return STANDARD;
    }
}

void print_room(const HotelRoom& room) {
    cout << "========================================" << endl;
    cout << "Hotel: " << room.hotelName << endl;
    cout << "Room number: " << room.roomNumber << endl;
    cout << "Comfort: " << get_comfort_name(room.comfort) << endl;
    cout << "Capacity: " << room.capacity << " persons" << endl;
    cout << "Price: " << room.price << " rub." << endl;
    cout << "Household options:" << endl;
    cout << "  - TV: " << (room.options.hasTV ? "Yes" : "No") << endl;
    cout << "  - WiFi: " << (room.options.hasWiFi ? "Yes" : "No") << endl;
    cout << "  - Balcony: " << (room.options.hasBalcony ? "Yes" : "No") << endl;
    cout << "  - Bathroom: " << (room.options.hasBathroom ? "Yes" : "No") << endl;
    cout << "  - Fridge: " << (room.options.hasFridge ? "Yes" : "No") << endl;
    cout << "  - Air conditioning: " << (room.options.hasAirCond ? "Yes" : "No") << endl;
    cout << "========================================" << endl;
}

void print_missing_options(const HouseholdOptions& opts) {
    cout << "Missing household options:" << endl;
    if (!opts.hasTV) cout << "  - TV" << endl;
    if (!opts.hasWiFi) cout << "  - WiFi" << endl;
    if (!opts.hasBalcony) cout << "  - Balcony" << endl;
    if (!opts.hasBathroom) cout << "  - Bathroom" << endl;
    if (!opts.hasFridge) cout << "  - Fridge" << endl;
    if (!opts.hasAirCond) cout << "  - Air conditioning" << endl;
}

void update_room(HotelRoom* arr, int size, int roomNumber) {
    int index = find_room_by_number(arr, size, roomNumber);
    if (index == -1) {
        cout << "Room " << roomNumber << " not found!" << endl;
        return;
    }

    cout << "Enter new data for room " << roomNumber << ":" << endl;

    cout << "Hotel name: ";
    cin >> arr[index].hotelName;

    cout << "Comfort (0-Luxury, 1-Semi-lux, 2-Standard, 3-Economy): ";
    int comfort;
    cin >> comfort;
    arr[index].comfort = get_comfort_from_int(comfort);

    cout << "Capacity: ";
    cin >> arr[index].capacity;

    cout << "Price: ";
    cin >> arr[index].price;

    cout << "Household options (1-Yes, 0-No):" << endl;
    cout << "  TV: ";
    cin >> arr[index].options.hasTV;
    cout << "  WiFi: ";
    cin >> arr[index].options.hasWiFi;
    cout << "  Balcony: ";
    cin >> arr[index].options.hasBalcony;
    cout << "  Bathroom: ";
    cin >> arr[index].options.hasBathroom;
    cout << "  Fridge: ";
    cin >> arr[index].options.hasFridge;
    cout << "  Air conditioning: ";
    cin >> arr[index].options.hasAirCond;

    cout << "Data successfully updated" << endl;
}

int filter_by_balcony(const HotelRoom* source, int sourceSize, HotelRoom* dest) {
    int count = 0;
    for (int i = 0; i < sourceSize; i++) {
        if (source[i].options.hasBalcony) {
            copy_room(dest[count], source[i]);
            count++;
        }
    }
    return count;
}

void display_filtered_rooms(const HotelRoom* arr, int size, const char* filterName) {
    cout << "========== " << filterName << " ==========" << endl;
    if (size == 0) {
        cout << "No rooms matching the criteria." << endl;
        return;
    }
    for (int i = 0; i < size; i++) {
        print_room(arr[i]);
    }
    cout << "Total: " << size << " rooms." << endl;
}

void print_three_cheapest(HotelRoom* arr, int size) {
    if (size == 0) {
        cout << "No rooms to display." << endl;
        return;
    }

    HotelRoom* tempArr = new HotelRoom[size];
    for (int i = 0; i < size; i++) {
        copy_room(tempArr[i], arr[i]);
    }

    bubble_sort_by_price(tempArr, size);

    cout << "3 cheapest room" << endl;
    int count = (size < 3) ? size : 3;
    for (int i = 0; i < count; i++) {
        cout << "Room " << (i + 1) << " ---" << endl;
        print_room(tempArr[i]);
        print_missing_options(tempArr[i].options);
        cout << endl;
    }

    delete[] tempArr;
}

HotelRoom* init() {
    HotelRoom* rooms = new HotelRoom[20];

    rooms[0] = { "GrandHotel", 101, LUXURY, 2, 15000, {true, true, true, true, true, true} };
    rooms[1] = { "SunsetHotel", 102, STANDARD, 3, 5000, {true, true, false, true, false, true} };
    rooms[2] = { "RoyalHotel", 103, LUXURY, 4, 25000, {true, true, true, true, true, true} };
    rooms[3] = { "CityHotel", 104, ECONOMY, 2, 2000, {true, false, false, false, false, false} };
    rooms[4] = { "BeachHotel", 105, SEMI_LUX, 3, 8000, {true, true, true, true, true, false} };
    rooms[5] = { "PlazaInn", 201, STANDARD, 2, 3500, {true, true, false, true, false, true} };
    rooms[6] = { "MountainLodge", 202, ECONOMY, 4, 1800, {false, false, false, true, false, false} };
    rooms[7] = { "SeaView", 203, LUXURY, 2, 20000, {true, true, true, true, true, true} };
    rooms[8] = { "CentralPark", 204, STANDARD, 3, 4200, {true, true, false, true, true, false} };
    rooms[9] = { "OceanHotel", 205, SEMI_LUX, 4, 9500, {true, true, true, true, true, true} };
    rooms[10] = { "StarHotel", 206, LUXURY, 2, 18000, {true, true, true, true, true, true} };
    rooms[11] = { "GreenGarden", 207, ECONOMY, 2, 1500, {true, false, false, false, false, false} };
    rooms[12] = { "LuxuryStay", 208, LUXURY, 4, 30000, {true, true, true, true, true, true} };
    rooms[13] = { "SimpleInn", 209, ECONOMY, 1, 1200, {false, false, false, true, false, false} };
    rooms[14] = { "BusinessHotel", 210, STANDARD, 2, 6000, {true, true, false, true, true, true} };
    rooms[15] = { "FamilyHotel", 211, SEMI_LUX, 5, 11000, {true, true, true, true, true, true} };
    rooms[16] = { "DreamPlace", 212, STANDARD, 3, 4800, {true, true, false, true, false, false} };
    rooms[17] = { "ParadiseHotel", 213, LUXURY, 2, 22000, {true, true, true, true, true, true} };
    rooms[18] = { "ComfortInn", 214, ECONOMY, 2, 1700, {true, false, false, false, false, false} };
    rooms[19] = { "ViewHotel", 215, SEMI_LUX, 3, 8500, {true, true, true, true, true, false} };

    return rooms;
}
const int size_of_chel = 50;
struct Chelovek {
    char fam[size_of_chel];
    int sex; // 0 - woman, 1 - man
};

bool srvnenie_strik(const char* perv_str, const char* vtor_str) {
    int i = 0;
    while (perv_str[i] != '\0' && vtor_str[i] != '\0') {
        if (perv_str[i] != vtor_str[i]) {
            return false;
        }
        i++;
    }
    return (perv_str[i] == '\0' && vtor_str[i] == '\0');
}

void read_txt (Chelovek* person, int size)

int main() {

    cout << "Part 9" << endl;

    HotelRoom* rooms = init();

    HotelRoom filteredByHotel[20];
    int filteredCount = filter_by_hotel_name(rooms, 20, filteredByHotel);

    cout << "Found rooms ending with 'hotel': " << filteredCount << endl;

    bubble_sort_by_price(filteredByHotel, filteredCount);

    cout << "Filter rooms (ending with 'hotel') ==========" << endl;
    for (int i = 0; i < filteredCount; i++) {
        print_room(filteredByHotel[i]);
    }

    int searchNumber;
    cout << "Enter room number to search: ";
    cin >> searchNumber;

    int foundIndex = find_room_by_number(rooms, 20, searchNumber);
    if (foundIndex != -1) {
        cout << "Information about room " << searchNumber << ":" << endl;
        print_room(rooms[foundIndex]);
    }
    else {
        cout << "Room " << searchNumber << " not found!" << endl;
    }

    print_three_cheapest(rooms, 20);

    int updateNumber;
    cout << "Enter room number to update: ";
    cin >> updateNumber;
    update_room(rooms, 20, updateNumber);

    HotelRoom balconyRooms[20];
    int balconyCount = filter_by_balcony(rooms, 20, balconyRooms);

    display_filtered_rooms(balconyRooms, balconyCount, "ROOMS WITH BALCONY");

    delete[] rooms;

    cout << "Part 10" << endl;
    

    












    return 0;
}

