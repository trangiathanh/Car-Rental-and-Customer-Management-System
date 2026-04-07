#ifndef RENTALMANAGER_H
#define RENTALMANAGER_H

#include "Rental.h"
#include "CarManager.h"

#include <vector>
#include <string>

using namespace std;
class RentalManager {
	private:
		vector<Rental> rentalList;

		bool hasAtLeastTwoWords(const string& name);

	public:
		void assignCar(CarManager& carManager);
		void listActiveRentals(CarManager& carManager);
		void cancelBooking(CarManager& carManager);
		void saveToFile(const string& filename);
		void loadFromFile(const string& filename);
};

#endif