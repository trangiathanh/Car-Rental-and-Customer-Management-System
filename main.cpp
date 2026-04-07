#include <iostream>
#include <string>

#include "CarManager.h"
#include "RentalManager.h"
#include "CustomerManager.h"

using namespace std;


// Main entry point for the Car Rental & Customer Management System
int main() {
   CarManager carManager;
   RentalManager rentalManager;
   CustomerManager customerManager;

   // Load data from files at startup
   carManager.loadFromFile();
   customerManager.loadFromFile("Customer_data.txt");
   rentalManager.loadFromFile("Rental_data.txt");

   int mainChoice;

   // Main menu loop
   do {
	   cout << "\n===== CAR RENTAL & CUSTOMER MANAGEMENT SYSTEM =====" << endl;
	   cout << "1. Car management" << endl;
	   cout << "2. Customer management" << endl;
	   cout << "3. Booking management" << endl;
	   cout << "4. Reports & File Handling" << endl;
	   cout << "0. Exit" << endl;
	   cout << "Enter choice: ";
	   cin >> mainChoice;

	   // Car management submenu
	   if (mainChoice == 1) {
		   int subChoice;
		   do {
			   cout << "\n--- CAR MANAGEMENT ---" << endl;
			   cout << "1. Add car" << endl;
			   cout << "2. Edit car" << endl;
			   cout << "3. Search car (ID/Brand)" << endl;
			   cout << "4. Delete car" << endl;
			   cout << "5. Show all cars" << endl;
			   cout << "0. Back" << endl;
			   cout << "Enter choice: ";
			   cin >> subChoice;
			   switch (subChoice) {
				   case 1:
					   carManager.addCar();
					   break;
				   case 2:
					   carManager.updateCar();
					   break;
				   case 3:
					   carManager.searchCar();
					   break;
				   case 4:
					   carManager.deleteCar();
					   break;
				   case 5:
					   carManager.showAllCars();
					   break;
			   }
		   } while (subChoice != 0);
	   // Customer management submenu
	   } else if (mainChoice == 2) {
		   int subChoice;
		   do {
			   cout << "\n--- CUSTOMER MANAGEMENT ---" << endl;
			   cout << "1. Add customer" << endl;
			   cout << "2. Edit customer" << endl;
			   cout << "3. Search customer by name" << endl;
			   cout << "4. Delete customer" << endl;
			   cout << "5. Show all customers" << endl;
			   cout << "0. Back" << endl;
			   cout << "Enter choice: ";
			   cin >> subChoice;
			   switch (subChoice) {
				   case 1:
					   customerManager.addCustomer();
					   break;
				   case 2:
					   customerManager.updateCustomer();
					   break;
				   case 3:
					   customerManager.searchCustomer();
					   break;
				   case 4:
					   customerManager.deleteCustomer();
					   break;
				   case 5:
					   customerManager.showAllCustomers();
					   break;
			   }
		   } while (subChoice != 0);
	   // Booking management submenu
	   } else if (mainChoice == 3) {
		   int subChoice;
		   do {
			   cout << "\n--- BOOKING MANAGEMENT ---" << endl;
			   cout << "1. Book a car" << endl;
			   cout << "2. View bookings" << endl;
			   cout << "3. Cancel booking" << endl;
			   cout << "0. Back" << endl;
			   cout << "Enter choice: ";
			   cin >> subChoice;
			   switch (subChoice) {
				   case 1:
					   rentalManager.assignCar(carManager);
					   break;
				   case 2:
					   rentalManager.listActiveRentals(carManager);
					   break;
				   case 3:
					   rentalManager.cancelBooking(carManager);
					   break;
			   }
		   } while (subChoice != 0);
	   // Reports & file handling submenu
	   } else if (mainChoice == 4) {
		   int subChoice;
		   cout << "\n--- REPORTS & FILE HANDLING ---" << endl;
		   cout << "1. Sort cars by Daily Rate" << endl;
		   cout << "2. Sort cars by Car ID" << endl;
		   cout << "3. Save All Data" << endl;
		   cout << "0. Back" << endl;
		   cout << "Enter choice: ";
		   cin >> subChoice;
           
		   switch (subChoice){
		   case 1:
			   carManager.sortCarsByDailyRate();
			   break;
		   case 2:
			   carManager.sortCarsByCarID();
			   break;
		   case 3: 
			   carManager.saveToFile();
			   customerManager.saveToFile("Customer_data.txt");
			   rentalManager.saveToFile("Rental_data.txt");
			   cout << "All data saved!" << endl;
			   break;
		   }
	   }
   } while (mainChoice != 0);

   return 0;
}