#pragma once
#include "piece.h"
#include "Board.h"
class bishop : public piece{
    public:
        bishop(piececolor c,position p) : piece(c,piecetype::BISHOP,p){}

        bool isValidMove(position p,Board &board){
            int end_row = p.row;
            int end_column = p.column;

            int curr_row = this->pos.row;
            int curr_column = this->pos.column;

            // First check that end position is valid
            if(end_row < 0 || end_row > 7 || end_column < 0 || end_column > 7) return false;

            // the end position should be diagonal to the start position
            // Idea is the difference match for 1 diagonal or sum match for another diagonal

            if(abs(end_row-curr_row) != abs(end_column-curr_column)){
                return false;
            }

            if((curr_row == end_row) && (curr_column == end_column)){
                return false;
            }

            // Now it is in the diagonal path Now,there should not be any pieces in between
            // Traverse Diagonally
             
            int i_step=0,j_step=0;
            if(end_row > curr_row){
                //Bottom
                if(end_column > curr_column){
                    // Right
                    i_step = 1;
                    j_step = 1;
                }else{
                    i_step = 1;
                    j_step = -1;
                }
            }else{
                // Top
                if(end_column > curr_column){
                    // Right
                    i_step = -1;
                    j_step = 1;
                }else{
                    i_step = -1;
                    j_step = -1;
                }
            }
            int i=curr_row + i_step,j=curr_column + j_step;

            while(i != end_row && j != end_column){
                if(board.get(position(i,j)) != nullptr){
                    return false;
                }
                i += i_step;
                j += j_step;
            }

            // Now we are at the final square it should be of opposite color to capture

            piece* target = board.get(position(end_row,end_column));

            if(target != nullptr){
                return this->get_color() != target->get_color();
            }

            return true;
        }

        bool can_attack(position p, Board &board) override{
            return isValidMove(p,board);
        }
};
