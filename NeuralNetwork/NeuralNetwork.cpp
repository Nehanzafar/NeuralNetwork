#include "DB.h"
#include "NeuralNetwork.h"
#include <format>
#include <iostream>
#include <random>

#pragma once

NeuralNetwork::NeuralNetwork(std::vector<int>& shape)
{
	this->networkShape = shape;


	if (networkShape.size() < 2) {
		throw std::invalid_argument("network shape must contain at least two layer sizes");
	}

	layers.reserve(networkShape.size() - 1);
	for (size_t i = 0; i + 1 < networkShape.size(); ++i) {
		layers.emplace_back(networkShape[i], networkShape[i + 1]);
	}
}


// Initalizes the arrays for the layer
NeuralNetwork::Layer::Layer(int n_inputs, int n_nodes)
{

	this->n_nodes = n_nodes;
	this->n_inputs = n_inputs;

	// This array contains all the weights for the indivual nodes
	weightsArray.reserve(n_nodes);
	for (auto& row : weightsArray) {
		row.reserve(n_inputs);
	}

	// These are the b iases and node array
	biasesArray.reserve(n_nodes);
	nodeArray.reserve(n_nodes);

}

// This Excutes the dot prodect functions or the weighted sum function on each node
void NeuralNetwork::Layer::Forward(std::vector<float> inputArray) {
	nodeArray.clear();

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


std::vector<float> NeuralNetwork::Brain(std::vector<float> inputs) {
	for (int i = 0; i < networkShape.size() - 1; i++) {
		if (i == 0) {
			layers[i].Forward(inputs);
			layers[i].Activation();
		}
		else if (i == networkShape.size() - 1) {
			layers[i].Forward(layers[i - 1].nodeArray);
		}
		else {
			layers[i].Forward(layers[i].nodeArray);
			layers[i].Activation();
		}

	}
	return layers[networkShape.size() - 1].nodeArray;
}

void NeuralNetwork::Layer::SetParameters(std::vector<std::vector<float>> weightsArray, std::vector<float> biasesArray) {
	for (int i = 0; i < n_nodes;i++) {
		for (int j = 0; j < n_inputs; j++) {
			this->weightsArray[i][j] = weightsArray[i][j];
		}
	}

	for (int i = 0; i < n_nodes; i++) {
		this->biasesArray[i] = biasesArray[i];
	}
}

void NeuralNetwork::Layer::NumberOfNodes() const {
	std::cout << "Number Of Nodes: " << n_nodes << std::endl;
}

void NeuralNetwork::LoadParameters(std::string filePath)
{
	DB parameters(filePath);
	parameters.outputFile();
}

void NeuralNetwork::StoreParameters(std::string filePath)
{
	DB parameters(filePath);

	parameters.emptyFile();
	int iter = 0;
	for (Layer layer : layers) {
		//parameters.WriteToFile(std::format("Biases_L^{}", iter), layer.biasesArray);


		int iter2 = 0;
		for (size_t i = 0; i < layer.weightsArray.size(); i++) {
			parameters.WriteToFile(std::format("Weights_L^{}_N^{}", iter, iter2), layer.weightsArray[i]);
			iter2++;
			for (auto& wieghts : layer.weightsArray[i]) {
				std::cout << wieghts << " ";
			}
		}
		iter++;


	}

}

void NeuralNetwork::giveRandomValues() {
	static std::mt19937 gen(std::random_device{}());
	static std::uniform_real_distribution<double> dist(-1.0, 1.0);

	for (auto& layer : layers) {

		for (auto& b : layer.biasesArray) {
			b = dist(gen);
		}

		for (auto& row : layer.weightsArray) {
			for (auto& w : row) {
				w = dist(gen);
			}
		}
	}
}