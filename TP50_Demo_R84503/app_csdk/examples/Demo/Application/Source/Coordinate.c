#include"Coordinate.h"


void coordinate_reset(Coordinate* thisCoordinate) {
	memset(thisCoordinate, 0, sizeof(Coordinate));
}
void coordinate_setXCoordinate(Coordinate* thisCoordinate, uint16_t xCoordinate) {
	if (!thisCoordinate)
		return;
	thisCoordinate->xCoordinate = xCoordinate;
}
void coordinate_setYCoordinate(Coordinate* thisCoordinate, uint16_t yCoordinate) {
	if (!thisCoordinate)
		return;
	thisCoordinate->yCoordinate = yCoordinate;
}
uint16_t coordinate_getXCoordinate(Coordinate* thisCoordinate) {
	if (!thisCoordinate)
		return -1;
	return thisCoordinate->xCoordinate;
}
uint16_t coordinate_getYCoordinate(Coordinate* thisCoordinate) {
	if (!thisCoordinate)
		return -1;
	return thisCoordinate->yCoordinate;
}
Coordinate* coordinate_coordinate(Coordinate* thisCoordinate, uint16_t xCoordinate, uint16_t yCoordinate) {
	if (!thisCoordinate)
		return NULL;
	coordinate_setXCoordinate(thisCoordinate, xCoordinate);
	coordinate_setYCoordinate(thisCoordinate, yCoordinate);
	return thisCoordinate;
}
//===========================================================================================================================
bool coordinate_isValidX(uint16_t x) {
	return ( (COORDINATE_X_MIMIMUM<= x && x<=COORDINATE_X_MAXIMUM));
}
bool coordinate_isValidY(uint16_t y) {
	return ( (COORDINATE_Y_MIMIMUM<= y && y<=COORDINATE_Y_MAXIMUM));
}
bool coordinate_isValid(Coordinate *coordinate) {
	return (coordinate && coordinate_isValidX(coordinate->xCoordinate) && coordinate_isValidY(coordinate->yCoordinate));
}
bool coordinate_isValidWidth(uint16_t width) {
return (width <= (COORDINATE_X_MAXIMUM -COORDINATE_X_MIMIMUM));
}
bool coordinate_isValidHeight(uint16_t height) {
    return (height <= (COORDINATE_Y_MAXIMUM -COORDINATE_Y_MIMIMUM));
}
