#include "FileHelper.h"
#include "Car.h"

using namespace std;

const string FileHelper::FILENAME = "Car_data.txt";

void FileHelper::save(const vector<Car>& cars) const {
	ofstream file(FILENAME);
	if (!file.is_open()) {
		throw FileIOException("Could not open file for writing: " + FILENAME);
	}
	// Write each car as one CSV line using Car::toFileString() field order.
	for (const auto& c : cars) {
		file << c.toFileString() << "\n";
	}
	file.close();
}

vector<Car> FileHelper::load() const {
	vector<Car> loadedCars;
	ifstream file(FILENAME);

	if (!file.is_open()) {
		// If the data file does not exist yet, return an empty list.
		return loadedCars;
	}

	string line;
	while (getline(file, line)) {
		stringstream ss(line);
		string segment;
		vector<string> seglist;

		// Split a CSV row into individual fields.
		while (getline(ss, segment, ',')) {
			seglist.push_back(segment);
		}

		if (seglist.size() == 6) {
			try {
				// Convert numeric fields from text before constructing a Car object.
				double price = stod(seglist[3]);
				double dailyRate = stod(seglist[4]);
				int quantity = stoi(seglist[5]);
				loadedCars.emplace_back(seglist[0], seglist[1], seglist[2], price, dailyRate, quantity);
			} catch (const exception& e) {
				throw FileIOException("Data format error on line: " + line);
			}
		}
	}
	file.close();
	return loadedCars;
}