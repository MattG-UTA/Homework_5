#include "checkerboard.hpp"
#include <cstdlib>
#include <stdio.h>
#include <array>
//checkerboard constructor.
checkerboard::checkerboard () 
{
	gameOver = false;
	validMove = false;
	redScore = 0;
	blackScore = 0;
}
	 
//sets up the board making the checker pieces either black or red and marking the red spaces as null pointers.	 
void checkerboard::setupBoard() 
{
    int rowIndex = 0;
    for (auto& row : checkerBoard) 
    {
        int colIndex = 0;
        for (auto& element : row) 
        {
            if ((rowIndex + colIndex) % 2 == 0) 
            {
                element = nullptr;
            } else {
                element = new checkerpiece(rowIndex, colIndex);
                element->setColor();
            }
            ++colIndex;
        }
        ++rowIndex;
    }
}

//Displays the checker board using ascii box drawing lines.

void checkerboard::displayBoard() 
{

    printf("   A   B   C   D   E   F   G   H  \tScores:\n");
    printf(" ┌───┬───┬───┬───┬───┬───┬───┬───┐ \t(Player) Red(x) = %d \t (Computer) Black(o) = %d\n", redScore , blackScore);

    for (int row = 0; row < 8; ++row) 
    {
     
        printf("%d", 8 - row);

        for (int col = 0; col < 8; ++col) 
        {
            checkerpiece* piece = checkerBoard[row][col];

            if ((row + col) % 2 == 0) 
            {
             
                printf("│▒▒▒");
            } 
            else if (piece != nullptr) 
            {
               
                if (piece->color == checkerpiece::Color::Red) 
                {
                	if(piece->unit == checkerpiece::Type::King) 
                	{
                		printf("│ X ");
                	}
                	else
                	{
                		printf("│ x ");
                	}
                } 
                else if (piece->color == checkerpiece::Color::Black) 
                {
                	if(piece->unit == checkerpiece::Type::King) 
                	{
                		printf("│ O ");
                	}
                	else 
                	{
                		printf("│ o ");
                	}
                    
                } else {
                    printf("│   ");
                }
            } 
            else 
            {
                printf("│   ");
            }
        }

        printf("│\n");

        if (row < 7) {
            printf(" ├───┼───┼───┼───┼───┼───┼───┼───┤\n");
        } else {
            printf(" └───┴───┴───┴───┴───┴───┴───┴───┘\n");
        }
    }
}

//Makes the gameOver value true.
void checkerboard::decideGame() 
{
	gameOver = true;
}
//erases all the pointers from the board.
void checkerboard::eraseBoard() 
	{
		for (auto& row : checkerBoard) 
		{
			for(auto& element : row) 
			{
				if(element != nullptr) 
				{
					delete element;
					element  = nullptr;
				}
			}
		}
	}
//Parses the board cords and moves the pointers around.
void checkerboard::makeMove(int fromY, int fromX, int toY, int toX) 
{

    if(checkDelta(fromY, fromX, toY, toX)) 
    {
    	if ( checkerBoard[fromX][fromY] && checkerBoard[toX][toY]) 
    	{
    	    checkerpiece* temp = checkerBoard[fromX][fromY];
    	    if(compare(checkerBoard[fromX][fromY], checkerBoard[toX][toY])) 
    	    {
    	    	checkerBoard[toX][toY]->color = checkerpiece::Color::None;
    	    	if(checkerBoard[fromX][fromY]->color == checkerpiece::Color::Red) 
    	    	{
    	    	        if( (toX == 7) && ((toY % 2 ) == 0) ) 
    	    	        {
    	    	        	checkerBoard[fromX][fromY]->makeKing();
    	    	        	printf("Pawn at (%d,%d) made king\n", toX,toY);
    	    	        }
    	    		redScore++;
    	    	}
    	    	else if(checkerBoard[fromX][fromY]->color == checkerpiece::Color::Black) 
    	    	{
    	    		if( ( toX == 0 ) && ( toY % 2 != 0) ) 
    	    		{
    	    			checkerBoard[fromX][fromY]->makeKing();
    	    			printf("Pawn at (%d,%d) made king\n", toX,toY);
    	    		}
    	    		blackScore++;
    	    	}
    	    }
    	    checkerBoard[fromX][fromY] = checkerBoard[toX][toY];
    	    checkerBoard[toX][toY] = temp;
    	    validMove = true;	    
    	} 
    	else 
    	{
    	    printf("Invalid Move\n"); 
    	}
    }
    else 
    {
    	printf("Invalid Move\n");
    }
    if(validMove) 
    {
    	displayBoard();
    	validMove = false;
    }
}
//Compares two checker pieces pointers to each other and returns true if they are different colors.
bool checkerboard::compare(checkerpiece* one, checkerpiece* two) 
{
	if( (one->color == checkerpiece::Color::Red && two->color == checkerpiece::Color::Black) || (one->color == checkerpiece::Color::Black && two->color == checkerpiece::Color::Red) ) 
	{
		return true;
	}
	else { return false; }
}
// Checks the difference in moves being made. if the move is to big of a move the move is not done and the turn is skipped.
bool checkerboard::checkDelta(int fromY, int fromX, int toY, int toX) 
{
    if( (checkerBoard[fromX][fromY] != nullptr) && (checkerBoard[toX][toY] != nullptr) ) 
    {
	
	if(checkerBoard[fromX][fromY]->unit == checkerpiece::Type::King) 
	{
		if( ((fromY-toY) == 1 || (fromY-toY) == -1) && ((fromX-toX) == -1 || (fromX-toX == 1)) ) 
		{
			return true;
		}
	}
	else
	{
		if(checkerBoard[fromX][fromY]->color == checkerpiece::Color::Red) 
		{
			if( ((fromY-toY) == -1 || (fromY-toY) == 1 ) && ( fromX-toX) == -1 ) 
			{
				return true;
			}
			else 
			{
				printf("Pawn can not move backwards.\n");
				return false;
			}
		}
		if(checkerBoard[fromX][fromY]->color == checkerpiece::Color::Black) 
		{
			if( ((fromY-toY) == -1 || (fromY-toY) == 1 ) && ( fromX-toX == 1) ) 
			{
				return true;
			}
			else 
			{
				printf("Pawn can not move backwards. \n");
				return false;
			}	
		}
	}
    }
    else { return false;}
    return false;
}

	 
