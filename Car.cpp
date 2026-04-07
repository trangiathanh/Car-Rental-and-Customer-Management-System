#include "Car.h"

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

Car::Car(string carID, string brand, string model, double price, double dailyRate, int quantity) {
	this->carID = carID;
	this->brand = brand;
	this->model = model;
	this->price = price;
	this->dailyRate = dailyRate;
	this->quantity = quantity;
}

string Car::getCarID() const {
	return carID;
}
string Car::getBrand() const {
	return brand;
}
string Car::getModel() const {
	return model;
}
double Car::getPrice() const {
	return price;
}
double Car::getDailyRate() const {
	return dailyRate;
}
int Car::getQuantity() const {
	return quantity;
}
string Car::toFileString() const {
	return carID + "," + brand + "," + model + "," + to_string(price) + "," + to_string(dailyRate) + "," + to_string(quantity);
}

void Car::showInfor() const {
	cout<<"\n";
	cout << left << setw(10) << "CarID"
	     << setw(15) << "Brand"
	     << setw(15) << "Model"
	     << setw(12) << "Price($)"
	     << setw(15) << "Daily Rate($)"
	     << "Quantity" << endl;
	cout<<string(75, '-')<<endl;
	
	cout << left << setw(10) << carID
	     << setw(15) << brand
	     << setw(15) << model
	     << setw(12) << fixed << setprecision(2) << price
	     << setw(15) << dailyRate
	     << quantity << endl;
}

void Car::setCarID(string carID) {
	this->carID = carID;
}
void Car::setBrand(string brand) {
	this->brand = brand;
}
void Car::setModel(string model) {
	this->model = model;
}
void Car::setDailyRate(double dailyRate) {
	this->dailyRate = dailyRate;
}
void Car::setPrice(double price) {
	this->price = price;
}
void Car::setQuantity(int quantity) {
	this->quantity = quantity;
}