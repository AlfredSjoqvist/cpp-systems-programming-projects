/**
 * Copyright (C) David Wolfe, 1999.  All rights reserved.
 * Ported to Qt and adapted for TDDD86, 2015.
 */

#include "Robot.h"
#include "constants.h"

Robot::Robot(){
    teleport();
}

bool Robot::isAlive() const{
    return !toBeJunked;
}

void Robot::doCrash(){
    toBeJunked = true;
}

bool Robot::isToBeJunked() const{
    return toBeJunked;

}

void Robot::moveTowards(const Point& p) {
    if (x > p.x) x--;
    if (x < p.x) x++;
    if (y > p.y) y--;
    if (y < p.y) y++;
    checkBounds();
}

Robot* Robot::clone() const
{
return new Robot{ *this };
}


void Robot::draw(QGraphicsScene *scene) const {
    Point corner = asPoint();
    scene->addEllipse(QRectF(corner.x * UNIT_WIDTH, corner.y * UNIT_HEIGHT,
                             JUNK_RADIUS, JUNK_RADIUS), QPen(), QBrush(ROBOT_COLOR));
}


