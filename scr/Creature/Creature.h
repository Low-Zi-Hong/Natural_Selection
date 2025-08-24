#pragma once
#include <vector>
#include <iostream>
#include <random>

#include "Setting.h"
#include "Algo/Algo.h"

namespace DEBUG
{
	void printMatrix(std::vector<std::vector<float>> matrix)
	{
		for (int i = 0; i < matrix.size(); i++)
		{
			for (int o = 0; o < matrix[i].size(); o++)
			{
				std::cout << matrix[i][o] << " ";
			}
			std::cout << "\n";
		}
		std::cout << "\n \n \n" << std::endl;
	}

	void print_int_list(std::vector<int> list)
	{
		for (int i = 0; i < list.size(); i++)
		{
			std::cout << list[i] << "\t";
		}
		std::cout << std::endl;
	}

	void print_float_list(std::vector<float> list)
	{
		for (int i = 0; i < list.size(); i++)
		{
			std::cout << list[i] << "\t";
		}
		std::cout << std::endl;
	}

	void print_vector_int_coor(std::vector<int> coor)
	{
		std::cout << coor[0] << " " << coor[1] << "\t";
	}
}

namespace NNET {

	class neuralnet {
	public:

		int id = 1;

		//private:

		std::vector<int> hidden_layer_array = Creature_NeuralNet_HiddenLayer;

		//array of neuron
		std::vector<std::vector<float>> neuron_array;	//noted that due to irregular shape of the neuron matrix, 
		//we can't fit it into one matrix, instead this will be an array

		//list of weight matrix (2D) and bias matrix (2D)
		std::vector<	std::vector<std::vector<float>>	> weight_mat_list;
		std::vector<	std::vector<std::vector<float>>	> bias_mat_list;

#define zero_vec std::vector<float>(1)

		neuralnet()
		{
			//init the neuron array
			neuron_array.resize(hidden_layer_array.size() + 2, zero_vec);
			neuron_array[0].resize(Creature_NeuralNet_InputSize-1, 0.0f);		//input layer
			for (int i = 1; i < neuron_array.size()-1; i++)					//hidden layer
			{
				(neuron_array[i]).resize(hidden_layer_array[i - 1], 0);
			}
			neuron_array[neuron_array.size() - 1].resize(Creature_NeuralNet_OutputSize-1, 0);	//output layer

			int num_of_weight_bias_matrix = hidden_layer_array.size() + 1; //each hidden layer one plus one for output layer

			//init the weight matrix
			weight_mat_list.resize(num_of_weight_bias_matrix); //init the total num of weight mat
			for (int i = 1; i < num_of_weight_bias_matrix; i++)	//for each matrix but exclude the output mat
			{
				weight_mat_list[i - 1].resize(hidden_layer_array[i - 1], std::vector<float>(neuron_array[i - 1])); //define row and column of each weight mat
			}
			weight_mat_list[num_of_weight_bias_matrix - 1].resize(Creature_NeuralNet_OutputSize -1, std::vector<float>(neuron_array[neuron_array.size() - 2].size(), 0)); //output layer

			//init the bias matrix
			bias_mat_list.resize(num_of_weight_bias_matrix);
			for (int i = 1; i < num_of_weight_bias_matrix + 1 - 1; i++)
			{
				bias_mat_list[i - 1].resize(neuron_array[i].size(), zero_vec);
			}
			bias_mat_list[num_of_weight_bias_matrix - 1].resize(Creature_NeuralNet_OutputSize -1, zero_vec);

		}


		int rn_init()
		{
			//randomly init weight matrix and bias matrix
			// 0 < weight < 1
			// 0 < bias < 1

			for (int i = 0; i < weight_mat_list.size(); i++)
			{
				for (int o = 0; o < weight_mat_list[i].size(); o++)
				{
					for (int p = 0; p < weight_mat_list[i][o].size(); p++)
					{
						weight_mat_list[i][o][p] = ((float)(std::rand()) / (float)(RAND_MAX))-0.5f;
					}
				}
			}

			for (int i = 0; i < bias_mat_list.size(); i++)
			{
				for (int o = 0; o < bias_mat_list[i].size(); o++)
				{
					for (int p = 0; p < bias_mat_list[i][o].size(); p++)
					{
						bias_mat_list[i][o][p] = ((float)(std::rand()) / (float)(RAND_MAX))-0.5f;
					}
				}
			}

			return 1;
		}

		void feed_propagation()
		{
			for (int i = 1; i < neuron_array.size(); i++)
			{
				// Step 1: Convert 1D neuron array to 2D matrix
				auto neuron_matrix = ALGO::Matrik_1D_2D(neuron_array[i - 1]);

				// Step 2: Transpose the neuron matrix
				auto transposed = ALGO::Matrik_Transpose(neuron_matrix);

				// Step 3: Multiply weights with transposed neuron matrix
				auto weighted_sum = ALGO::Mat_Dot_Product(weight_mat_list[i - 1], transposed);

				// Step 4: Add bias
				auto layer_input = ALGO::Mat_Addition(weighted_sum, bias_mat_list[i - 1]);

				// Debug print
				//DEBUG::printMatrix(neuron_matrix);				
				//std::cout << "\n";
				//DEBUG::printMatrix(transposed);
				//std::cout << "\n";
				//DEBUG::printMatrix(weight_mat_list[i - 1]);
				//std::cout << "\n";
				//DEBUG::printMatrix(weighted_sum);
				//std::cout << "\n";
				//DEBUG::printMatrix(layer_input);
				//std::cout << "\n";

				auto Sigmoid_function = ALGO::Sigmoid(layer_input);

				for (int o = 0; o < neuron_array[i].size(); o++)
				{
					neuron_array[i][o] = Sigmoid_function[o][0];
				}

				//neuron_array[i] = ALGO::Sigmoid(_buffer_layer);
			}


		}

	};

}




namespace CREATURE {

	class creature {
	public:

		//int id;
		int age;	//life time
		int energy;
		float color;
		std::vector<int> position;
		NNET::neuralnet net1;
		NNET::neuralnet net2;
		
		creature()
		{
			//id		= _id;
			color = 255;
			age		= Creature_Init_Age;
			energy	= Creature_Init_Energy;
			position = { 0,0 };
			init();
		}

		int Rn_init()
		{
			std::random_device rd;
			std::mt19937 gen(rd());

			std::uniform_int_distribution<> distrubx(0, Canvas_x);
			std::uniform_int_distribution<> distruby(0, Canvas_x);

			position = { distrubx(gen) , distruby(gen) };
			net1.rn_init();
			net2.rn_init();

			return 0;
		}

		std::vector<std::vector<float>> n_input;
		std::vector<std::vector<float>> n_output;

		std::vector<std::vector<float>> n_output_1;
		std::vector<std::vector<float>> n_output_2;

		void init()
		{
			n_input.resize(Creature_NeuralNet_InputSize - 1);
			n_output.resize(Creature_NeuralNet_OutputSize - 1, std::vector<float>(1));
			n_output_1.resize(Creature_NeuralNet_OutputSize - 1);
			n_output_2.resize(Creature_NeuralNet_OutputSize - 1);

		}

		void generate_output()
		{
			net1.neuron_array[0] = n_input[0];
			net2.neuron_array[0] = n_input[0];

			net1.feed_propagation();
			net2.feed_propagation();

			n_output_1 = ALGO::Matrik_1D_2D( net1.neuron_array[net1.neuron_array.size() - 1]);
			n_output_2 = ALGO::Matrik_1D_2D(net2.neuron_array[net2.neuron_array.size() - 1]);

			for (int i = 0; i < n_output.size(); i++)
			{
				if (n_output_1[0][i] < n_output_2[0][i])
				{
					n_output[i][0] = n_output_2[0][i];
				}
				else
				{
					n_output[i][0] = n_output_1[0][i];
				}
			}
		}

		std::vector<std::vector<int>> kill_creature(std::vector<std::vector<int>>& foodlist, std::vector<CREATURE::creature>& Creature_list , std::vector<int> pos)
		{
			std::vector<std::vector<int>> food_list = foodlist;


			for (int i = 0; i < Creature_list.size(); i++)
			{
				if (Creature_list[i].position == pos && Creature_list[i].age > 0)
				{
					Creature_list[i].age = 0;
					food_list.push_back(pos);
					energy -= 5;
				}
			}

			return food_list;
		}

	};

}
