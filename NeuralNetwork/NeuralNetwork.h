#pragma once
class NeuralNetwork
{
public:
	class Layer {
	private:
		int n_nodes;
		int n_inputs;
	public:
		float** weightsArray;
		float* biasesArray;
		float* nodeArray;


		// Initalizes the arrays for the layer
		Layer(int n_inputs, int n_nodes);

		// This Excutes the dot prodect functions or the weighted sum function on each node
		void Forward(float* inputArray);

		void Activation();



	};
	NeuralNetwork(int* shape);
	float* Brain(float* inputs);

	
private:
	Layer** layers;
	int* networkShape; 
};



