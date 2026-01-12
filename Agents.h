#pragma once

#include <map>
#include <set>
#include <queue>
#include <limits>
#include<string>
#include <vector>
#include <utility>
#include<cmath>
#include "Order.h"
using namespace std;

class Agent
{
    protected:
    int speed, max_battery, current_battery, current_station_ind,
    battery_consumption, Cost, Capacity, id, current_order, current_road_id, sleep;
    vector<pair<int,int>> road, stops;
    vector<int> gaps;
    pair<int,int> Destination;
    string state;
    
    bool killswitch, direction;
    char symbol, current_block;

    public:

    static int count;


    void set_current_order(Order *order)
    {
        this->current_order = order->getId();
    }
    void setDestination(pair<int,int> dest)
    {
        this->Destination = dest;
    }
    pair<int,int> getDestination()
    {
        return this->Destination;
    }
    int getCurretnInd()
    {
        return this->current_station_ind;
    }
    void setCurrentInd(int ind)
    {
        this->current_station_ind = ind;
    }

    int getSpeed()
    {
        return this->speed;
    }

    int getCurrentBattery()
    {
        return this->current_battery;
    }

    int getBatteryConsumption()
    {
        return this->battery_consumption;
    }

    int getCost()
    {
        return this->Cost;
    }

    int getCapacity()
    {
        return this->Capacity;
    }

    int getMaxBattery()
    {
        return this->max_battery;
    }

    void setBattery(int charge)
    {
        this->current_battery = charge;
    }

    char getSymbol()
    {
        return this->symbol;
    }

    string getStatus()
    {
        return this->state;
    }
    void setState(string state)
    {
        this->state = state;
    }
    vector<pair<int,int>> &getRoad()
    {
        return road;
    }
    vector<pair<int,int>> &getStops()
    {
        return stops;
    }

    void setKillSwitch()
    {
        this->killswitch = true;
    }
    bool getKillSwitch()
    {
        return this->killswitch;
    }
    char getCurrentLocation()
    {
        return current_block;
    }
    void setCurrentLocation(char block)
    {
        this->current_block = block;
    }
    vector<int> &getGaps()
    {
        return this->gaps;
    }    

    int getRange()
    {
        return this->max_battery * this->speed / this->battery_consumption;
    }
    void setSleep(int distance)
    {
        this->sleep = distance /getRange() * 4;
    }
    int getSleep()
    {
        return this->sleep;
    }
    void decreaseSleep()
    {
        this->sleep--;
    }
    void setCurrentRoadId(int i)
    {
        this->current_road_id = i;
    }
    int getCurrentRoadId()
    {
        return this->current_road_id;
    }
    bool getDirection()
    {
        return this->direction;
    }
    void setDirection(bool dir)
    {
        this->direction = dir;
    }
    int getId()
    {
        return this->id;
    }
    void setDeliveryId(int id)
    {
        this->current_order = id;
    }
    int getDeliveryId()
    {
        return this->current_order;
    }


    Agent(int speed, int max_battery,
         int battery_consumption, int cost,
         int capacity, char symbol)
         {
            count++;
            this->id = count;
            this->speed = speed;
            this->max_battery = this->current_battery = max_battery;
            this->Cost = cost;
            this->battery_consumption = battery_consumption;
            this->Capacity = capacity;
            this->symbol = symbol;
            this->state = "IDLE";
            this->current_block = 'B';
            this->current_station_ind = 0;
            this->sleep = 0;
            this->killswitch = false;
         }

};


class Drone: public Agent
{
    public:
    Drone() : Agent(3, 100, 10, 10, 1, '^') {}

};

class Robot: public Agent
{
    public:
    Robot() : Agent(1, 300, 2, 1, 4, 'R') {}

};

class Scooter: public Agent
{
    public:
    Scooter() : Agent(2, 200, 5, 4, 2, 's') {}

};