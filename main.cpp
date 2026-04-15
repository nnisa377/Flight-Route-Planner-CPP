#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Flight {
    string destination;
    int price;
    int duration; // in minutes
};

struct City {
    string cityName;
    vector<Flight> flights;
};

void showRoutes(const vector<City>& map) {
    cout << "\n--- Available Flight Map ---" << endl;
    for (const auto& city : map) {
        cout << city.cityName << " departures:" << endl;
        for (const auto& f : city.flights) {
            cout << "  -> To: " << f.destination << " | Price: $" << f.price << " | Time: " << f.duration << "min" << endl;
        }
    }
}

void findDirectFlight(const vector<City>& map, string from, string to) {
    bool found = false;
    for (const auto& city : map) {
        if (city.cityName == from) {
            for (const auto& f : city.flights) {
                if (f.destination == to) {
                    cout << "\n[SUCCESS] Direct flight found from " << from << " to " << to << "!" << endl;
                    cout << "Details: $" << f.price << ", " << f.duration << " minutes." << endl;
                    found = true;
                    break;
                }
            }
        }
    }
    if (!found) cout << "\n[ERROR] No direct flight found between these cities." << endl;
}

int main() {
    vector<City> flightMap;

    // Hardcoded Database
    City c1 = {"Istanbul"};
    c1.flights = {{"London", 250, 240}, {"New York", 800, 660}};
    
    City c2 = {"London"};
    c2.flights = {{"Paris", 100, 80}, {"Istanbul", 230, 245}};

    flightMap.push_back(c1);
    flightMap.push_back(c2);

    int choice;
    string origin, dest;

    while (true) {
        cout << "\n--- Flight Route System ---" << endl;
        cout << "1. Display All Routes\n2. Search Direct Flight\n3. Exit\nSelection: ";
        cin >> choice;

        if (choice == 1) {
            showRoutes(flightMap);
        } else if (choice == 2) {
            cout << "Enter Origin: "; cin >> origin;
            cout << "Enter Destination: "; cin >> dest;
            findDirectFlight(flightMap, origin, dest);
        } else if (choice == 3) {
            break;
        }
    }
    return 0;
}
