#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <iostream>

using namespace std;

class Customer {
	private:
		string customerID;
		string name;
		string phone;

	public:
		Customer();
		Customer(string customerID, string name, string phone);

		string getCustomerID() const;
		string getName() const;
		string getPhone() const;

		void setCustomerID(string customerID);
		void setName(string name);
		void setPhone(string phone);

		void display() const;
};

#endif