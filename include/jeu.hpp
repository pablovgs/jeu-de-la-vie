#ifndef JEU_HPP
#define JEU_HPP

#include <vector>
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

class Jeu
{
private:
    string fileName;
public:
    Jeu(){}
    ~Jeu(){}

    string getFileName(){return fileName;}

    void setFileName(string n_filename){fileName=n_filename;}

    vector<int> getGridSize();
};

vector<int> Jeu::getGridSize(){
    ifstream fichier(fileName);
    vector<int> gridSize;

    if (!fichier.is_open()){
        cerr << "Erreure a l'ouverture du fichier" << endl;
        gridSize.push_back(-1);
    }else{
        int ligne, colone;

        if (fichier >> ligne >> colone){
        }else{
            cerr << "Le fichier contient moins de 2 mots" << endl;
        }
        
        gridSize.push_back(ligne);
        gridSize.push_back(colone);
    }
    return gridSize;
}

#endif