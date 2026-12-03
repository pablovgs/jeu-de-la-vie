#ifndef GAME_HPP
#define GAME_HPP

#include <vector>
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

class Game
{
private:
    string fileName;
public:
    Game(){}
    ~Game(){}

    string getFileName(){return fileName;}

    void setFileName(string newFileName){fileName=newFileName;}

    vector<int> getGridSize();
};

vector<int> Game::getGridSize(){
    ifstream file(fileName);
    vector<int> gridSize;

    if (!file.is_open()){
        cerr << "Error opening file" << endl;
        gridSize.push_back(-1);
    }else{
        int rows, cols;

        if (file >> rows >> cols){
        }else{
            cerr << "File contains fewer than 2 values" << endl;
        }
        
        gridSize.push_back(rows);
        gridSize.push_back(cols);
    }
    return gridSize;
}

#endif
