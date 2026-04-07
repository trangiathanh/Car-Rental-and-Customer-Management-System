#include "RentalManager.h"

#include <iostream>
#include<iomanip>
#include <fstream>
#include <sstream>
#include <ctime>

using namespace std;


// Check if a name contains at least two words
bool RentalManager::hasAtLeastTwoWords(const string& name) {
   int wordCount = 0;
   stringstream ss(name);
   string word;
   while (ss >> word) {
	   wordCount++;
   }
   return wordCount >= 2;
}


// Assign a car to a customer and create a new rental
void RentalManager::assignCar(CarManager& carManager) {
   cin.clear();
   cin.ignore(1000, '\n'); // Clear input buffer

   string customerName, carID;
   int duration;

   // Input customer name and validate at least 2 words
   while (true) {
	   cout << "Enter Customer Name (at least 2 words): ";
	   if (!getline(cin, customerName)) {
		   break;
	   }
	   if (hasAtLeastTwoWords(customerName)) {
		   break;
	   }
	   cout << "Error message: Please re-enter full name!\n";
   }

   cout << "Enter carID to rent: ";
   cin >> carID;

   vector<Car>& cars = carManager.getCarListRef();
   if (cars.empty()) {
	   cout << "Error: Car list is empty! Please add cars first.\n";
	   return;
   }

   bool carFound = false;

   // Search for the car by ID
   for (auto& car : cars) {
	   if (car.getCarID() == carID) {
		   carFound = true;
		   if (car.getQuantity() > 0) {
			   cout << "Enter duration (days): ";
			   if (!(cin >> duration)) {
				   cout << "Invalid duration!\n";
				   cin.clear();
				   cin.ignore(1000, '\n');
				   return;
			   }
			   double totalCost = duration * car.getDailyRate();
			   string rentalDate;
			   cout << "Enter rental date (dd/mm/yyyy): ";
			   cin >> rentalDate;

			   // Generate rental ID using current time
			   string rentalID = "R" + to_string(time(0));

			   Rental newRental(rentalID, customerName, carID, duration, totalCost, rentalDate);
			   rentalList.push_back(newRental);

			   // Decrease car quantity after rental
			   car.setQuantity(car.getQuantity() - 1);
			   carManager.saveToFile();
			   saveToFile("Rental_data.txt");

			   cout << "Rental successful! Total cost: $" << totalCost << endl;
		   } else {
			   cout << "Car is already rented or out of stock!\n";
		   }
		   break;
	   }
   }

   if (!carFound) {
	   cout << "Vehicle not found!\n";
   }
}


// Display all active rentals in a formatted table
void RentalManager::listActiveRentals(CarManager& carManager) {
   if (rentalList.empty()) {
	   cout << "No active rentals\n";
	   return;
   }

   cout << "\nLIST ACTIVE RENTALS\n";

   cout << left << setw(15) << "RentalID"
		<< setw(25) << "Customer Name"
		<< setw(12) << "CarID"
		<< setw(8)  << "Days"
		<< setw(15) << "Date"
		<< setw(10) << "Total ($)" << endl;

   cout << string(85, '-') << endl;

   for (const auto& rental : rentalList) {
	   rental.display();
   }
   cout << string(85, '-') << endl;
}



// Cancel a booking by rental ID and restore car quantity
void RentalManager::cancelBooking(CarManager& carManager) {
   string rentalID;
   cout << "Enter Rental ID to cancel: ";
   cin >> rentalID;

   auto it = rentalList.begin();
   while (it != rentalList.end()) {
	   if (it->getRentalID() == rentalID) {
		   string rentedCarID = it->getCarID();

		   // Restore car quantity after cancellation
		   vector<Car>& cars = carManager.getCarListRef();
		   for (auto& car : cars) {
			   if (car.getCarID() == rentedCarID) {
				   car.setQuantity(car.getQuantity() + 1);
				   break;
			   }
		   }
		   carManager.saveToFile();

		   rentalList.erase(it);
		   saveToFile("Rental_data.txt");
		   cout << "Booking canceled successfully!\n";
		   return;
	   }
	   it++;
   }
   cout << "Rental ID not found!\n";
}


// Save all rentals to a file in CSV format
void RentalManager::saveToFile(const string& filename) {
   ofstream fout(filename);
   if (fout.is_open()) {
	   for (const auto& r : rentalList) {
		   fout << r.getRentalID() << "," << r.getCustomerName() << ","
				<< r.getCarID() << "," << r.getDuration() << ","
				<< r.getTotalCost() << "," << r.getRentalDate() << endl;
	   }
	   fout.close();
   }
}

// Load all rentals from a file in CSV format
void RentalManager::loadFromFile(const string& filename) {
   ifstream fin(filename);
   if (!fin.is_open()) return;

   string line;
   rentalList.clear();
   while (getline(fin, line)) {
	   stringstream ss(line);
	   string rID, cName, cID, durStr, costStr, date;

	   getline(ss, rID, ',');
	   getline(ss, cName, ',');
	   getline(ss, cID, ',');
	   getline(ss, durStr, ',');
	   getline(ss, costStr, ',');
	   getline(ss, date, ',');
	   if (!rID.empty()) {
		   Rental r(rID, cName, cID, stoi(durStr), stod(costStr), date);
		   rentalList.push_back(r);
	   }
   }
   fin.close();
}