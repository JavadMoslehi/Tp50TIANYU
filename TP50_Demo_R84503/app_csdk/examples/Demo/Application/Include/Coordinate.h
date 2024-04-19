#ifndef _COORDINATE_H
#define _COORDINATE_H


#include <stdint.h>
#include<stdbool.h>
#include<string.h>

typedef struct {
	uint16_t xCoordinate;
	uint16_t yCoordinate;
} Coordinate;

#define COORDINATE_X_MIMIMUM    ((uint16_t)0)
#define COORDINATE_X_MAXIMUM    ((uint16_t)320)
#define COORDINATE_Y_MIMIMUM    ((uint16_t)0)
#define COORDINATE_Y_MAXIMUM    ((uint16_t)240)


void coordinate_reset(Coordinate* thisCoordinate);
void coordinate_setXCoordinate(Coordinate* thisCoordinate, uint16_t xCoordinate);
void coordinate_setYCoordinate(Coordinate* thisCoordinate, uint16_t yCoordinate);
uint16_t coordinate_getXCoordinate(Coordinate* thisCoordinate);
uint16_t coordinate_getYCoordinate(Coordinate* thisCoordinate);
Coordinate* coordinate_coordinate(Coordinate* thisCoordinate, uint16_t xCoordinate, uint16_t yCoordinate);
//========================================================================================================================
bool coordinate_isValidX(uint16_t x) ;
bool coordinate_isValidY(uint16_t y) ;
bool coordinate_isValid(Coordinate *coordinate) ;
bool coordinate_isValidWidth(uint16_t width) ;
bool coordinate_isValidHeight(uint16_t height) ;

#endif