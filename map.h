#pragma once
#include <stdlib.h>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <cstring>
#include "A.h"
#include <utility>
#include "HiveMind.h"
#include "Dijkstra.h"
#include <stack>
#include <thread>
using namespace std;

class Map
{
    private:
    char map[200][200];
    int Length, Width, stations_number, destinations_number;

    public:
    friend class HiveMind;
    void setLocation(char c, int x,  int y)
    {
        if(x < this->Width && y < this->Length)
        {
            map[y][x] = c;
        }
    }

    void setWidth( int val)
    {
        this->Width = val;
    }
    void setLength( int val)
    {
        this->Length = val;
    }

    char getLocation( int x,  int y)
    {
        return map[y][x];
    }

     int getLenght()
    {
        return this->Length;
    }

     int getWidth()
    {
        return this->Width;
    }
    void setStationNumber(int nr)
    {
        this->stations_number = nr;
    }
    int getChargingStationnumber()
    {
        return this->stations_number;
    }
    int getClientsNumbeer()
    {
        return this->destinations_number;
    }
    
    void getMap(char map[100][100])
    {
        for(int i = 0; i < Length; i++)
        {
            for(int j = 0; j < Width; j++)
            {
                map[i][j] = this->map[i][j];
            }
        }
    }

    void setDestinationsNumber(int number)
    {
        this->destinations_number = number;
    }
    
    void FloodAlgorythm(int x, int y, char v[200][200]) 
    {
        if (x < 0 || x >= this->Width || y < 0 || y >= this->Length)
        {
            return;

        }

        if (v[y][x] == '#' || v[y][x] == '0')
        {
            return;
        }

        v[y][x] = '0';

        FloodAlgorythm(x + 1, y, v);     
        FloodAlgorythm(x - 1, y, v);     
        FloodAlgorythm(x, y + 1, v);     
        FloodAlgorythm(x, y - 1, v);     
    
        FloodAlgorythm(x + 1, y + 1, v); 
        FloodAlgorythm(x - 1, y - 1, v);
        FloodAlgorythm(x + 1, y - 1, v);
        FloodAlgorythm(x - 1, y + 1, v);
    }
};