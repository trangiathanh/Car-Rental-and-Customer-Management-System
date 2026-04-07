#include "CustomerManager.h"

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>

using namespace std;


// Prompt user to input a customer ID
string CustomerManager::inputCustomerID() {
	string id;
	cout << "Enter Customer ID: ";
	cin >> id;
	return id;
}


// Check if a customer ID already exists in the list
bool CustomerManager::checkDuplicate(string id) {
   for (const auto& c : customerList) {
	   if (c.getCustomerID() == id) {
		   return true;
	   }
   }
   return false;
}


// Add a new customer to the list
void CustomerManager::addCustomer() {
   string id = inputCustomerID();

   if (checkDuplicate(id)) {
	   cout << "Customer ID already exists\n";
	   return;
   }

   string name, phone;
   cin.ignore(); // Clear input buffer

   cout << "Enter Name: ";
   getline(cin, name);

   cout << "Enter Phone: ";
   getline(cin, phone);

   Customer c(id, name, phone);
   customerList.push_back(c);

   saveToFile("Customer_data.txt"); // Save after adding

   cout << "Customer added successfully\n";
}


// Update name and phone for an existing customer
void CustomerManager::updateCustomer() {
   string id = inputCustomerID();

   for (auto& c : customerList) {
	   if (c.getCustomerID() == id) {
		   string name, phone;
		   cin.ignore(); // Clear input buffer

		   cout << "New Name: ";
		   getline(cin, name);

		   cout << "New Phone: ";
		   getline(cin, phone);

		   c.setName(name);
		   c.setPhone(phone);

		   saveToFile("Customer_data.txt");

		   cout << "Updated successfully\n";
		   return;
	   }
   }

   cout << "Customer not found\n";
}


// Delete a customer by ID
void CustomerManager::deleteCustomer() {
   string id = inputCustomerID();

   auto it = customerList.begin();

   while (it != customerList.end()) {
	   if (it->getCustomerID() == id) {
		   customerList.erase(it);
		   saveToFile("Customer_data.txt");
		   cout << "Deleted successfully\n";
		   return;
	   }
	   it++;
   }

   saveToFile("Customer_data.txt"); // Save even if not found (for consistency)

   cout << "Customer not found\n";
}


// Search for customers by exact name
void CustomerManager::searchCustomer() {
   string name;

   cin.ignore(); // Clear input buffer
   cout << "Enter customer name: ";
   getline(cin, name);

   bool found = false;

   for (const auto& c : customerList) {
	   if (c.getName() == name) {
		   c.display();
		   found = true;
	   }
   }

   if (!found) {
	   cout << "Customer not found\n";
   }
}


// Display all customers in a formatted table
void CustomerManager::showAllCustomers() {
   if (customerList.empty()) {
	   cout << "The customer list is empty!\n";
	   return;
   }

   cout << "\nLIST OF ALL CUSTOMERS\n";

   cout << left << setw(12) << "ID"
		<< setw(18) << "Full Name"
		<< "Phone Number" << endl;

   cout << string(42, '-') << endl;

   for (const auto& c : customerList) {
	   c.display(); 
   }

   cout << string(42, '-') << endl;
}

// Save all customers to a file in CSV format
void CustomerManager::saveToFile(const string& filename) {
   ofstream fout(filename);
   if (fout.is_open()) {
	   for (const auto& c : customerList) {
		   // Save as: ID,Name,Phone
		   fout << c.getCustomerID() << ","
				<< c.getName() << ","
				<< c.getPhone() << endl;
	   }
	   fout.close();
   } else {
	   cout << "Error: Could not open file to save customer data.\n";
   }
}


// Load all customers from a file in CSV format
void CustomerManager::loadFromFile(const string& filename) {
   ifstream fin(filename);
   if (!fin.is_open()) return; // If file does not exist, skip

   string line;
   while (getline(fin, line)) {
	   stringstream ss(line);
	   string id, name, phone;

	   // Split by comma
	   getline(ss, id, ',');
	   getline(ss, name, ',');
	   getline(ss, phone, ',');

	   if (!id.empty()) {
		   Customer c(id, name, phone);
		   customerList.push_back(c);
	   }
   }
   fin.close();
}