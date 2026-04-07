#ifndef RENTAL_H
#define RENTAL_H

#include <string>
#include <iostream>
using namespace std;
class Rental {
	private:
		string rentalID;
		string customerName;
		string carID;
		int duration;
		double totalCost;
		string rentalDate;

	public:
		Rental();
		Rental(string rID, string cName, string cID, int dur, double cost, string date);

		string getRentalDate() const;
		string getRentalID() const;
		string getCustomerName() const;
		string getCarID() const;
		int getDuration() const;
		double getTotalCost() const;

		void display() const;
};

#endif