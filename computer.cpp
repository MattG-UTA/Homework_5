#include "computer.hpp"
//computer constructor.
computer::computer() 
{
	 y = 0;
	 x = 0;
	 Y = 0;
	 X = 0;
	 leftRight = true;
	 convertedMove = new char[9];
	 convertedMove[0] = ' ';
	 convertedMove[1] = ' ';
	 convertedMove[2] = ' ';
	 convertedMove[3] = 't';
	 convertedMove[4] = 'o';
	 convertedMove[5] = ' ';
	 convertedMove[6] = ' ';
	 convertedMove[7] = ' ';
	 convertedMove[8] = '\0';	
};

//Simple algorithm that decides the move of the computer.
void computer::decideMove() 
{
	x = pieces[0][0]; 
	y = pieces[0][1];
	if(x > 0) 
	{
		X = x - 1;
		if(leftRight) 
		{
			Y = y+1;
		}
		else 
		{
			Y = y-1;
		}
	}
	else 
	{ 
		
	}
	
	convertFrom(x,y);	
	convertTo(X,Y);
	movePiece(convertedMove);
	leftRight = !leftRight;
}
//puts the computers move into the moves vector for future printing.
void computer::movePiece(char *userMove) 
{
	char *tempString = new char[strlen(userMove) +1];
	strcpy(tempString, userMove);
	moves.push_back(tempString);
}
//Gets the current locations of the black pieces on the board.
void computer::getPieces(const std::array<std::array<checkerpiece*, 8>,8>& checkerArray) 
{
	int rowIndex = 0;
	for (const auto& row : checkerArray) 
	{
		int colIndex = 0;
		for (const auto& element : row) 
		{
			if((element != nullptr) && (element->color == checkerpiece::Color::Black)) 
			{
				std::vector<int> piece = {rowIndex,colIndex};
				pieces.push_back(piece);
			}
			colIndex++;
		}
		rowIndex++;
	}
}
//prints out the moves the computer has made.
void computer::printMoves() 
{
	printf("Computer Moves:\n");
	for(const auto& element : moves) 
	{
		printf("%s\n" , element);
	}
}

//switch statement for converting the cords in reverse.
void computer::convertFrom(int y, int x) 
{
	switch(x) 
	{
	case 0:
	convertedMove[0] = 'A';
	break;
	case 1:
	convertedMove[0] = 'B';
	break;
	case 2:
	convertedMove[0] = 'C';
	break;
	case 3:
	convertedMove[0] = 'D';
	break;
	case 4:
	convertedMove[0] = 'E';
	break;
	case 5:
	convertedMove[0] = 'F';
	break;
	case 6:
	convertedMove[0] = 'G';
	break;
	case 7:
	convertedMove[0] = 'H';
	break;
			
	}
	switch(y) 
	{
	case 0:
	convertedMove[1] = '8';
	break;
	case 1:
	convertedMove[1] = '7';
	break;
	case 2:
	convertedMove[1] = '6';
	break;
	case 3:
	convertedMove[1] = '5';
	break;
	case 4:
	convertedMove[1] = '4';
	break;
	case 5:
	convertedMove[1] = '3';
	break;
	case 6:
	convertedMove[1] = '2';
	break;
	case 7:
	convertedMove[1] = '1';
	break;
	}
	
}

//switch statement for converting the cords in reverse.
void computer::convertTo(int Y, int X) 
{
	
	switch(X) 
	{
	case 0:
	convertedMove[6] = 'A';
	break;
	case 1:
	convertedMove[6] = 'B';
	break;
	case 2:
	convertedMove[6] = 'C';
	break;
	case 3:
	convertedMove[6] = 'D';
	break;
	case 4:
	convertedMove[6] = 'E';
	break;
	case 5:
	convertedMove[6] = 'F';
	break;
	case 6:
	convertedMove[6] = 'G';
	break;
	case 7:
	convertedMove[6] = 'H';
	break;
			
	}
	switch(Y) 
	{
	case 0:
	convertedMove[7] = '8';
	break;
	case 1:
	convertedMove[7] = '7';
	break;
	case 2:
	convertedMove[7] = '6';
	break;
	case 3:
	convertedMove[7] = '5';
	break;
	case 4:
	convertedMove[7] = '4';
	break;
	case 5:
	convertedMove[7] = '3';
	break;
	case 6:
	convertedMove[7] = '2';
	break;
	case 7:
	convertedMove[7] = '1';
	break;
	}
}

//computer destructor
computer::~computer() 
{
	delete[] convertedMove;
	convertedMove = nullptr;
	for(auto element : moves) 
	{
		delete[] element;
	}
	moves.clear();
}
