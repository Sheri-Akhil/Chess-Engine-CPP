#pragma once
#include "piece.h"
#include "Board.h"
class king : public piece{
    public:
        king(piececolor c,position p) : piece(c,piecetype::KING,p){}

        bool isValidMove(position p,Board &board){
            int end_row = p.row;
            int end_column = p.column;

            int curr_row = this->pos.row;
            int curr_column = this->pos.column;

            // First check that end position is valid
            if(end_row < 0 || end_row > 7 || end_column < 0 || end_column > 7) return false;

            // King can move only 1 square
            if(abs(curr_row-end_row) > 1 ||  abs(curr_column-end_column) > 1){
                return false;
            }

            if((curr_row == end_row) && (curr_column == end_column)){
                return false;
            }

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
