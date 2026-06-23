#pragma once
#include <iostream>
#include <string>
#include <vector>

class DB
{
	std::string filePath;
public:
	DB(std::string filePath);
	void createHeader(std::string heading);
	void createHeader(std::vector<std::string> header);
	std::vector<float> getCol(int colNum);
	std::vector<float> getCol(std::string colName);
	void WriteToFile(std::string colName, std::vector<float>& dataArray);

	void outputFile();

	void emptyFile();

};

