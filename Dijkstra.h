#pragma once
#include <limits.h>
#include <stdio.h>
#include<string>
#include <vector>
#include "A.h"
#include <utility>
#include<cmath>
#include <iostream>
using namespace std;

class Network
{
    public:
    int minDistance(int dist[], bool sptSet[], int size)
    {
        int min = INT_MAX, min_index;

        for (int v = 0; v < size; v++)
        {
            if (sptSet[v] == false && dist[v] <= min)
            {
                min = dist[v], min_index = v;
            }
        }
        return min_index;
    }


    void dijkstra(int par[],int dist[],char map[100][100],
        pair<int,int> start_point, pair<int,int> destination,
        vector<pair<int,int>> chargin_stations, int capacity,
        char symbol, int max_potential)
    {
    
        int src, dest;
        bool sptSet[100]; 
        bool ok = 0;

        pair<int,int> aux1, aux2;

        for(int i = 0 ; i < chargin_stations.size(); i++)
        {
            if(chargin_stations[i].first == start_point.first && chargin_stations[i].second == start_point.second)
            {
                src = i;
            }
            if(chargin_stations[i].first == destination.first && chargin_stations[i].second == destination.second)
            {
                dest = i;
            }
        }

        for (int i = 0; i < chargin_stations.size(); i++)
        {
            dist[i] = INT_MAX, sptSet[i] = false,par[i] = src;
        }

        dist[src] = 0;
        par[src] = -1;

        for (int count = 0; count < chargin_stations.size() - 1; count++)
        {

            int u = minDistance(dist, sptSet, chargin_stations.size());

            sptSet[u] = true;


            for (int v = 0; v < chargin_stations.size(); v++)
            {
                aux1 = {chargin_stations[u].second, chargin_stations[u].first};
                aux2 = {chargin_stations[v].second, chargin_stations[v].first};


                if (!sptSet[v] && aStarSearch(map, aux1, aux2, symbol).size() <= capacity 
                    && aStarSearch(map, aux1, aux2, symbol).size()
                    && dist[u] != INT_MAX
                    && dist[u] +(aStarSearch(map, aux1, aux2, symbol).size()) < dist[v])
                    {
                        dist[v] = dist[u] + aStarSearch(map, aux1, aux2, symbol).size();
                        par[v] = u;
                        ok = 1;
                    }
            }
                
            if(ok)
            {
                capacity = max_potential;
            }
            else
            {
                dist[src] = INT_MAX;
                return;
            }
        }
        
    }

    void road (char map[100][100], int par[100], int dist[100], int node1,
    int nodeanch, vector<pair<int,int>> &stops, vector<pair<int,int>> &Road,
    vector<int> &gaps, vector<pair<int,int>> charging_stations, char sign)
    {
        if(par[node1] != -1)
        {
            road(map, par, dist, par[node1], nodeanch, stops, Road, gaps, charging_stations, sign);
            Road.push_back(charging_stations[par[node1]]);

            gaps.push_back(dist[node1] - dist[par[node1]]);
            vector<pair<int,int>> aux = aStarSearch(map, {charging_stations[par[node1]].second, charging_stations[par[node1]].first},
            {charging_stations[node1].second, charging_stations[node1].first}, sign);

            for(int i = 1; i < aux.size(); i++)
            {   
                 Road.push_back(aux[i]);
            }

            stops.push_back(charging_stations[node1]);
        }
    }
};
