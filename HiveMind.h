#pragma once

#include <map>
#include <set>
#include <queue>
#include <limits>
#include<string>
#include <vector>
#include "A.h"
#include <utility>
#include<cmath>
#include "Dijkstra.h"
#include "map.h"
#include "Agents.h"
#include "Order.h"
using namespace std;

class HiveMind
{

    private:
    vector <Agent*> agents;
    vector <Order*> orders;
    Map map;
    int max_ticks, total_packages, frequency;
    pair<int,int> Hq;
    vector<pair<int,int>> Destinations, Charging_Stations; 
    static HiveMind instance;
    HiveMind() {}
    public:
    Map &getMap()
    {
        return this->map;
    }
    void setTicks(int ticks)
    {
        this->max_ticks = ticks;
    }
    int getTicks()
    {
        return this->max_ticks;
    }
    void AddDrones(int nr)
    {
        for(int i = 0; i < nr; i++)
        {
            agents.push_back(new Drone);
        }
    }
    void AddRobots(int nr)
    {
        for(int i = 0; i < nr; i++)
        {
            agents.push_back(new Robot);
        }
    }
    void AddScooters(int nr)
    {
        for(int i = 0; i < nr; i++)
        {
            agents.push_back(new Scooter);
        }
    }
    void CopyMap(char m[100][100])
    {
        map.getMap(m);
    }
    int determine_road (Agent* &agent, char map[100][100], pair<int, int> start_point, pair<int, int> destination, vector<pair<int,int>> charging_stations)
    {
        Pair Start_aux = {start_point.second, start_point.first};
        Pair Dest_aux = {destination.second, destination.first};
        Network net;
        agent->getRoad().clear();
        agent->getStops().clear();
        agent->getGaps().clear();

        if(aStarSearch(map, Start_aux,Dest_aux, agent->getSymbol()).size() - 1 > agent->getCurrentBattery() * agent->getSpeed() / agent->getBatteryConsumption())
        {
            int par[70];
            int dist[70];
            charging_stations.push_back(start_point);
            charging_stations.push_back(destination);

            net.dijkstra(par, dist, map, charging_stations[charging_stations.size() - 2],
            charging_stations[charging_stations.size() - 1], charging_stations,
            agent->getCurrentBattery() * agent->getSpeed() / agent->getBatteryConsumption(), agent->getSymbol(),
            agent->getMaxBattery() * agent->getSpeed() / agent->getBatteryConsumption());


                if(dist[charging_stations.size() - 1] < INT_MAX && dist[charging_stations.size() - 2] < INT_MAX)
                {
                    bool ok = false;
              
                    net.road(map, par, dist, charging_stations.size() - 1, charging_stations.size() - 2, agent->getStops(), agent->getRoad(),agent->getGaps(), charging_stations, agent->getSymbol());
                    return dist[charging_stations.size() - 1] - dist[par[charging_stations.size() - 1]];
                }
                else
                {
                    return -1;
                }


        }
        else
        {
            agent->getStops().push_back(destination);
            agent->getRoad()=aStarSearch(map, Start_aux, Dest_aux, agent->getSymbol());
            agent->getGaps().push_back(agent->getRoad().size());
            agent->setBattery(agent->getCurrentBattery()  - agent->getBatteryConsumption()* (aStarSearch(map, Start_aux, Dest_aux, agent->getSymbol()).size() - 1) / agent->getSpeed());
            return  agent->getRoad().size()- 1;
        }
    }

    void addAgent(Agent *agent)
    {
        agents.push_back(agent);
    }

    void setHq(pair<int,int> coordonates)
    {
        this->Hq = coordonates;
    }

    void setFrequency(int nr)
    {
        this->frequency = nr;
    }
    int getFrequency()
    {
        return this->frequency;
    }

    void setTotalPackages(int nr)
    {
        this->total_packages = nr;
    }
    int getTotalPackages()
    {
        return this->total_packages;
    }

    void SetCoordonates(char m[100][100])
    {
    for(int i = 0; i < map.getLenght(); i++) 
    {
        for(int j = 0; j < map.getWidth(); j++) 
        {
            m[i][j] = map.getLocation(j,i);
            if(m[i][j] == 'S')
            {
                Charging_Stations.push_back({j,i});
            }
            else
            if(m[i][j] == 'D')
            {
                Destinations.push_back({j,i});
            }
            else
            if(m[i][j] == 'B')
            {
                Hq = {j,i};
            }
        }
    }
    }

    int ProfitFormulaLivrare(Agent* &agent, Order *order, char map[100][100], vector<pair<int,int>> &charging_stations, int &ok)
    {
        vector<pair<int,int>> stops, stations;
        vector<int> gaps;
        int result = 0, intermediate, delay, intermediate2;
        ok = 1;
        intermediate = determine_road(agent, map, this->Hq, order->getDestination(), charging_stations);
        if(intermediate == -1)
        {
            ok = -1;
            result -= 200;

        }
        else
        {

            stops = agent->getRoad();
            gaps = agent->getGaps();
            delay = (agent->getRoad().size()) / agent->getSpeed();
            stations = agent->getStops();
            agent->setBattery(agent->getMaxBattery() - intermediate * agent->getMaxBattery() / agent->getRange());
            intermediate2 = determine_road(agent, map,order->getDestination(), this->Hq,  charging_stations);
            if(intermediate2  == -1 )
            {
                ok = 0;
                result -= 200;
                result -= (agent->getCost() * agent->getRoad().size() / agent->getSpeed());
                agent->getRoad() = stops;
                agent->getStops() = stations;
                agent->getGaps().push_back(intermediate);
            }
            else
            {
                stops.insert(stops.end(), agent->getRoad().begin(), agent->getRoad().end());
                agent->getRoad() = stops;

                stations.insert(stations.end(), agent->getStops().begin(), agent->getStops().end());
                agent->getStops() = stations;
                result -= (agent->getCost() * agent->getRoad().size() / agent->getSpeed());
            }
            result += order->getReward();

            for(int i = 0; i < gaps.size(); i++)
            {
                delay += gaps[i] / agent->getRange() * 4;
            }

            if(delay > order->getdeadline())
            {
                result -= (delay - order->getdeadline()) * 50;
            }
        }

        agent->setBattery(agent->getMaxBattery());

        return result;

    }


    int getBestCanditate(Order *order, char map[100][100], vector<pair<int,int>> charging_stations, int &ok, int &max)
    {
        max = -9999999;
        int intMax = -1, okAux;
        int inter;
        for(int i = 0; i < agents.size(); i++)
        {
            ok = 1;
            if(agents[i]->getStatus() == "IDLE")
            {
                inter = ProfitFormulaLivrare(agents[i], order, map, charging_stations, ok);
            }
            
           if(max < inter && agents[i]->getStatus() == "IDLE" && agents[i]->getCapacity() >= order->getSize() && ok != -1)
           {
                max = inter;
                intMax = i;
                okAux = ok;
           }

        }
        ok = okAux;
        return intMax;
    }

    Agent* &getAgent(int i)
    {
        return agents[i];
    }

    vector<Order*>& getOrderList()
    {
        return orders;
    }
    vector<Agent*>& getAgentList()
    {
        return agents;
    }

    vector<pair<int,int>>& getDestinations()
    {
        return Destinations;
    }
    vector<pair<int,int>>& getChargingStations()
    {
        return Charging_Stations;
    }
    static HiveMind& getInstance()
    {
        return instance;
    }

    pair<int,int> getHq()
    {
        return this->Hq;
    }
};

