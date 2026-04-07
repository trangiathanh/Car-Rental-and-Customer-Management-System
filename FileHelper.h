#ifndef FILEHELPER_H
#define FILEHELPER_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "Car.h"

using namespace std;
class FileIOException : public std::runtime_error {
	public:
		FileIOException(const string& msg) : runtime_error(msg) {}
};

class FileHelper {
	private:
		static const string FILENAME;
	public:
		void save(const vector<Car>& cars) const;

		vector<Car> load() const;
};

#endif