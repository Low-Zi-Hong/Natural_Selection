// NaturalSelection.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <CImg.h>
#include <string>
using namespace cimg_library;

#include "Creature/Creature.h"

int main()
{
    std::cout << "Hello World!\n";

    std::vector<std::vector<float>> mat_a = { {1,4} ,{-2,-3} };
    DEBUG::printMatrix(ALGO::Mat_Dot_Product(mat_a,mat_a));

    //Create and Initialise Creatures

    //debug
    CREATURE::creature creature_debug;
    creature_debug.Rn_init();
    DEBUG::printMatrix(creature_debug.net1.neuron_array);

    for (int i = 0; i < creature_debug.net1.bias_mat_list.size(); i++)
    {
        DEBUG::printMatrix(creature_debug.net1.bias_mat_list[i]);
    }

    for (int i = 0; i < creature_debug.net1.weight_mat_list.size(); i++)
    {
        DEBUG::printMatrix(creature_debug.net1.weight_mat_list[i]);
    }

    //debug too
    std::vector<std::vector<float>> matA = { {1,2},{1,2},{1,2} };
    std::vector<std::vector<float>> matB = { {1,2,3},{1,2,3} };
    DEBUG::printMatrix(ALGO::Sigmoid(matA));


    //Create Canvas
    //actually no code here lol, but later if generate pic should using this
    CImg<unsigned char> img(Canvas_x, Canvas_y, 1, 3, 255);



    //initialise Creatures
    std::vector<CREATURE::creature> Creature_list;
    Creature_list.resize(Creature_Number, CREATURE::creature());    //create creature

    for (int i = 0; i < Creature_list.size(); i++) //assign random value to the creature
    {
        Creature_list[i].Rn_init();

        //debug
        std::cout << Creature_list[i].position[0] << "\t";
        std::cout << Creature_list[i].position[1] << "\t";
        //DEBUG::printMatrix(Creature_list[i].net1.bias_mat_list[1]);
    }
    std::vector<std::vector<int>> food_list;
    food_list.resize(100, { 0,0 });

    for (int gen = 0; gen < generation; gen ++) //for each generation
    {
        //initiate the canvas
        //generate food

        food_list.empty();
        for (int i = 0; i < food_list.size(); i++)
        {
            std::random_device rd;
            std::mt19937 gen(rd());

            std::uniform_int_distribution<> distrubx(0, Canvas_x);
            std::uniform_int_distribution<> distruby(0, Canvas_y);

            food_list[i] = {distrubx(gen) , distruby(gen)};
        }

        //ramdomise creature position
        for (int i = 0; i < Creature_list.size(); i++)
        {
            std::random_device rd;
            std::mt19937 gen(rd());

            std::uniform_int_distribution<> distrubx(0, Canvas_x);
            std::uniform_int_distribution<> distruby(0, Canvas_x);

            Creature_list[i].position = { distrubx(gen) , distruby(gen) };
            if(Creature_list[i].energy > 0) Creature_list[i].age = Creature_Init_Age;
        }


        for (int lit = 0; lit < literation; lit++) //for each literation
        {

            //preprocess Input

            //Major Creature average Point //Using mean shift
            std::vector<std::vector<int>> PosListOfCre;
            for (auto& cre : Creature_list)
            {
                PosListOfCre.push_back(cre.position);
            }
            std::vector<int> averagePointOfCre = ALGO::MeanShift(PosListOfCre, Creature_list[0].position, 20,100,1e-3);
            //DEBUG::print_vector_int_coor(averagePointOfCre);


            for (int cre = 0; cre < Creature_list.size(); cre++)//for each creature
            {
                if (Creature_list[cre].energy <= 0) Creature_list[cre].age = 0;
                if(Creature_list[cre].age > 0)
                {
                    CREATURE::creature& current_creature = Creature_list[cre];

                    current_creature.age -= 1;

                    //calculate input parameters

                    //Distance to the wall
                    float DistanceWall_x = (float)(current_creature.position[0] - (Canvas_x / 2)) / (Canvas_x / 2);
                    float DistanceWall_y = (float)(current_creature.position[1] - (Canvas_y / 2)) / (Canvas_y / 2);

                    //Distance to the cloest food
                    //find the cloest food first
                    auto Distance = [](std::vector<int> p1, std::vector<int> p2) {
                        return (float)(sqrt((p1[0] - p2[0]) * (p1[0] - p2[0]) + (p1[1] - p2[1]) * (p1[1] - p2[1])));
                        };
                    float currentDis = NULL;
                    std::vector<int> foodcoor;
                    for (auto& food : food_list)
                    {
                        if (Distance(food, current_creature.position) < currentDis || currentDis == NULL)
                        {
                            currentDis = Distance(food, current_creature.position);
                            foodcoor = food;
                        }
                    }

                    float DistanceFood_x = (float)(foodcoor[0] - current_creature.position[0]) / Canvas_x;
                    float DistanceFood_y = (float)(foodcoor[1] - current_creature.position[1]) / Canvas_y;


                    //Major Creature Direction
                    float MajorCreature_x = (float)(averagePointOfCre[0] - current_creature.position[0]) / Canvas_x;
                    float MajorCreature_y = (float)(averagePointOfCre[1] - current_creature.position[1]) / Canvas_y;


                    //Energy Value
                    float EnergyValue = (float)(current_creature.energy) / Creature_Init_Energy;

                    //Life Time
                    float LifeTime = (float)(current_creature.age) / Creature_Init_Age;




                    //generate output parameters
                    current_creature.n_input = { { DistanceWall_x,DistanceWall_y,DistanceFood_x,DistanceFood_y,MajorCreature_x,MajorCreature_y,EnergyValue,LifeTime } };
                    //DEBUG::printMatrix (current_creature.n_input);
                    current_creature.generate_output();
                    //DEBUG::printMatrix(current_creature.n_output_1);

                    //get highest output
                    int highest_index = 0;
                    float highest = NULL;
                    for (int i = 0; i < current_creature.n_output.size(); i++)
                    {
                        if (highest < current_creature.n_output[i][0] || highest == NULL)
                        {
                            highest_index = i;
                            highest = current_creature.n_output[i][0];
                        }
                    }

                    //perform output
                    //stay x1
                    if (highest_index == 0)
                    {
                        highest_index = 1;
                        //continue;
                    }

                    //move x4
                    if (highest_index == 1) current_creature.position[0] += 1;
                    else if (highest_index == 2) current_creature.position[0] -= 1;
                    else if (highest_index == 3) current_creature.position[1] += 1;
                    else if (highest_index == 4) current_creature.position[1] -= 1;

                    //kill x4
                    if (highest_index == 1) food_list = current_creature.kill_creature(food_list,Creature_list, { current_creature.position[0] + 1, current_creature.position[1] });
                    else if (highest_index == 2) food_list = current_creature.kill_creature(food_list, Creature_list, { current_creature.position[0] - 1, current_creature.position[1] });
                    else if (highest_index == 3) food_list = current_creature.kill_creature(food_list, Creature_list, { current_creature.position[0], current_creature.position[1] + 1 });
                    else if (highest_index == 4) food_list = current_creature.kill_creature(food_list, Creature_list, { current_creature.position[0], current_creature.position[1] - 1 });

                    if (current_creature.position[0] > Canvas_x) current_creature.position[0] = 0;
                    if (current_creature.position[0] < 0) current_creature.position[0] = Canvas_x;
                    if (current_creature.position[1] > Canvas_y) current_creature.position[1] = 0;
                    if (current_creature.position[1] < 0) current_creature.position[1] = Canvas_x;

                    //reproduce x1
                    // leave empty first
                    
                    //skin color x1
                    current_creature.color = current_creature.n_output[current_creature.n_output.size() - 1][0] * 255;


                    //check if creature is sitting on a food if yes eat it and add energy (this can be process paralising later)
                    for (int i = 0; i < food_list.size(); i++)
                    {
                        if (current_creature.position == food_list[i])
                        {
                            //debug
                           // DEBUG::print_vector_int_coor(food_list[i]);
                           // std::cout << std::endl;
                           // DEBUG::print_vector_int_coor(current_creature.position);
                           // std::cout << std::endl;

                            //add energy
                            current_creature.energy += Energy_Provide_by_Food;
                            food_list.erase(food_list.begin() + i);
                            //std::cout << "food is eaten" << current_creature.energy << "\n";


                        }
                    }

                }



            }//end of processing each creature

            img.fill(255);
            //generate image for each generation
            //creature
            int ccount = 0;
            int ind = 0;
            for (int i = 0; i < Creature_list.size(); i++)
            {
                
                if (Creature_list[i].age > 0)
                {
                    img.draw_point(static_cast<int>(Creature_list[i].position[0]), static_cast<int>(Creature_list[i].position[1]), CImg<unsigned char>::vector(0, 0, Creature_list[i].color).data(),
                        1);
                    ccount++;
                    ind = i;
                }
            }

            //foodstd::
            for (int i = 0; i < food_list.size(); i++)
            {
                img.draw_point(static_cast<int>(food_list[i][0]), static_cast<int>(food_list[i][1]), CImg<unsigned char>::vector(256,0,0).data(),
                    1);
                //std::cout << "draw";
            }

            std::string _file_path = "C:/Users/lozho/OneDrive/Desktop/cpp/NaturalSelection/NaturalSelection/Images";
            img.save((_file_path + "/img_" + std::to_string(gen) +"_" + std::to_string(lit) + ".png").c_str());
            img.fill(255);

            std::cout << "literation " << lit << " : Creature count- " << ccount << " Energy: " << Creature_list[ind].energy << std::endl;

        }//end of processing each literation

        std::cout << "\n\n\n";


    }//end of processing each generation
    



}




// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
