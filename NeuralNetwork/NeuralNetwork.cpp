#include "NeuralNetwork.h"

#pragma once

NeuralNetwork::NeuralNetwork(int* shape)
{
	this->networkShape = new int[sizeof(shape) / 4];
	for (int i = 0; i < sizeof(shape) / 4; i++) {
		this->networkShape[i] = shape[i];
	}


	for (int i = 0; i < (sizeof(networkShape) / 4); i++) {
		this->layers[i] = new Layer(networkShape[i], networkShape[i - 1]);
	}

}

// Initalizes the arrays for the layer
NeuralNetwork::Layer::Layer(int n_inputs, int n_nodes)
{

	this->n_nodes = n_nodes;
	this->n_inputs = n_inputs;

	// This array contains all the weights for the indivual nodes
	weightsArray = new float* [n_nodes];
	for (int i = 0; i < n_nodes; i++) {
		weightsArray[i] = new float[n_inputs];
	}

	// These are the b iases and node array
	biasesArray = new float[n_nodes];
	nodeArray = new float[n_nodes] {0};

}

// This Excutes the dot prodect functions or the weighted sum function on each node
void NeuralNetwork::Layer::Forward(float* inputArray) {
	nodeArray = new float[n_nodes] {0};

	for (int i = 0; i < n_nodes; i++) {
		//sum of weights times imput
		for (int j = 0; j < n_inputs; j++) {
			nodeArray[i] += weightsArray[i][j] * inputArray[j];
		}

		// add the bias
		nodeArray[i] += biasesArray[i];
	}
}

void NeuralNetwork::Layer::Activation() {
	for (int i = 0; i < n_nodes; i++) {
		if (nodeArray[i] < 0) {
			nodeArray[i] = 0;
		}
	}
}


float* NeuralNetwork::Brain(float* inputs) {
	for (int i = 0; i < (sizeof(networkShape) / 4) - 1; i++) {
		if (i == 0) {
			layers[i]->Forward(inputs);
			layers[i]->Activation();
		}
		else if (i == (sizeof(networkShape) / 4) - 1) {
			layers[i]->Forward(layers[i-1]->nodeArray);
		}
		else {
			layers[i]->Forward(layers[i]->nodeArray);
			layers[i]->Activation();
		}

	}
	return layers[(sizeof(networkShape) / 4) - 1]->nodeArray;
}

