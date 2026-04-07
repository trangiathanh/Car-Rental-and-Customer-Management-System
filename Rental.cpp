#include "Rental.h"

#include <iomanip>

using namespace std;


// Default constructor initializes empty rental fields
Rental::Rental() {
	rentalID = "";
	customerName = "";
	carID = "";
	duration = 0;
	totalCost = 0.0;
}


// Parameterized constructor for quick initialization
Rental::Rental(string rID, string cName, string carID, int dur, double cost, string date) {
	rentalID = rID;
	customerName = cName;
	duration = dur;
	totalCost = cost;
	rentalDate = date;
	this->carID = carID;
}

string Rental::getRentalID() const {
	return rentalID;
}
string Rental::getCustomerName() const {
	return customerName;
}
string Rental::getCarID() const {
	return carID;
}
int Rental::getDuration() const {
	return duration;
}
string Rental::getRentalDate() const {
	return rentalDate;
}
double Rental::getTotalCost() const {
	return totalCost;
}


// Display rental info in formatted columns
void Rental::display() const {
   cout << left << setw(15) << rentalID
	<< setw(25) << customerName
	<< setw(12) << carID
	<< setw(8)  << duration
	<< setw(15) << rentalDate
	<< fixed << setprecision(2) << totalCost << endl;
}