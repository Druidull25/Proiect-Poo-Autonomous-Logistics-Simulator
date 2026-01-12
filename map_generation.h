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
#include "map.h"

class iMapGenerator
{
    public:
    virtual void PlaceHq( int x,  int y) = 0;
    virtual void PlaceWall( int x,  int y,  int Length, bool direction) = 0;
    virtual void PlaceClient( int x,  int y) = 0;
    virtual void PlaceRechargeStation( int x,  int y) = 0;
    virtual bool CheckValidity() = 0;

};

class MapBuilder : public iMapGenerator
{
    

    public:
    Map map;

    MapBuilder( int Length,  int Width)
    {
        map.setLength(Length);
        map.setWidth(Width);
        for(int i = 0; i < Length; i++)
        {
            for(int j = 0; j < Width; j++)
            {
                map.setLocation('.', j, i);
            }

        }
    }

    void PlaceHq( int x,  int y) override
    {
        map.setLocation('B', x, y );
    }

    void PlaceWall( int x,  int y,  int Length, bool direction) override
    {
        if(direction)
        {
            for(int i = 0; i < Length; i++)
            {
                if(map.getLocation(x, y + i) != '.' || map.getLenght() == i + y)
                {
                    break;
                }
                else
                {
                    map.setLocation('#', x, y + i);
                }
            }


        }
        else
        {
            for(int i = 0; i < Length; i++)
            {
                if(map.getLocation(x + i, y) != '.' || map.getWidth() == i + x)
                {
                    break;
                }
                else
                {
                    map.setLocation('#', x + i, y);
                }
            } 
        }


    }

    void PlaceClient( int x,  int y) override
    {
        map.setLocation('D', x, y );
    }

    void PlaceRechargeStation( int x,  int y) override
    {
        map.setLocation('S', x, y );
    }

    bool CheckValidity() override
    {
        const int x = map.getWidth(), y = map.getLenght();
        int xhq, yhq;
        char aux[200][200];

        for(int i = 0; i < y; i++)
        {
            for(int j = 0; j < x; j++)
            {
                aux[i][j] = map.getLocation(j, i);
                if(map.getLocation(j, i) == 'B')
                {
                    xhq = j;
                    yhq = i;
                }
            }
        }
        map.FloodAlgorythm(xhq, yhq, aux);

        for(int i = 0; i < y; i++)
        {
            for(int j = 0; j < x; j++)
            {
                if(aux[j][i] == 'D' || aux[j][i] == 'S')
                {
                    return 0;
                }
            }
        }

        return 1;
    }

    void getInstance(Map &aux)
    {
       
       aux.setLength(map.getLenght());
       aux.setWidth(map.getWidth());

       for(int i = 0; i < map.getLenght(); i++)
       {
            for(int j = 0; j < map.getWidth(); j++)
            {
                aux.setLocation(map.getLocation(j,i),j,i);
            }
       }

    }

};

class CityAssembler
{

    public:

    void assembleCity(Map &aux, int Length, int Width, int chargind_station_number, int clients_number)
    {
        bool ok = 0;
        do
        {
            srand(time(0));

            MapBuilder *builder = new MapBuilder(Length, Width);


            int auxX, auxY;

            for(int i = 0; i < Length; i++)
            {
                for(int j = 0; j < Width; j++)
                {
                    builder->map.setLocation('.', j, i);
                }
            }


            for(int i = 0; i < chargind_station_number - 1; i++)
            {
                do
                {
                    auxX = rand() % Width;
                    auxY = rand() % Length;

                } while (builder->map.getLocation(auxX, auxY) != '.');

                builder->PlaceRechargeStation(auxX, auxY);
            }

            if(builder->map.getLocation(builder->map.getWidth() / 2 + builder->map.getWidth() % 2, builder->map.getLenght() / 2 + builder->map.getLenght() % 2))
            {
                builder->PlaceRechargeStation(builder->map.getWidth() / 2 + builder->map.getWidth() % 2, builder->map.getLenght() / 2 + builder->map.getLenght() % 2);
            }

            do
            {
                auxX = rand() % Width;
                auxY = rand() % Length;

            } while (builder->map.getLocation(auxX, auxY) != '.');

            builder->PlaceHq(auxX, auxY);


            for(int i = 0; i < 8; i++)
            {
                builder->PlaceWall(rand() % Width, rand() % Length, 4, rand() % 2);
            }

            for(int i = 0 ; i < clients_number; i++)
            {
                do
                {
                    auxX = rand() % Width;
                    auxY = rand() % Length;

                }while(builder->map.getLocation(auxX, auxY) != '.');
            
                builder->PlaceClient(auxX, auxY);

            }


            ok = builder->CheckValidity();

            if(!ok)
            {
                delete builder;
            }
            else
            {
                builder->getInstance(aux);
            }

        }while(!ok);

    }

};

class MapLoader
{
    public:

    void LoadMap (Map &Map, string path)
    {
        ifstream fin;
        char aux[100];
        fin.open(path);
        try
        {
            
            if(!fin.is_open())
            {
                throw "File not found!";
            }
        }
        catch(const char *msg)
        {
            cout << msg << endl;
            fin.close();
            exit(1);

        }
        
        fin.getline(aux, 100);

        char *p = strtok(aux, " ");
        p = strtok(NULL, " ");

        Map.setWidth(atoi(p));
//      -------------------------
        fin.getline(aux, 100);

        p = strtok(aux, " ");
        p = strtok(NULL, " ");

        Map.setLength(atoi(p));
//      -------------------------

        for( int i = 0; i < Map.getLenght(); i++)
        {
            fin.getline(aux, 100);
            for( int j = 0; j < Map.getWidth(); j++)
            {
                Map.setLocation(aux[j], j, i);
            }
        }

        fin.close();
    }

    void outputData(string path, int profit, int deliveries, int lost_agents)
    {
        fstream fout;
        fout.open(path, ios::out);
        try
        {
            
            if(!fout.is_open())
            {
                throw "File not found!";
            }
        }
        catch(const char *msg)
        {
            cout << msg << endl;
            fout.close();
            exit(1);
        }

        fout << "------End of simulation-------" << endl;
        fout << "Total profit: " << profit << endl;
        fout << "Agents lost: " << lost_agents <<endl;
        fout << "Total deliveries: " << deliveries;    
        fout.close();
    }
    
    void LoadSession(string path, HiveMind& hivemind)
    {
        fstream fin;
        fin.open(path, ios::in);
        try
        {
            if(!fin.is_open())
            {

                throw "File not found!";
            }
        }
        catch(const char *msg)
        {
            cout << msg << endl;
            fin.close();
            exit(1);
        }
        char aux[100];

        fin.getline(aux, 100);

        char *p = strtok(aux, " ");
        p = strtok(NULL, " ");

        hivemind.getMap().setWidth(atoi(p));

        p = strtok(NULL, " ");
        hivemind.getMap().setLength(atoi(p));


//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.setTicks(atoi(p));

//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.getMap().setStationNumber(atoi(p));
//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.getMap().setDestinationsNumber(atoi(p));
//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.AddDrones(atoi(p));
//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.AddRobots(atoi(p));
//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.AddScooters(atoi(p));
//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.setTotalPackages(atoi(p));
//      -------------------------
        fin.getline(aux, 100);
        p = strtok(aux, " ");
        p = strtok(NULL, " ");
        hivemind.setFrequency(atoi(p));
        fin.close();

    }

};