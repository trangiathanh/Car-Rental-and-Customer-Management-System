#include "CarManager.h"
#include "FileHelper.h"

#include <iostream>
#include <string>
#include <algorithm>
#include <iomanip>
#include <vector>
#include <fstream>
using namespace std;

void CarManager::loadFromFile() {
	try {
		FileHelper helper;
		carList = helper.load();
	} catch (const FileIOException& e) {
		cout << ">> Load Error: " << e.what() << endl;
	}
}

void CarManager::saveToFile() {
	try {
		FileHelper helper;
		helper.save(carList);
	} catch (const FileIOException& e) {
		cout << ">> Save Error: " << e.what() << endl;
	}
}

string CarManager::inputcheckCarID() {
	string carID;
	while (true) {
		cout << "Enter CarID (CARxxx): ";
		cin >> carID;

		// Normalize the first 3 characters so inputs like "car123" are still valid.
		for (int i = 0; i < 3 && i < carID.length(); i++) {
			carID[i] = toupper(carID[i]);
		}

		// Accept only the exact format: CAR + 3 digits.
		if(carID.length()==6 && carID.substr(0,3)=="CAR"
		        && isdigit(carID[3]) && isdigit(carID[4]) && isdigit(carID[5])) {
			cin.ignore(1000, '\n');
			return carID;
		}
		cin.clear();
		cin.ignore(1000, '\n');
		cout << ">> Incorrect format! Please use CAR followed by 3 numbers.\n";
	}
}

bool CarManager::checkDuplicate(string carID) {

	for(const auto& car : carList) {
		if(car.getCarID() == carID) {
			return true;
		}
	}
	return false;
}

bool CarManager::checkCarListEmpty() {
	if(carList.empty()) {
		return true;
	}
	return false;
}

void CarManager::addCar() {
	string carID = inputcheckCarID();

	if(checkDuplicate(carID)) {
		cout<<"Error: The CarID already exists in the system. Operation cancelled!\n";
		return;
	}

	string brand, model;
	double price, dailyRate;
	int quantity;
	cout<<"Import Brand: ";
	getline(cin, brand);
	cout<<"Import Model: ";
	getline(cin, model);
	// Keep asking until a valid numeric price greater than 0 is entered.
	do {
		cout<<"Import price (>0): ";
		if (!(cin >> price)) {
			cin.clear();
			cin.ignore(1000, '\n');
			price = -1;
		}
	} while(price <= 0);
	// Business rule: minimum daily rate is 20.
	do {
		cout<<"Import DailyRate (>=20): ";
		if (!(cin >> dailyRate)) {
			cin.clear();
			cin.ignore(1000, '\n');
			dailyRate = -1;
		}
	} while(dailyRate < 20);
	cout<<"Import Quanity: ";
	cin>>quantity;

	Car newCar(carID, brand, model, price, dailyRate, quantity);
	carList.push_back(newCar);
	saveToFile();
	cout << "Vehicle added successfully.!\n";
}

void CarManager::updateCar() {
	if (checkCarListEmpty()) {
		return;
	}
	string carID = inputcheckCarID();
	
	for(auto& car : carList) {
		if(car.getCarID() == carID) {
			int choice;
			bool success = false;
			// Repeat until the user selects a valid field to update.
			while(!success) {
				cout<<"1. Brand | 2. Model | 3. Quantity\nChoice: ";
				if (!(cin>>choice)) {
					cout<<"Please enter a number"<<endl;
					cin.clear();
					cin.ignore(1000,'\n');
					continue;
				}
				
				cin.ignore(1000, '\n');
				
				switch(choice) {
					case 1: {
						string newBrand;
						cout << "New Brand: ";
						getline(cin, newBrand);
						car.setBrand(newBrand);
						success = true;
						break;
					}
					case 2: {
						string newModel;
						cout << "New Model: ";
						getline(cin, newModel);
						car.setModel(newModel);
						success = true;
						break;
					}
					case 3: {
						int newQuantity;
						cout << "New Quantity: ";
						cin >> newQuantity;
						car.setQuantity(newQuantity);
						success = true;
						break;
					}
					default:
						cout<<"Invalid choice! Please select 1, 2, or 3.\n";
						break;
				}
			}
			saveToFile();
			cout<<"Updated successful!\n";
			return;
		}
	}
	cout << "The car was not found!"<< endl;
}
void CarManager::deleteCar() {
	if (checkCarListEmpty()) {
		return;
	}
	string carID = inputcheckCarID();
	auto it = carList.begin();
	while(it !=carList.end()) {
		if(it->getCarID() == carID) {
			char confirm;
			cout<<"Are you sure you want to remove the car(Y/N)?\n";
			cin>>confirm;
			if(confirm == 'y'|| confirm == 'Y') {
				carList.erase(it);
				saveToFile();
				cout<<"Deleted successful!\n";
				return;
			} else {
				cout<<"The delete order has been canceled.\n";
				return;
			}
		}
		it++;
	}
	cout << "The car was not found!"<< endl;
}
void CarManager::searchCar() {
	
	if(carList.empty()) {
		cout<<"The list is empty. Nothing to search!"<<endl;
		return;
	}
	cin.clear();
	cin.ignore(1000, '\n');
	
	int choice;
	cout<<"Please select your search type\n";
	cout<<"1. Search by CarID\n";
	cout<<"2. Search by Brand\n";
	cout<<"Choice: ";

	if (!(cin>>choice)) {
		cout<<"Please enter a number"<<endl;
		cin.clear();
		cin.ignore(1000,'\n');
		return;
	}

	cin.ignore(1000, '\n');

	switch(choice) {
		case 1: {
			// Exact match search by car ID.
			string carID = inputcheckCarID();
			bool found = false;
			for(const auto& car : carList) {
				if(car.getCarID() == carID) {
					car.showInfor();
					found = true;
					break;
				}
			}
			if(!found) cout<<"The car was not found!"<< endl;
			break;
		}
		case 2: {
			// Brand search can return multiple cars.
			string brandName;
			auto normalizeLower = [](string text) {
				for (char& ch : text) {
					ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
				}
				return text;
			};

			cout<<"Enter the brand you want to search: ";
			if (!getline(cin, brandName)) {
				cin.clear();
				cin.ignore(1000, '\n');
				cout << "Input error! Please try again.\n";
				break;
			}
			bool found = false;
			string normalizedInputBrand = normalizeLower(brandName);
			for(const auto& car : carList) {
				if(normalizeLower(car.getBrand()) == normalizedInputBrand) {
					car.showInfor();
					found = true;
				}
			}
			cout<<"\n";
			if(!found) cout<<"The car was not found!";
			break;
		}
		default:
			cout<<"\n";
			cout<<"Invalid choice! Please select 1, 2.\n";
			break;
	}
}

void CarManager::sortCarsByDailyRate() {
	if (carList.empty()) {
		cout << "The parking lot is empty, nothing to arrange!\n";
		return;
	}
	// Sort by daily rate in ascending order to compare rental cost more easily.
	sort(carList.begin(), carList.end(), [](const Car& a, const Car& b) {
		return a.getDailyRate() < b.getDailyRate();
	});
	cout << "The list of vehicles has been sorted in ascending order of Daily Rate.\n";
	saveToFile();

	showAllCars();
}
void CarManager::sortCarsByCarID() {
	if (checkCarListEmpty()) {
		cout << "The parking lot is empty, nothing to arrange!\n";
		return;
	}
	// Sort by car ID for stable and predictable listing order.
	sort(carList.begin(), carList.end(), [](const Car& a, const Car& b) {
		return a.getCarID() < b.getCarID();
	});
	cout << "The list of vehicles has been sorted in ascending order of Car ID.\n";
	saveToFile();

	showAllCars();
}
void CarManager::showAllCars() {
	if (checkCarListEmpty()) {
		cout << "The parking lot is empty, nothing to arrange!\n";
		return;
	}

	cout <<"\nLIST OF ALL VEHICLES\n";
	cout << left << setw(10) << "CarID"
	     << setw(15) << "Brand"
	     << setw(15) << "Model"
	     << setw(12) << "Price($)"
	     << setw(15) << "Daily Rate($)"
	     << "Quantity" << endl;
	cout<<string(75, '-')<<endl;

	for (const auto& car : carList) {
		cout << left << setw(10) << car.getCarID()
		     << setw(15) << car.getBrand()
		     << setw(15) << car.getModel()
		     << setw(12) << fixed << setprecision(2) << car.getPrice()
		     << setw(15) << car.getDailyRate()
		     << car.getQuantity() << endl;
	}
}