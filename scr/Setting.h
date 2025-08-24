#pragma once

#define Canvas_x	100
#define Canvas_y	100

#define generation	10
#define literation	100

#define Creature_Number					100
#define Creature_Init_Age				100
#define Creature_Init_Energy			100
#define Initial_Food_count				100

#define Creature_NeuralNet_HiddenLayer	{10,20,10}
#define Creature_NeuralNet_InputSize	8 + 1
#define Creature_NeuralNet_OutputSize	6 + 1
//here plus 1 because index start with 0


#define Energy_Provide_by_Food			10
#define Energy_Needed_to_Reproduce		20
#define Energy_Needed_to_Move			5
