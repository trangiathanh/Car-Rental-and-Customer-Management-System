#ifndef CUSTOMERMANAGER_H
#define CUSTOMERMANAGER_H

#include "Customer.h"

#include <vector>
#include <string>

using namespace std;

class CustomerManager {
	private:
		vector<Customer> customerList;

		string inputCustomerID();
		bool checkDuplicate(string id);

	public:
		void addCustomer();
		void updateCustomer();
		void deleteCustomer();
		void searchCustomer();
		void showAllCustomers();
		void saveToFile(const std::string& filename);
		void loadFromFile(const std::string& filename);
};

#endif