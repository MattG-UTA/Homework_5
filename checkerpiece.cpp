#include "checkerpiece.hpp"
#include <stdio.h>
#include <cstdlib>
//checkerpiece constructor.
checkerpiece::checkerpiece(int boardY, int boardX) 
{
	yCord = boardY;
	xCord = boardX;
	unit = Type::Pawn;
};
//getter for the Y cord.
int checkerpiece::getY() 
{
	return yCord;
}
//getter for the x cord.
int checkerpiece::getX() 
{
	return xCord;
}
//sets the color of the checkerpieces depending where on the board it is.
void checkerpiece::setColor() 
{
		if(this->getY() < 3) 
		{
			color = Color::Red;
		}
		else if(this->getY() > 4) 
		{
			color = Color::Black;
		} 
		else {color = Color::None; }	
}
//makes the checkerpiece a king allowing it to move backwards.
void checkerpiece::makeKing() 
{
	unit = Type::King;
}
