#pragma once
#include <string>
#include <vector>

class NeuralNetwork
{
public:
	class Layer {
	private:
		int n_nodes;
		int n_inputs;
	public:
		std::vector<std::vector<float>> weightsArray;
		std::vector<float> biasesArray;
		std::vector<float> nodeArray;


		// Initalizes the arrays for the layer
		Layer(int n_inputs, int n_nodes);

		// This Excutes the dot prodect functions or the weighted sum function on each node
		void Forward(std::vector<float> inputArray);

		void Activation();

		void SetParameters(std::vector<std::vector<float>> weightsArray, std::vector<float> biasesArray);

		void NumberOfNodes() const;



	};
	NeuralNetwork(std::vector<int>& shape);
	std::vector<float> Brain(std::vector<float> inputs);

	void LoadParameters(std::string filePath);

	void StoreParameters(std::string filePath);

	void giveRandomValues();


private:
	std::vector<Layer> layers;
	std::vector<int> networkShape;
};



