#include "NeuralNetwork.h"
#include <vector>

int main() {
	// create a vector first
	std::vector<int> layers = { 2, 3, 1 };

	// pass the vector to the NeuralNetwork constructor
	NeuralNetwork nn(layers);

	nn.giveRandomValues();
	nn.StoreParameters("parameters.csv");
	nn.LoadParameters("parameters.csv");

	return 0;
}