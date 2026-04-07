#ifndef CARMANAGER_H
#define CARMANAGER_H

#include "Car.h"

#include <vector>
#include <string>

using namespace std;
class CarManager {
	private:
		vector<Car> carList;
		string inputcheckCarID();
		bool checkDuplicate(string carID);
		bool checkCarListEmpty();

	public:
		void addCar();
		void updateCar();
		void deleteCar();
		void searchCar();
		void sortCarsByDailyRate();
		void sortCarsByCarID();
		void showAllCars();
		void loadFromFile();
		void saveToFile();
		vector<Car>& getCarListRef() {
			return this->carList;
		}
};

#endif