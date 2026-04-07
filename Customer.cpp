#include "Customer.h"

#include <iomanip>

using namespace std;


// Default constructor initializes empty customer fields
Customer::Customer() {
	customerID = "";
	name = "";
	phone = "";
}


// Parameterized constructor for quick initialization
Customer::Customer(string customerID, string name, string phone) {
	this->customerID = customerID;
	this->name = name;
	this->phone = phone;
}


// Getters for customer fields
string Customer::getCustomerID() const {
	return customerID;
}

string Customer::getName() const {
	return name;
}

string Customer::getPhone() const {
	return phone;
}


// Setters for customer fields
void Customer::setCustomerID(string customerID) {
	this->customerID = customerID;
}

void Customer::setName(string name) {
	this->name = name;
}

void Customer::setPhone(string phone) {
	this->phone = phone;
}


// Display customer info in formatted columns
void Customer::display() const {
   cout << left << setw(10) << customerID
	<< setw(20) << name
	<< phone << endl;
}