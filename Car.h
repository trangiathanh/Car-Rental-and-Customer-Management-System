#ifndef CAR_H
#define CAR_H

#include <string>
#include <iostream>

using namespace std;
class Car {
	private:
		string carID;
		string brand;
		string model;
		double price;
		double dailyRate;
		int quantity;
	public:
		Car(string carID, string brand, string model, double price, double dailyRate, int quantity);
		string toFileString() const;
		string getCarID() const;
		string getBrand() const;
		string getModel() const;
		double getDailyRate() const;
		double getPrice() const;
		int getQuantity() const;

		void setBrand(string brand);
		void setModel(string model);
		void setCarID(string carID);
		void setPrice(double price);
		void setDailyRate(double dailyRate);
		void setQuantity(int quantity);

		void showInfor() const;
};
#endif