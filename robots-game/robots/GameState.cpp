/**
 * Copyright (C) David Wolfe, 1999.  All rights reserved.
 * Ported to Qt and adapted for TDDD86, 2015.
 * Updated for TDDD86, 2021.
 */

#include "GameState.h"
#include "utilities.h"
#include "constants.h"
#include <iostream>
#include <vector>
using namespace std;


GameState::~GameState(){
    for (Unit* unitPtr: units)
        delete unitPtr;
}


GameState::GameState(int numberOfRobots) {
    for (int i = 0; i < numberOfRobots; i++) {
        Unit* robotPtr = new Robot();
        while (!isEmpty(*robotPtr)) {
            delete robotPtr;            // Delete the previous Robot and create a new one
            robotPtr = new Robot();     // until position is empty/free.
        }
        units.push_back(robotPtr);
    }
    teleportHero();
}



GameState::GameState(const GameState& other) {
    for (const Unit* unitPtr : other.units) {
        units.push_back(unitPtr->clone());
    }
}

GameState& GameState::operator=(const GameState& other) {
    if (this == &other) {
        return *this;
    }

    // Delete the existing units that would otherwise be overwritten.
    for (Unit* unitPtr : units) {
        delete unitPtr;
    }
    units.clear();

    hero = other.hero;

    // Copy the units vector
    for (const Unit* unitPtr : other.units) {
        units.push_back(unitPtr->clone());
    }

    return *this;
}


void GameState::draw(QGraphicsScene *scene) const {
    scene->clear();
    hero.draw(scene);
    for (Unit* unitPtr: units)
        unitPtr->draw(scene);
}

void GameState::teleportHero() {
    do hero.teleport();
    while (!isEmpty(hero));
}

void GameState::moveRobots() {
    for (Unit* unitPtr: units)
        unitPtr->moveTowards(hero.asPoint());
}


void GameState::updateCrashes() {
    for (unsigned i=0; i < units.size(); i++) {
        for (unsigned j=i+1; j < units.size(); j++) {
            if (units[i]->at(*units[j])) {
                units[i]->doCrash();
                units[j]->doCrash();
            }
        }
    }
}


int GameState::countToBeJunked()const{
    int numberDestroyed =0;
    for(unsigned i=0; i < units.size(); ++i)
        if(units[i]->isToBeJunked())
            numberDestroyed++;
    return numberDestroyed;
}


void GameState::junkTheCrashed(){
    for(unsigned i=0; i < units.size(); ++i){
        if (units[i]->isToBeJunked()) {     // Check if robot crashed
            Unit* junkPtr = new Junk(units[i]->asPoint());  // If yes, create a junk at its position
            units.push_back(junkPtr); 

            delete units[i]; // Delete the robot object that is no longer in the game.
            units[i] = units[units.size()-1]; // Move the same robot's pointer to the back of units
            units.pop_back(); // Remove the pointer from the list.
        }
    }
}

bool GameState::someRobotsAlive() const {
    for(unsigned i=0; i < units.size(); ++i)
        if(units[i]->isAlive())
            return true;
    return false;
}


bool GameState::heroDead() const {
    for(const Unit* unitPtr: units){
        if(hero.at(*unitPtr)){
            return true;
        }
    }
    return false;
}


void GameState::moveHeroTowards(const Point& dir) {
    hero.moveTowards(dir);
}

Point GameState::getHeroAsPoint() const {return hero.asPoint();}

/*
 * Free of robots and junk
 */
bool GameState::isEmpty(const Unit& unit) const {
    for(const Unit* unitPtr: units)
        if(unitPtr->at(unit))
            return false;
    return true;
}

