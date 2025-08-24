#pragma once
#include "iostream"
#include "vector"

#include "Setting.h"

namespace ALGO
{

	inline std::vector<int> MeanShift(
		std::vector<std::vector<int>>& PosSet,
		std::vector<int> initPoint,
		float bandwidth,
		int max_iteration,
		float tolerance)
	{

		auto Distance = [](int x1, int y1, int x2, int y2) //this is a lambda, u can't writ the type of lambda out because the type is hidden
			{
				return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
			};

		int px = initPoint[0];
		int py = initPoint[1];

		for (int iter = 0; iter < max_iteration; iter++)
		{
			float sum_x = 0, sum_y = 0;
			int count = 0;

			for (auto& point : PosSet)
			{
				if (Distance(px, py, point[0], point[1]) <= bandwidth * bandwidth)
				{
					sum_x += point[0];
					sum_y += point[1];

					count++;
				}
			}

			if (count == 0) break;

			float new_px = sum_x / count;
			float new_py = sum_y / count;

			if (Distance(new_px, new_py, px, py) <= tolerance * tolerance) break;

			px = new_px;
			py = new_py;


		}

		return  { (int)px,(int)py };

	}

	//this one work for any type of 2D vector
	template <typename T>
	bool Matrik_Size_Same(T mat_a, T mat_b)
	{
		if (mat_a.size() == mat_b.size() && mat_a[0].size() == mat_b[0].size())
		{
			return true;
		}
		else return false;
	}

	template <typename T>
	std::vector<std::vector<T>> Matrik_Transpose(std::vector<std::vector<T>> mat)
	{
		if (mat.empty() || mat[0].empty()) return {};  // Handle empty matrix

		std::vector<std::vector<T>> _buffer(mat[0].size(), std::vector<T>(mat.size()));


		for (int i = 0; i < mat.size(); i++) // original row
		{
			for (int o = 0; o < mat[0].size(); o++) // original column
			{
				_buffer[o][i] = mat[i][o]; // correct indexing: transposed[o][i]

			}
		}

		return _buffer;
	}

	template <typename T>
	std::vector<std::vector<T>> Matrik_1D_2D(std::vector<T> mat)
	{
		std::vector<std::vector<T>> _buffer(1, std::vector<T>(mat.size()));
		for (int i = 0; i < mat.size(); i++)
		{
			_buffer[0][i] = mat[i];
		}

		return _buffer;
	}

	template <typename T>
	std::vector<std::vector<T>> Mat_Addition(std::vector<std::vector<T>>& matA, std::vector<std::vector<T>>& matB)
	{
		std::vector<std::vector<T>> _buffer;
		if (matA.size() == matB.size() && matA[0].size() == matB[0].size())
		{
			_buffer.resize(matA.size(), std::vector<T>(matA[0].size()));
			for (int i = 0; i < matA.size(); i++)
			{
				for (int o = 0; o < matA[i].size(); o++)
				{
					_buffer[i][o] = matA[i][o] + matB[i][o];
				}
			}
			return _buffer;
		}
		else { return _buffer; }
	}

	template<typename T>
	std::vector<std::vector<T>> Mat_Dot_Product(std::vector<std::vector<T>> matA, std::vector<std::vector<T>> matB)
	{
		std::vector<std::vector<T>> _buffer;
		if (matA[0].size() == matB.size())
		{
			_buffer.resize(matA.size(), std::vector<T>(matB[0].size()));
			//here's come the critical part
			for (int i = 0; i < _buffer.size(); i++)	//each row
			{
				for (int o = 0; o < _buffer[0].size(); o++)	//each row
				{
					for (int p = 0; p < matA[i].size(); p++)
					{
						_buffer[i][o] += matA[i][p] * matB[p][o];
					}
				}
			}

			return _buffer;
		}
		else { return _buffer; }
	}

	template<typename T>
	std::vector<std::vector<float>> Sigmoid(std::vector<std::vector<T>> matA)
	{
		std::vector<std::vector<float>> _buffer(matA.size(), std::vector<T>(matA[0].size()));
		for (int i = 0; i < _buffer.size(); i++)
		{
			for (int o = 0; o < _buffer[i].size(); o++)
			{
				_buffer[i][o] = 1 / (1 + std::exp(-matA[i][o]));
			}
		}
		return _buffer;
	}
}