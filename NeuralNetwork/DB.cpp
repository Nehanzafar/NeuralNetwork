#include "DB.h"
#include <fstream>
#include <sstream>

DB::DB(std::string filePath)
{
	this->filePath = filePath;
	std::ifstream myFile(filePath);

	if (!myFile) {
		std::cout << "Created new file: " << filePath << std::endl;
		std::ofstream newFile(filePath);
		newFile.close();
	}
	myFile.close();
}

void DB::createHeader(std::string heading)
{
	std::ofstream db(filePath, std::ios::app);
	db << heading << ",";
}

void DB::createHeader(std::vector<std::string> header)
{
	std::ofstream db(filePath, std::ios::app);
	for (std::string heading : header) {
		db << heading << ",";
	}
}

std::vector<float> DB::getCol(int colNum)
{
	std::ifstream file(filePath);
	std::string line;

	// Read header
	std::getline(file, line);
	std::stringstream headerStream(line);

	std::string cell;
	int columnIndex = colNum;
	int currentIndex = 0;


	std::vector<float> result;

	// Read data rows
	while (std::getline(file, line)) {
		std::stringstream rowStream(line);

		currentIndex = 0;

		while (std::getline(rowStream, cell, ',')) {
			if (currentIndex == columnIndex) {
				result.push_back(std::stof(cell));
				break;
			}
			currentIndex++;
		}
	}

	return result;

}

std::vector<float> DB::getCol(std::string colName)
{

	std::ifstream file(filePath);
	std::string line;

	// Read header
	std::getline(file, line);
	std::stringstream headerStream(line);

	std::string cell;
	int columnIndex = -1;
	int currentIndex = 0;
	std::vector<float> result;
	while (std::getline(headerStream, cell, ',')) {
		if (cell == colName) {
			columnIndex = currentIndex;
			break;
		}
		currentIndex++;
	}

	// Read data rows
	while (std::getline(file, line)) {
		std::stringstream rowStream(line);

		currentIndex = 0;

		while (std::getline(rowStream, cell, ',')) {
			if (currentIndex == columnIndex) {
				result.push_back(std::stof(cell));
				break;
			}
			currentIndex++;
		}
	}

	return result;
}

void DB::WriteToFile(std::string colName, std::vector<float>& dataArray)
{
	std::ifstream inFile(filePath);

	std::vector<std::string> lines;
	std::string line;

	// Read file
	while (std::getline(inFile, line))
	{
		lines.push_back(line);
	}

	inFile.close();

	// If file is EMPTY
	if (lines.empty())
	{
		// Create header + first row structure
		lines.push_back(colName);  // header

		// If you want, you can also create empty rows or just skip
		for (size_t i = 0; i < dataArray.size(); i++)
		{
			lines.push_back(std::to_string(dataArray[i]));
		}
	}
	else
	{
		// Add column header
		lines[0] += "," + colName;

		// Add data safely
		size_t rowCount = lines.size() - 1;
		size_t dataCount = dataArray.size();

		size_t limit = std::min(rowCount, dataCount);

		for (size_t i = 0; i < limit; i++)
		{
			lines[i + 1] += "," + std::to_string(dataArray[i]);
		}

		// If dataArray is longer than file rows
		for (size_t i = limit; i < dataCount; i++)
		{
			lines.push_back("," + std::to_string(dataArray[i]));
		}
	}

	// Write back to file
	std::ofstream outFile(filePath);

	for (const auto& row : lines)
	{
		outFile << row << '\n';
	}

	outFile.close();
}

void DB::outputFile() {
	std::ifstream file(filePath);

	if (!file) {
		std::cout << "Error opening file\n";
	}

	std::string line;

	while (std::getline(file, line)) {
		std::cout << line << '\n';
	}

	file.close();
}

void DB::emptyFile() {
	std::ofstream file(filePath, std::ios::trunc);
	file.close();
}